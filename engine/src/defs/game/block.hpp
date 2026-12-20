#pragma once

namespace ss::defs::game
{
enum class BlockType : u8
{
    AIR,
    STONE,
    GRASS_BLOCK,

    COUNT,
};

struct Block
{
    BlockType type{};
};
} // namespace ss::defs::game