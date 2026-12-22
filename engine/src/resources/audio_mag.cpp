// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/resources/audio_mag.cpp
// Copyright (C) 2025-2026 ss
//

#include "resources/audio_mag.hpp"

#include <miniaudio/extras/decoders/libopus/miniaudio_libopus.h>
#include <miniaudio/extras/decoders/libvorbis/miniaudio_libvorbis.h>

#include "defs/error.hpp"
#include "defs/func.hpp"

#include "defs/log.hpp"
#include "utils/file_utils.hpp"

namespace ss::res
{
constexpr f32 CLEAN_INTERVAL = 1.0f;

void AudioMag::shutdown()
{
    for (auto& sound : sounds_)
    {
        ma_sound_stop(sound);
        ma_sound_uninit(sound);
    }
    ma_engine_uninit(&engine_);
    ma_resource_manager_uninit(&rm_);
}

eperr<void> AudioMag::init()
{
    custom_backends_[0] = ma_decoding_backend_libopus;
    custom_backends_[1] = ma_decoding_backend_libvorbis;

    auto rm_config = ma_resource_manager_config_init();
    rm_config.ppCustomDecodingBackendVTables = custom_backends_.data();
    rm_config.customDecodingBackendCount = custom_backends_.size();
    rm_config.pCustomDecodingBackendUserData = nullptr;

    if (ma_resource_manager_init(&rm_config, &rm_) != MA_SUCCESS)
    {
        RET_ERR("ma音频管理器初始化失败");
    }

    auto config = ma_engine_config_init();
    config.pResourceManager = &rm_;

    const ma_result result = ma_engine_init(&config, &engine_);
    if (result != MA_SUCCESS)
    {
        RET_ERR("音频引擎加载失败");
    }
    return {};
}

/*
 * sounds哈希表里存储的是模板masound对象，几乎静态
 * 播放时将会分配一块内存通过ma提供的复制播放来播放，存入activesound链表
 * 所有权归他所有并且由cleansound定时检查清理
 * 一些踩坑实录：ma没有提供什么一次加载直接播放什么的
 * 搞了半天最后看到了原来是这样实现的
 */
eperr<SoundHandle> AudioMag::load_sound(const std::string& path)
{
    auto full_path = TRY(utils::file_utils::get_resource_path(path));

    auto* const template_sound = rc<ma_sound*>(malloc(sizeof(ma_sound)));
    if (template_sound == nullptr)
    {
        RET_ERR("内存不足");
    }
    const ma_result result = ma_sound_init_from_file(
        &engine_, full_path.string().c_str(), MA_SOUND_FLAG_DECODE, nullptr, nullptr, template_sound
    );

    if (result != MA_SUCCESS)
    {
        free(template_sound);
        RET_ERR(std::format("加载{} ,失败: {}", path, ma_result_description(result)));
    }

    const auto idx = sounds_.size();
    sounds_.push_back(template_sound);

    return idx;
}

eperr<void> AudioMag::play_sound(SoundHandle h, f32 volume) noexcept
{
    auto* const sound = rc<ma_sound*>(malloc(sizeof(ma_sound)));

    assert(sound != nullptr && "内存不足");

    ma_result result
        = ma_sound_init_copy(&engine_, sounds_[h], MA_SOUND_FLAG_DECODE, nullptr, sound);

    if (result != MA_SUCCESS)
    {
        goto cleanup_and_error;
    }

    ma_sound_set_volume(sound, volume * sfx_volume_ * master_volume_);
    ma_sound_set_looping(sound, false);
    result = ma_sound_start(sound);
    if (result != MA_SUCCESS)
    {
        goto cleanup_and_error;
    }
    active_sounds_.push_back(sound);

    return {};

cleanup_and_error:
    free(sound);
    RET_ERR(std::format("播放失败 handle:{}: {}", h, ma_result_description(result)));
}

void AudioMag::clean_sound(f32 dt)
{
    if (clean_time_ < CLEAN_INTERVAL)
    {
        clean_time_ += dt;
        return;
    }

    clean_time_ = 0.0f;
    LG_TRACE("清理播放完的音频");
    for (auto it = active_sounds_.begin(); it != active_sounds_.end();)
    {
        if (!ma_sound_is_playing(*it))
        {
            ma_sound_uninit(*it);
            free(*it);
            it = active_sounds_.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

} // namespace ss::res