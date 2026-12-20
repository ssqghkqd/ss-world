// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.cpp
// Copyright (C) 2025-2026 ss
//

#include "render/renderer.hpp"

#include <bx/math.h>

#include <bgfx/bgfx.h>
#include <bgfx/defines.h>
#include <bimg/decode.h>
#include <bx/allocator.h>
#include <cmath>
#include <entt/signal/fwd.hpp>
#include <glm/ext.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>

#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/event/window.hpp"
#include "defs/game/block.hpp"
#include "defs/game/coord.hpp"

#include "defs/render/shape.hpp"

#include "defs/render/vertex.hpp"
#include "utils/file_utils.hpp"
#include "utils/maths.hpp"

namespace ss
{
eperr<bgfx::ProgramHandle> load_program(const defs::cfg::Render& cfg)
{
    const auto vs = TRY(utils::file_utils::read_file_to_bytes(cfg.vs_path));

    const auto fs = TRY(utils::file_utils::read_file_to_bytes(cfg.fs_path));

    const bgfx::Memory* vc_mem = bgfx::copy(vs.data(), vs.size());
    const bgfx::Memory* fc_mem = bgfx::copy(fs.data(), fs.size());

    bgfx::ShaderHandle vsh = bgfx::createShader(vc_mem);
    bgfx::ShaderHandle fsh = bgfx::createShader(fc_mem);

    return bgfx::createProgram(vsh, fsh, true); // true 表示 destroy shader handles
}

eperr<bgfx::TextureHandle> load_texture(const std::string& path)
{
    const auto tex = TRY(utils::file_utils::read_file_to_bytes(path));

    bx::DefaultAllocator alloc{};
    const auto* img = bimg::imageParse(&alloc, tex.data(), tex.size());
    if (!img)
    {
        RET_ERR("解析图片错误");
    }

    const auto* mem = bgfx::copy(img->m_data, img->m_size);

    auto texh = bgfx::createTexture2D(
        img->m_width,
        img->m_height,
        img->m_numMips > 1,
        img->m_numLayers,
        sc<bgfx::TextureFormat::Enum>(img->m_format),
        BGFX_TEXTURE_NONE | BGFX_SAMPLER_NONE,
        mem
    );
    return texh;
}

} // namespace ss

namespace ss::render
{

using defs::cfg::render::WindowType;

eperr<void> Renderer::init(rg& r, const defs::cfg::Render& cfg)
{
    cfg_ = cfg;

    const auto& pd = cfg_.pd;
    width_ = cfg_.width;
    height_ = cfg_.height;

    bgfx::PlatformData bpd{};
    switch (pd.type)
    {
    case WindowType::OTHER:
        RET_ERR("不支持的平台");
    case WindowType::WAYLAND:
        bpd.type = bgfx::NativeWindowHandleType::Enum::Wayland;
        break;
    default:
        bpd.type = bgfx::NativeWindowHandleType::Enum::Default;
        break;
    }

    bgfx::SwapChain swapchain{};

    swapchain.ndt = cfg.pd.native_display_type;
    swapchain.nwh = cfg.pd.native_window_handle;
    swapchain.width = width_;
    swapchain.height = height_;
    swapchain.formatDepthStencil = bgfx::TextureFormat::D24S8; // 打开深度缓冲区！！设置24位精度

    bgfx::Init init{};
    // 选择一个渲染后端，当设置为 RendererType::Enum::Count
    // 的时候，系统将默认选择一个平台，可以设置Metal，OpenGL ES，Direct 等
    init.type = bgfx::RendererType::Enum::Count;
    // 设置供应商接口Vendor PCI ID，默认设置为0将选择第一个设备来显示。
    init.vendorId = 0;
    // BGFX_RESET_VSYNC
    // 其作用主要是让显卡的运算和显示器刷新率一致以稳定输出的画面质量。
    init.reset = BGFX_RESET_VSYNC;
    init.swapChain = swapchain;
    init.platformData = bpd;

    bgfx::init(init);

    bgfx::setDebug(BGFX_DEBUG_TEXT | BGFX_DEBUG_STATS);

    swapchain_ = swapchain;

    // -----
    TRY(mesh_mag_->init());

    block_mesh_ = mesh_mag_->create_mesh(
        defs::render::BLOCK_VERT_DATA.verts, defs::render::BLOCK_VERT_DATA.indices
    );
    card_mesh_ = mesh_mag_->create_mesh(
        defs::render::CARD_VERT_DATA.verts, defs::render::CARD_VERT_DATA.indices
    );

    program_ = TRY(load_program(cfg));

    grass = TRY(load_texture("textures/grass_block.png"));
    picture = TRY(load_texture("textures/picture.png"));
    sampler = bgfx::createUniform("s_tex", bgfx::UniformType::Sampler);

    auto& dp = r.ctx().get<entt::dispatcher>();
    dp.sink<defs::events::WindowResized>().connect<&Renderer::handle_window_resized>(this);

    set_viewrect_and_proj();

    return {};
}

void Renderer::start_frame()
{
}

void Renderer::render_frame(rg& r, const defs::game::RenderData& data, f32 t)
{
    cam_->camera_follow_player(r);

    const auto& bg = cfg_.bg_color;

    const vec3 front = utils::maths::pitch_yaw_2_front(cam_->pitch, cam_->yaw);

    const auto view = glm::lookAt(cam_->pos, cam_->pos + front, defs::game::UP);

    // -----

    bgfx::setViewTransform(0, glm::value_ptr(view), glm::value_ptr(proj_));

    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, bg, 1.0f, 0);

