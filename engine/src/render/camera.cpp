#include "render/camera.hpp"

#include "defs/constant.hpp"
#include "defs/game/appointment.hpp"
#include "defs/game/comp/player.hpp"
#include <cassert>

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