// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/resources/audio_mag.cpp
// Copyright (C) 2025-2026 ss
//

#include "audio_mag.hpp"

#include "defs/error.hpp"
#include "defs/func.hpp"
#include "defs/log.hpp"
#include "utils/file_utils.hpp"

#include <miniaudio/extras/decoders/libopus/miniaudio_libopus.h>
#include <miniaudio/extras/decoders/libvorbis/miniaudio_libvorbis.h>

namespace ss::res
{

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

    // 1. 配 resource manager
    ma_resource_manager_config rm_config = ma_resource_manager_config_init();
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
        auto e = std::format("加载{} ,失败: {}", path, ma_result_description(result));
        LG_CRI(e);
        RET_ERR(e);
    }

    const auto idx = sounds_.size();
    sounds_.push_back(template_sound);

    return idx;
}

void AudioMag::play_sound(SoundHandle h, f32 volume) noexcept
{
    /*
     * 【内存管理经验】（亲身经历都是）
     * 1.第一反应当然是智能指针，但实测是不行的：首先
     * 如果你直接使用智能指针，会编译报错 指出无法删除这个masound对象
     *      如果你手动加上删除器 这里有一个问题
     * 智能指针的析构如果再不正确的时间调用，有可能会导致段错误，因为音频驱动还在用这个堆内存
     * 2.那智能指针不能用 只有两个了 new malloc 为什么是malloc？
     * 因为 new会尝试调用构造函数 而masound没有 虽然这其实不会有什么效果
     * 但感觉是是很奇怪的 并且new还会抛出异常 不符合我的理念 最终使用malloc
     * 首先ma就是一个c库他的示例就是这样做的 并且malloc的开销是最小的
     * 另外提一句activesounds是一个链表 由清理函数定期清理管理
     */
    // 可以用对象池 这里malloc可能内存碎片 但目前性能好不用
    auto* const sound = rc<ma_sound*>(malloc(sizeof(ma_sound)));

    assert(sound != nullptr && "内存不足");

    ma_result result
        = ma_sound_init_copy(&engine_, sounds_[h], MA_SOUND_FLAG_DECODE, nullptr, sound);

    if (result != MA_SUCCESS)
    {
        {
            free(sound);
            const std::string e
                = std::format("播放失败 handle:{}: {}", h, ma_result_description(result));
            LG_ERROR(e);
            debug::break_point();
            return;
        }
    }

    ma_sound_set_volume(sound, volume * sfx_volume_ * master_volume_);
    ma_sound_set_looping(sound, false);
    result = ma_sound_start(sound);
    if (result != MA_SUCCESS)
    {
        {
            free(sound);
            const std::string e
                = std::format("播放失败 handle:{}: {}", h, ma_result_description(result));
            LG_ERROR(e);
            debug::break_point();
            return;
        }
    }
    active_sounds_.push_back(sound);
}

void AudioMag::clean_sound()
{
    /*
     * 将会被每秒调用 注意这里播放完的音频将被清理！不要手动管理
     * 频率不要太高（目前1hz） 一开始我用是vector 现在是链表 但仍然保持低频清理
     */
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