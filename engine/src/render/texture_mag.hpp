// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/texture_mag.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once
#include <unordered_map>

#include <bgfx/bgfx.h>

#include "defs/game/game.hpp"

namespace ss::render
{
class TextureMag
{
  private:
    std::unordered_map<defs::game::BlockType, bgfx::TextureHandle> texs_{};

  public:
    TextureMag() = default;
    ~TextureMag() = default;
    TextureMag(const TextureMag&) = delete;
    TextureMag& operator=(const TextureMag&) = delete;
    TextureMag(TextureMag&&) = delete;
    TextureMag& operator=(TextureMag&&) = delete;

    void shutdown();

    auto load_block_texture(defs::game::BlockType id, const std::string& path)
        -> eperr<bgfx::TextureHandle>;

    auto get_block_texture(defs::game::BlockType id) -> bgfx::TextureHandle;

  private:
};
} // namespace ss::render