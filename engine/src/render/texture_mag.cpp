// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/texture_mag.cpp
// Copyright (C) 2025-2026 ss
//

#include "defs/error.hpp"
#include "render/texture_mag.hpp"
#include "utils/file_utils.hpp"
#include <bgfx/bgfx.h>
#include <bimg/bimg.h>
#include <bimg/decode.h>

#include <bx/allocator.h>

namespace ss::render
{
static eperr<bgfx::TextureHandle> load_texture(const std::string& path)
{
    const auto tex = TRY(utils::file_utils::read_file_to_bytes(path));
    bx::DefaultAllocator alloc{};
    auto* img = bimg::imageParse(&alloc, tex.data(), tex.size());
    if (!img)
    {
        RET_ERR("解析图片错误");
    }

    const auto* mem = bgfx::copy(img->m_data, img->m_size);

    const auto texh = bgfx::createTexture2D(
        img->m_width,
        img->m_height,
        img->m_numMips > 1,
        img->m_numLayers,
        sc<bgfx::TextureFormat::Enum>(img->m_format),
        BGFX_TEXTURE_NONE | BGFX_SAMPLER_NONE,
        mem
    );

    bimg::imageFree(img);


    return texh;
}

auto TextureMag::load_block_texture(defs::game::BlockType id, const std::string& path)
    -> eperr<bgfx::TextureHandle>
{
    const auto h = TRY(load_texture(path));
    texs_.emplace(id, h);

    return h;
}

auto TextureMag::get_block_texture(defs::game::BlockType id) -> bgfx::TextureHandle
{
    return texs_[id];
}

void TextureMag::shutdown()
{
    for (const auto [_, texh] : texs_)
    {
        bgfx::destroy(texh);
    }
}
} // namespace ss::render