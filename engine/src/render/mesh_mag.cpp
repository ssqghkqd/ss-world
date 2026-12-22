// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/mesh_mag.cpp
// Copyright (C) 2025-2026 ss
//

#include "render/mesh_mag.hpp"

#include <bgfx/bgfx.h>


#include "defs/render/render.hpp"

namespace ss::render
{

auto MeshMag::create_mesh(
    std::span<const defs::render::Vertex> verts, std::span<const defs::render::VertexIndex> indexs
) -> MeshHandle
{
    Mesh mesh{};
    mesh.vb = bgfx::createVertexBuffer(
        bgfx::makeRef(verts.data(), verts.size() * sizeof(defs::render::Vertex)),
        vert_lt_.vert_layout
    );
    mesh.ib = bgfx::createIndexBuffer(
        bgfx::makeRef(indexs.data(), indexs.size() * sizeof(defs::render::VertexIndex))
    );

    MeshHandle handle = meshs_.size(); // 新元素索引
    meshs_.push_back(std::move(mesh));
    return handle;
}

auto MeshMag::get_mesh(MeshHandle h) -> const Mesh&
{
    return meshs_[h];
}

eperr<void> MeshMag::init()
{
    vert_lt_.init();

    return {};
}

void MeshMag::shutdown()
{
    for (const auto& mesh : meshs_)
    {
        bgfx::destroy(mesh.vb);
        bgfx::destroy(mesh.ib);
    }
}

} // namespace ss::render