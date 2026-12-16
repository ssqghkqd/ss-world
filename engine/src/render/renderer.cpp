// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.cpp
// Copyright (C) 2025-2026 ss
//

#include "defs/cfg/basic.hpp"
#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/render/shape.hpp"
#include "render/renderer.hpp"
#include "utils/file_utils.hpp"

#include <bgfx/bgfx.h>
#include <bimg/decode.h>
#include <bx/allocator.h>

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

eperr<void> Renderer::init(const defs::cfg::Render& cfg)
{
    cfg_ = cfg;

    const auto& pd = cfg_.pd;
    const auto& width = cfg_.width;
    const auto& height = cfg_.height;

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
    swapchain.width = width;
    swapchain.height = height;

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

    // -----
    vert_lt_.init();

    vbh_ = bgfx::createVertexBuffer(
        bgfx::makeRef(defs::render::rect_verts.data(), sizeof(defs::render::rect_verts)),
        vert_lt_.vert_layout
    );

    program_ = TRY(load_program(cfg));

    tex_ = TRY(load_texture("textures/missing.png"));
    tex_u_ = bgfx::createUniform("s_tex", bgfx::UniformType::Sampler);

    return {};
}

void Renderer::render()
{
    const auto& width_ = cfg_.width;
    const auto& height_ = cfg_.height;
    const auto& bg = cfg_.bg_color;

    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, bg, 1.0f, 0);
    bgfx::setViewRect(0, 0, 0, width_, height_);

    bgfx::setVertexBuffer(0, vbh_);
    bgfx::setTexture(0, tex_u_, tex_);
    bgfx::submit(0, program_);

    bgfx::touch(0);
}

void Renderer::frame()
{
    bgfx::frame();
}
} // namespace ss::render