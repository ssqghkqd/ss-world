// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/camera.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

namespace ss::render
{

struct Camera
{
  public:
    f32 pitch{};
    f32 yaw{};
    vec3 pos{};

    Camera() = default;
    ~Camera() = default;
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;
    Camera(Camera&&) = delete;
    Camera& operator=(Camera&&) = delete;

    void camera_follow_player(rg& r);

  private:
};

} // namespace ss::render