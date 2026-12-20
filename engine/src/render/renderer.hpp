// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <bgfx/bgfx.h>
#include <bgfx/defines.h>
#include <memory>

#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/event/input_state.hpp"
#include "defs/event/window.hpp"
#include "defs/game/render_data.hpp"
#include "defs/render/vertex.hpp"
#include "defs/type.hpp"
#include "render/camera.hpp"
#include "render/mesh_mag.hpp"
#include "render/texture_mag.hpp"

namespace ss::render
{
class Renderer
{
  private:
    defs::cfg::Render cfg_{};

    uptr<MeshMag> mesh_mag_{ std::make_unique<MeshMag>() };
    uptr<TextureMag> tex_mag_{ std::make_unique<TextureMag>() };

    MeshHandle block_mesh_{};
    MeshHandle card_mesh_{};

    TextureHandle picture_{};

    bgfx::ProgramHandle program_{};

    bgfx::UniformHandle sampler{};

    bgfx::SwapChain swapchain_{};

    uptr<Camera> cam_{ std::make_unique<Camera>() };

    mat4 proj_{};

    u32 width_{};
    u32 height_{};

    u64 state_{ BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_WRITE_Z
                | BGFX_STATE_DEPTH_TEST_LESS | BGFX_STATE_CULL_CW };

  public:
    Renderer() = default;
    ~Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    eperr<void> init(rg& r, const defs::cfg::Render& cfg);

    void start_frame();
    void render_frame(rg& r, const defs::game::RenderData& data, f32 t);
    void end_frame();

    void shutdown();

  private:
    void handle_window_resized(const defs::events::WindowResized& e);

    void render_block(ivec3 pos, defs::game::BlockType id);

    void render_blocks(const defs::game::RenderData& data);

    void render_pic(f32 t);

    void set_viewrect_and_proj();

    void rebuild_swapchain();

    eperr<void> bind_blocks_texture();
};
} // namespace ss::render