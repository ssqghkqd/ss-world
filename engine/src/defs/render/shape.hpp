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
} // namespace ss
namespace ss::defs::render
{
constexpr auto rect_verts = make_rect(0.0f, 0.0f, 0.0f, 1.0f, 1.0f);
}