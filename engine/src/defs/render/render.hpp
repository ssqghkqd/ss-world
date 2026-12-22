// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/render/render.hpp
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

struct BlockMesh
{
    std::array<defs::render::Vertex, 24> verts{};        // 6 面 × 4 顶点
    std::array<defs::render::VertexIndex, 36> indices{}; // 6 面 × 2 三角形 × 3
};

struct CardMesh
{
    std::array<defs::render::Vertex, 8> verts{};
    std::array<defs::render::VertexIndex, 12> indices{};
};

namespace details
{
inline constexpr u32 white = 0xFFFFFFFF; // ABGR 全白
// 以 (x,y,z) 为中心、棱长为 size 生成立方体
constexpr BlockMesh make_block(f32 cx, f32 cy, f32 cz, f32 size)
{
    BlockMesh mesh{};
    const f32 h = size * 0.5f;       // 半棱长
    const f32 c[3] = { cx, cy, cz }; // 中心

    // 每个面四个角在 (t,b) 平面上的符号，顺序 0→1→2→3 为逆时针
    const f32 su[4] = { -1.0f, +1.0f, +1.0f, -1.0f };
    const f32 sv[4] = { -1.0f, -1.0f, +1.0f, +1.0f };
    // 对应 uv
    const f32 suv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };

    u32 vi = 0;
    u32 ii = 0;

    for (u32 axis = 0; axis < 3; ++axis)
    {                               // 0=X, 1=Y, 2=Z
        for (u32 side = 0; side < 2; ++side)
        {                           // 0=+面, 1=-面
            const f32 sign = (side == 0) ? 1.0f : -1.0f;

            // 构造正交基 (n, t, b)，满足 t × b = n
            f32 n[3] = { 0, 0, 0 }; // 法线方向
            f32 t[3] = { 0, 0, 0 }; // 切向（u 方向）
            f32 b[3] = { 0, 0, 0 }; // 副切向（v 方向）
            n[axis] = sign;
            t[(axis + 1) % 3] = sign;
            b[(axis + 2) % 3] = 1.0f;
            // 因为 (e_{a+1} × e_{a+2}) = e_a，所以 t × b 恒等于 n，
            // 顶点按 0→1→2 排列时叉积指向 (+n)，即为逆时针朝外。

            for (u32 k = 0; k < 4; ++k)
            {
                auto& vert = mesh.verts[vi + k];
                vert.x = c[0] + (h * (n[0] + su[k] * t[0] + sv[k] * b[0]));
                vert.y = c[1] + (h * (n[1] + su[k] * t[1] + sv[k] * b[1]));
                vert.z = c[2] + (h * (n[2] + su[k] * t[2] + sv[k] * b[2]));
                vert.u = suv[k][0];
                vert.v = suv[k][1];

                vert.abgr = white;
            }

            // 一个四边形拆成两个三角形
            const u16 local[6] = { 0, 1, 2, 0, 2, 3 };
            for (u32 k = 0; k < 6; ++k)
            {
                mesh.indices[ii + k] = vi + local[k];
            }

            vi += 4; // 每面 4 个顶点 → 6 面共 24
            ii += 6; // 每面 6 个索引 → 6 面共 36
        }
    }
    return mesh;
}

// (cx,cy) 为中心、size × size 的方形薄片，厚度 thickness 沿 Z 居中
// 即 z ∈ [-thickness/2, +thickness/2]
// 正反两面法线都朝外，两侧看纹理都正立不镜像
constexpr CardMesh make_card(f32 cx, f32 cy, f32 size, f32 thickness = 0.001f)
{
    CardMesh mesh{};
    const f32 h = size * 0.5f;
    const f32 hz = thickness * 0.5f;

    // 四个角在面内的符号，0→1→2→3 逆时针
    const f32 su[4] = { -1.0f, +1.0f, +1.0f, -1.0f };
    const f32 sv[4] = { -1.0f, -1.0f, +1.0f, +1.0f };
    const f32 suv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };

    u32 vi = 0;
    u32 ii = 0;

    for (u32 side = 0; side < 2; ++side)
    {
        // side 0 = 正面(+Z)，side 1 = 背面(-Z)
        const f32 sign = (side == 0) ? 1.0f : -1.0f; // 面朝向 / z 偏移方向
        const f32 ux = sign;                         // u 轴方向：+X / -X

        for (u32 k = 0; k < 4; ++k)
        {
            Vertex& v = mesh.verts[vi + k];
            v.x = cx + (su[k] * h * ux);             // 背面 x 取反，u 沿 -X
            v.y = cy + (sv[k] * h);
            v.z = sign * hz;
            v.u = suv[k][0];
            v.v = suv[k][1];

            v.abgr = white;
        }

        const u16 local[6] = { 0, 1, 2, 0, 2, 3 };
        for (u32 k = 0; k < 6; ++k)
        {
            mesh.indices[ii + k] = vi + local[k];
        }

        vi += 4; // 8
        ii += 6; // 12
    }
    return mesh;
}
} // namespace details

// 常量
inline constexpr auto BLOCK_VERT_DATA = details::make_block(0.5f, 0.5f, 0.5f, 1.0f);
inline constexpr auto CARD_VERT_DATA = details::make_card(0.5f, 0.5f, 1.0f);
inline constexpr f32 FOV = M_PI * 0.5f;
inline constexpr auto BG_COLOR = 0x78A7FFFF;

inline constexpr auto VS_PATH = "shaders/vs.bin";
inline constexpr auto FS_PATH = "shaders/fs.bin";


enum class WindowType : u8
{
    WAYLAND,
    X11,
    WIN32,
    COCOA, // macos

    OTHER,
};

struct PlatformData
{
    WindowType type{ WindowType::OTHER };
    void* native_window_handle{};
    void* native_display_type{};
};

struct Init
{
    rg* r{};
    PlatformData pd{};
    u32 width{};
    u32 height{};
};


} // namespace ss::defs::render