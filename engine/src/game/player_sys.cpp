// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/game/player_sys.cpp
// Copyright (C) 2025-2026 ss
//

#include "game/player_sys.hpp"

#include <entt/entity/fwd.hpp>
#include <entt/signal/fwd.hpp>

#include "defs/event/event.hpp"
#include "defs/game/comp.hpp"
#include "defs/game/game.hpp"

#include "utils/maths.hpp"

namespace ss::game::player_sys
{

static void create_player(rg& r)
{
    auto p = r.create();
    r.emplace<defs::game::comp::PlayerTag>(p);
    r.emplace<defs::game::comp::Transform>(p);
    auto& vc = r.emplace<defs::game::comp::Velocity>(p);

    vc.v = defs::game::PLAYER_MOVE_SPEED; // TODO 硬编码
}

static void handle_input_to_player_move(rg& r, const defs::events::InputStateEvent& e)
{
    auto p = defs::game::find_player(r);
    auto& tf = r.get<defs::game::comp::Transform>(p);
    auto& vc = r.get<defs::game::comp::Velocity>(p);

    auto& yaw = tf.yaw;
    auto& pitch = tf.pitch;

    yaw -= e.dx * defs::game::MOUSE_SENSITIVITY;
    pitch -= e.dy * defs::game::MOUSE_SENSITIVITY;

    pitch = utils::maths::normalize_pitch(pitch);
    yaw = utils::maths::normalize_yaw(yaw);

    const vec3 front = utils::maths::pitch_yaw_2_front(pitch, yaw);

    const vec3 front_xy = { front.x, front.y, 0.0f }; // 取水平面分量，防止玩家乱飞

    vec3 dir{ 0, 0, 0 };

    if (e.key_state[sc<size_t>(defs::KeyCode::W)])
    {
        dir += front_xy;
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::S)])
    {
        dir += -front_xy;
    }

    if (e.key_state[sc<size_t>(defs::KeyCode::D)])
    {
        // 前 叉乘 上 = 右
        dir += glm::cross(front_xy, defs::game::UP);
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::A)])
    {
        // - 前 叉乘 上 = 左
        dir += -glm::cross(front_xy, defs::game::UP);
    }

    if (e.key_state[sc<size_t>(defs::KeyCode::SPACE)])
    {
        dir += defs::game::UP;
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::LSHIFT)])
    {
        dir += -defs::game::UP;
    }

    if (glm::length(dir) > 0) // 大于0才归一化，否则会nan
    {
        dir = glm::normalize(dir);
    }

    vc.dir = dir;
}

static void register_player(rg& r)
{
    auto& dp = r.ctx().get<entt::dispatcher>();
    dp.sink<defs::events::InputStateEvent>().connect<&handle_input_to_player_move>(r);
    // 这里传递的是第一个参数
}

static void update_player_move(rg& r, f32 dt)
{
    auto p = defs::game::find_player(r);
    auto& tf = r.get<defs::game::comp::Transform>(p);
    auto& vc = r.get<defs::game::comp::Velocity>(p);

    tf.pos += vc.dir * vc.v * dt;
}

void init(rg& r)
{
    create_player(r);
    register_player(r);
}

void update(rg& r, f32 dt)
{
    update_player_move(r, dt);
}

} // namespace ss::game::player_sys