// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/utils/maths.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once
#include "defs/constant.hpp"
#include "defs/type.hpp"

namespace ss::utils::maths
{
template <typename T> [[nodiscard]] inline f32 length(const T& vec)
{
    return glm::length(vec);
}

template <typename T> [[nodiscard]] inline T normalize(const T& vec)
{
    return glm::normalize(vec);
}

f32 normalize_pitch(f32 pitch);
f32 normalize_yaw(f32 yaw);

vec3 pitch_yaw_2_front(f32 pitch, f32 yaw);

mat4 perspective(f32 fovy, f32 aspect, f32 z_near, f32 z_far);
} // namespace ss::utils::maths