    render_blocks(data);
    render_pic(t);
    bgfx::touch(0);
}

void Renderer::end_frame()
{
    bgfx::frame();
}

void Renderer::handle_window_resized(const defs::events::WindowResized& e)
{
    width_ = sc<u32>(e.width);
    height_ = sc<u32>(e.heitght);

    rebuild_swapchain();
    set_viewrect_and_proj();
}

void Renderer::render_pic(f32 t)
{
    constexpr f32 w = M_PI * 0.5f; // 角速度
    constexpr f32 radius = 10.0f;

    const auto& mesh = mesh_mag_->get_mesh(card_mesh_);

    mat4 model = mat4(1.0f);
    model = glm::translate(mat4(1.0f), { 0.0f, 0.0f, 10.0f });
    model = glm::rotate(model, glm::radians(-90.0f), { 1.0f, 0.0f, 0.0f });

    model = glm::translate(model, { radius * sin(w * t), 0.0f, radius * cos(w * t) });
    model = glm::rotate(model, w * t, { 0.0f, 1.0f, 0.0f });

    model = glm::scale(model, 5.0f * vec3{ 1.0f, 1.0f, 1.0f });

    // 这个是让这个图片转的最重要的地方好吧 太难绷了

    bgfx::setTransform(glm::value_ptr(model));
    bgfx::setVertexBuffer(0, mesh.vb);
    bgfx::setIndexBuffer(mesh.ib);
    bgfx::setTexture(0, sampler, picture);
    bgfx::setState(state_);

    bgfx::submit(0, program_);
}

void Renderer::render_block(ivec3 pos, defs::game::BlockType id)
{
    if (id == defs::game::BlockType::AIR)
    {
        return;
    }
    const auto& mesh = mesh_mag_->get_mesh(block_mesh_);

    auto model = glm::translate(mat4(1.0f), sc<vec3>(pos));
    bgfx::setTransform(glm::value_ptr(model));
    bgfx::setVertexBuffer(0, mesh.vb);
    bgfx::setIndexBuffer(mesh.ib);
    bgfx::setTexture(0, sampler, grass);
    bgfx::setState(state_);

    bgfx::submit(0, program_);
}

void Renderer::render_blocks(const defs::game::RenderData& data)
{
    for (const auto& block : data.data)
    {
        render_block(block.pos, block.id);
    }
}

void Renderer::set_viewrect_and_proj()
{
    bgfx::setViewRect(0, 0, 0, width_, height_);
    const f32 aspect = sc<f32>(width_) / sc<f32>(height_);
    proj_ = glm::perspectiveRH_ZO(glm::radians(90.0f), aspect, 0.1f, 100.0f);
}

void Renderer::rebuild_swapchain()
{
    swapchain_.height = height_;
    swapchain_.width = width_;
    bgfx::reset(BGFX_RESET_VSYNC, &swapchain_);
}

void Renderer::shutdown()
{
    mesh_mag_->shutdown();
    bgfx::shutdown();
}

} // namespace ss::render