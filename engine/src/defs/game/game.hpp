// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/game/game.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include "defs/game/comp.hpp"

namespace ss::defs::game
{

inline constexpr vec3 UP = { 0.0f, 0.0f, 1.0f };

inline constexpr size_t WORLD_SIZE_X = 32;
inline constexpr size_t WORLD_SIZE_Y = 32;
inline constexpr size_t WORLD_SIZE_Z = 32;
/*
    定义z+为上，x+为右，y+为前
    x ⨯ y = z（右手系）
    east(x+)
    west(x_)
    north(y+)
    south(y-)
*/

inline constexpr f32 MOUSE_SENSITIVITY = 0.002f;
inline constexpr f32 PLAYER_MOVE_SPEED = 10.0f;

[[nodiscard]] inline auto find_player(rg& r) -> entt::entity
{
#ifndef NDEBUG
    u32 debug_player_count = 0;
#endif

    entt::entity player{};
    for (auto [entity] : r.view<comp::PlayerTag>().each())
    {
#ifndef NDEBUG
        ++debug_player_count;
#endif

        player = entity;
    }

    assert(debug_player_count == 1 && "玩家应该有且只有一个");
    return player;
}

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