// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/utils/maths.cpp
// Copyright (C) 2025-2026 ss
//

#include "utils/maths.hpp"

#include <algorithm>
#include <array>
#include <bgfx/bgfx.h>
#include <bx/math.h>
#include <cmath>
#include <glm/trigonometric.hpp>

namespace ss::utils::maths
{
f32 normalize_pitch(f32 pitch)
{
    return std::clamp(pitch, defs::maths::PITCH_MIN, defs::maths::PITCH_MAX);
}

f32 normalize_yaw(f32 yaw)
{
    return std::remainder(yaw, 2 * M_PI); // 搞到[-pi, pi]区间上
}

vec3 pitch_yaw_2_front(f32 pitch, f32 yaw)
{
    return vec3{ cos(pitch) * cos(yaw), cos(pitch) * sin(yaw), sin(pitch) };
    // z向上的的球坐标，pitch是向量与xz平面的夹角，yaw是向量在xz平面的投影相对于x+转过的角度
}

mat4 perspective(f32 fovy, f32 aspect, f32 z_near, f32 z_far)
{
    // 默认右手系
    std::array<f32, 16> mat{};
    bx::mtxProj(
        mat.data(),
        glm::degrees(fovy),
        aspect,
        z_near,
        z_far,
        bgfx::getCaps()->homogeneousDepth,
        bx::Handedness::Right
    );

    static_assert(sizeof(glm::mat4) == sizeof(float) * 16, "glm::mat4 layout unexpected");

    mat4 result{};
    std::memcpy(&result, mat.data(), sizeof(f32) * 16);
    return result;
}
} // namespace ss::utils::maths