// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <bgfx/bgfx.h>

#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/render/vertex.hpp"
#include "defs/type.hpp"

namespace ss::render
{
class Renderer
{
  private:
    defs::cfg::Render cfg_{};

    bgfx::VertexBufferHandle vbh_{};
    bgfx::ProgramHandle program_{};

    defs::render::VertexLayout vert_lt_{};

    bgfx::TextureHandle tex_{};
    bgfx::UniformHandle tex_u_{};

  public:
    Renderer() = default;
    ~Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    eperr<void> init(const defs::cfg::Render& cfg);

    void render();
    void frame();

  private:
};
} // namespace ss::render