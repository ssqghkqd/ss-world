// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <bgfx/bgfx.h>

#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/event/input_state.hpp"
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

    vec3 pos_{ 0.0f, 0.0f, 0.0f };

    f32 dt_{};
    f32 t_{};

    f32 pitch_{};
    f32 yaw_{};

  public:
    Renderer() = default;
    ~Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    eperr<void> init(rg& r, const defs::cfg::Render& cfg);

    void render(f32 t, f32 dt);
    void frame();

  private:
    void handle_input(const defs::events::InputStateEvent& e);
};
} // namespace ss::render