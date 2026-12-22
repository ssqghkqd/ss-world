// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/camera.cpp
// Copyright (C) 2025-2026 ss
//

#include "render/camera.hpp"

#include "defs/game/comp.hpp"
#include "defs/game/game.hpp"

namespace ss::render
{

void Camera::camera_follow_player(rg& r)
{
    auto player = defs::game::find_player(r);

    auto& tf = r.get<defs::game::comp::Transform>(player);

    pitch = tf.pitch;
    yaw = tf.yaw;
    pos = tf.pos;
}

} // namespace ss::render