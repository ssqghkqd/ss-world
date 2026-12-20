#include "defs/game/block.hpp"
#include "defs/game/coord.hpp"
#include "defs/game/render_data.hpp"
#include "game/player_sys.hpp"
#include "game/world.hpp"
#include <cstddef>
#include <mdspan>

namespace ss::game
{

void World::init(rg& r)
{
    player_sys::init(r);
    std::mdspan grid(
        blocks_.data(), defs::game::WORLD_SIZE_X, defs::game::WORLD_SIZE_Y, defs::game::WORLD_SIZE_Z
    );

    for (size_t x = 0; x < 16; ++x)
    {
        for (size_t y = 0; y < 16; ++y)
        {
            grid[x, y, 0].type = defs::game::BlockType::GRASS_BLOCK;
        }
    }
    grid[4, 4, 1].type = defs::game::BlockType::GRASS_BLOCK;
    grid[6, 4, 1].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 2].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 3].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 4].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 5].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 6].type = defs::game::BlockType::GRASS_BLOCK;

    grid[5, 4, 7].type = defs::game::BlockType::GRASS_BLOCK;

    grid[5, 4, 8].type = defs::game::BlockType::GRASS_BLOCK;
    grid[5, 4, 9].type = defs::game::BlockType::GRASS_BLOCK;



    // 在0高度处放一层草方块 然后我可以让这个格调更大一点
}

void World::update(rg& r, f32 dt)
{
    player_sys::update(r, dt);
}

auto World::get_render_data() -> defs::game::RenderData
{
    if (!rd_dirty_)
    {
        return rd_;
    }
    defs::game::RenderData d{};
    std::mdspan grid(
        blocks_.data(), defs::game::WORLD_SIZE_X, defs::game::WORLD_SIZE_Y, defs::game::WORLD_SIZE_Z
    );

    for (size_t x = 0; x < defs::game::WORLD_SIZE_X; ++x)
    {
        for (size_t y = 0; y < defs::game::WORLD_SIZE_Y; ++y)
        {
            for (size_t z = 0; z < defs::game::WORLD_SIZE_Z; ++z)
            {
                const auto& b = grid[x, y, z];
                if (b.type == defs::game::BlockType::AIR)
                {
                    continue;
                }
                d.data.emplace_back(defs::game::RenderBlock{ .pos = { x, y, z }, .id = b.type });
            }
        }
    }

    rd_ = d;
    rd_dirty_ = false;

    return d;
}
} // namespace ss::game