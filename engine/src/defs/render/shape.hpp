// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/render/shape.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include "defs/render/vertex.hpp"
namespace ss
{
constexpr u32 white = 0xFFFFFFFF; // ABGR 全白
// 生成一个矩形（两个三角形，共 6 个顶点，无索引）
// 中心在 (cx, cy)，尺寸 w × h，位于 z 平面
// 纹理完整铺满 [0,1] x [0,1]
constexpr std::array<defs::render::Vertex, 6> make_rect(f32 cx, f32 cy, f32 z, f32 w, f32 h)
{
    const f32 halfW = w * 0.5f;
    const f32 halfH = h * 0.5f;

    const f32 left = cx - halfW;
    const f32 right = cx + halfW;
    const f32 bottom = cy - halfH;
    const f32 top = cy + halfH;

    return { {
        // 第一个三角形：左下 -> 右下 -> 右上
        { .x = left, .y = bottom, .z = z, .u = 0.0f, .v = 1.0f, .abgr = white },
        { .x = right, .y = bottom, .z = z, .u = 1.0f, .v = 1.0f, .abgr = white },
        { .x = right, .y = top, .z = z, .u = 1.0f, .v = 0.0f, .abgr = white },

        // 第二个三角形：左下 -> 右上 -> 左上
        { .x = left, .y = bottom, .z = z, .u = 0.0f, .v = 1.0f, .abgr = white },
        { .x = right, .y = top, .z = z, .u = 1.0f, .v = 0.0f, .abgr = white },
        { .x = left, .y = top, .z = z, .u = 0.0f, .v = 0.0f, .abgr = white },
    } };
}

// 生成一个立方体（6 面 × 2 三角形 = 36 顶点，无索引）
// 中心在 (cx, cy, cz)，边长 size
// 每个面独立顶点，UV 铺满 [0,1] x [0,1]
constexpr std::array<defs::render::Vertex, 36> make_cube(f32 cx, f32 cy, f32 cz, f32 size)
{
    const f32 h = size * 0.5f;

    // 每个面：法线 n，面内横轴 a，面内纵轴 b
    // 顶点 = center + n*h + (±a)*h + (±b)*h
    struct Face
    {
        f32 nx, ny, nz; // 法线
        f32 ax, ay, az; // 面内横轴（对应 U 方向）
        f32 bx, by, bz; // 面内纵轴（对应 V 方向）
    };

    constexpr Face faces[6] = {
    // +X：从 +X 外侧看，右是 -Z，上是 +Y
    {  1, 0, 0,   0, 0,-1,   0, 1, 0 },
    // -X：从 -X 外侧看，右是 +Z，上是 +Y
    { -1, 0, 0,   0, 0, 1,   0, 1, 0 },
    // +Y：从 +Y 上方看，右是 +X，上是 -Z
    {  0, 1, 0,   1, 0, 0,   0, 0,-1 },
    // -Y：从 -Y 下方看，右是 +X，上是 +Z
    {  0,-1, 0,   1, 0, 0,   0, 0, 1 },
    // +Z：从 +Z 外侧看，右是 +X，上是 +Y
    {  0, 0, 1,   1, 0, 0,   0, 1, 0 },
    // -Z：从 -Z 外侧看，右是 -X，上是 +Y
    {  0, 0,-1,  -1, 0, 0,   0, 1, 0 },
};

    std::array<defs::render::Vertex, 36> out{};

    for (int i = 0; i < 6; ++i)
    {
        const Face& f = faces[i];

        // 四个角：(-a,-b) (+a,-b) (+a,+b) (-a,+b)
        // UV 对应：(0,1) (1,1) (1,0) (0,0)
        const f32 sign_u[4] = { -1, 1, 1, -1 };
        const f32 sign_v[4] = { -1, -1, 1, 1 };
        const f32 uv_u[4] = { 0, 1, 1, 0 };
        const f32 uv_v[4] = { 1, 1, 0, 0 };

        defs::render::Vertex corner[4]{};
        for (int k = 0; k < 4; ++k)
        {
            corner[k] = {
                .x = cx + f.nx * h + f.ax * (sign_u[k] * h) + f.bx * (sign_v[k] * h),
                .y = cy + f.ny * h + f.ay * (sign_u[k] * h) + f.by * (sign_v[k] * h),
                .z = cz + f.nz * h + f.az * (sign_u[k] * h) + f.bz * (sign_v[k] * h),
                .u = uv_u[k],
                .v = uv_v[k],
                .abgr = white,
            };
        }

        // 拆两个三角形：0-1-2, 0-2-3
        out[i * 6 + 0] = corner[0];
        out[i * 6 + 1] = corner[1];
        out[i * 6 + 2] = corner[2];
        out[i * 6 + 3] = corner[0];
        out[i * 6 + 4] = corner[2];
        out[i * 6 + 5] = corner[3];
    }

    return out;
}
} // namespace ss
namespace ss::defs::render
{
constexpr auto rect_verts = make_rect(0.0f, 0.0f, 0.0f, 1.0f, 1.0f);
constexpr auto cube_verts = make_cube(0.0f, 0.0f, 0.0f, 1.0f);

} // namespace ss::defs::render