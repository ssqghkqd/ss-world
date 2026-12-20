#pragma once

#include "defs/game/block.hpp"
#include "defs/type.hpp"
#include <bgfx/bgfx.h>
#include <unordered_map>
#include <vector>
namespace ss::render
{
using TextureHandle = size_t;
class TextureMag
{
  private:
    std::vector<bgfx::TextureHandle> texs_{};

    std::unordered_map<defs::game::BlockType, TextureHandle> hash_{};

  public:
    TextureMag() = default;
    ~TextureMag() = default;
    TextureMag(const TextureMag&) = delete;
    TextureMag& operator=(const TextureMag&) = delete;
    TextureMag(TextureMag&&) = delete;
    TextureMag& operator=(TextureMag&&) = delete;

    void shutdown();

    /*
        接受原始字节流png等等
    */
    auto load_texture(const std::string& path) -> eperr<TextureHandle>;

    auto get_texture(TextureHandle h) -> bgfx::TextureHandle;

    void bind_block_texture(defs::game::BlockType id, TextureHandle h);

    auto get_block_texture(defs::game::BlockType id) -> bgfx::TextureHandle;

  private:
};
} // namespace ss::render