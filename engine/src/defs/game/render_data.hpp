#pragma once

#include "defs/game/block.hpp"
namespace ss::defs::game
{
struct RenderBlock
{
    ivec3 pos{};
    BlockType id{};
};
struct RenderData
{
    std::vector<RenderBlock> data{};
};
} // namespace ss::defs::game