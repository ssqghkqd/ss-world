#include "render/texture_mag.hpp"
#include "utils/file_utils.hpp"
#include <bgfx/bgfx.h>
#include <bimg/bimg.h>
#include <bimg/decode.h>

#include <bx/allocator.h>

namespace ss::render
{
eperr<TextureHandle> TextureMag::load_texture(const std::string& path)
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

    const auto idx = texs_.size();
    texs_.push_back(texh);
    return idx;
}

auto TextureMag::get_texture(TextureHandle h) -> bgfx::TextureHandle
{
    return texs_[h];
}

void TextureMag::bind_block_texture(defs::game::BlockType id, TextureHandle h)
{
    hash_.emplace(id, h);
}

auto TextureMag::get_block_texture(defs::game::BlockType id) -> bgfx::TextureHandle
{
    return texs_[hash_[id]];
}

void TextureMag::shutdown()
{
    for (const auto texh : texs_)
    {
        bgfx::destroy(texh);
    }
}
} // namespace ss::render