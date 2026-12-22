// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/game/comp.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

namespace ss::defs::game::comp
{
struct PlayerTag
{
};

struct BlockTag
{
};
struct EntityTag
{
};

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