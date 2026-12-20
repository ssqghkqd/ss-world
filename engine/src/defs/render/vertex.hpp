// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/render/vertex.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <bgfx/bgfx.h>

namespace ss::defs::render
{
struct Vertex
{
    // 顶点坐标
    f32 x{};
    f32 y{};
    f32 z{};

    // 纹理
    f32 u{};
    f32 v{};

    // 颜色
    u32 abgr{};
};

using VertexIndex = u16; // 一定是u16

struct VertexLayout
{
    bgfx::VertexLayout vert_layout{};

    void init()
    {
        vert_layout.begin()
            .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
            .add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
            .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
            .end();
    };
};
} // namespace ss::defs::render