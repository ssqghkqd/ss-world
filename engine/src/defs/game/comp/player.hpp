#pragma once
namespace ss::defs::game::comp
{

struct Transform
{
    vec3 pos{};
    f32 pitch{};
    f32 yaw{};
};

struct Velocity
{
    f32 v{};    // 速率
    vec3 dir{}; // 趋势方向
};
} // namespace ss::defs::game::comp