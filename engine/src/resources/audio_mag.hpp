// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/resources/audio_mag.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <cstddef>
#include <filesystem>

#include <miniaudio/miniaudio.h>

#include <list>
#include <string>
#include <unordered_map>

#include "defs/error.hpp"
#include "defs/type.hpp"

namespace ss::res
{

using SoundHandle = size_t;
class AudioMag
{
  private:
    std::array<ma_decoding_backend_vtable*, 2> custom_backends_{}; // opus+ogg
    ma_resource_manager rm_{};
    ma_engine engine_{};
    std::vector<ma_sound*> sounds_{};
    std::list<ma_sound*> active_sounds_{};

    f32 master_volume_ = 0.01f;
    f32 sfx_volume_ = 1.0f;

  public:
    AudioMag() = default;
    ~AudioMag() = default;
    AudioMag(const AudioMag&) = delete;
    AudioMag& operator=(const AudioMag&) = delete;
    AudioMag(AudioMag&&) = delete;
    AudioMag& operator=(AudioMag&&) = delete;

    eperr<void> init();
    eperr<SoundHandle> load_sound(const std::string& path);
    eperr<void> play_sound(SoundHandle h, f32 volume) noexcept;
    void clean_sound();

    void shutdown();

  private:
};
} // namespace ss::res