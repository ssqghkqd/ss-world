// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/mesh_mag.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <span>

#include <bgfx/bgfx.h>

#include "defs/render/render.hpp"

namespace ss::render
{

struct Mesh
{
    bgfx::VertexBufferHandle vb{};
    bgfx::IndexBufferHandle ib{};
};

using MeshHandle = size_t;
class MeshMag
{
  private:
    defs::render::VertexLayout vert_lt_{};
    std::vector<Mesh> meshs_{};
    // 永远不删除，索引不失效

  public:
    MeshMag() = default;
    ~MeshMag() = default;
    MeshMag(const MeshMag&) = delete;
    MeshMag& operator=(const MeshMag&) = delete;
    MeshMag(MeshMag&&) = delete;
    MeshMag& operator=(MeshMag&&) = delete;

    eperr<void> init();

    void shutdown();

    auto create_mesh(
        std::span<const defs::render::Vertex> verts,
        std::span<const defs::render::VertexIndex> indexs
    ) -> MeshHandle;

    auto get_mesh(MeshHandle h) -> const Mesh&;

  private:
};
} // namespace ss::render