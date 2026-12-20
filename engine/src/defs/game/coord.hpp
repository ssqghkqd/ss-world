#pragma once

namespace ss::defs::game
{
constexpr vec3 UP = { 0.0f, 0.0f, 1.0f };

constexpr size_t WORLD_SIZE_X = 32;
constexpr size_t WORLD_SIZE_Y = 32;
constexpr size_t WORLD_SIZE_Z = 32;

/*
    定义z+为上，x+为右，y+为前
    x ⨯ y = z（右手系）
    east(x+)
    west(x_)
    north(y+)
    south(y-)
*/
} // namespace ss::defs::game