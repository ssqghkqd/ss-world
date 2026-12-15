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

} // namespace ss

namespace ss::render
{

using defs::cfg::render::WindowType;

eperr<void> Renderer::init(const defs::cfg::Render& cfg)
{
    cfg_ = cfg;

    const auto& pd = cfg_.pd;
    const auto& width_ = cfg_.width;
    const auto& height_ = cfg_.height;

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

    bpd.nwh = pd.native_window_handle;
    bpd.ndt = pd.native_display_type;

    bgfx::Init init{};

    // 选择一个渲染后端，当设置为 RendererType::Enum::Count
    // 的时候，系统将默认选择一个平台，可以设置Metal，OpenGL ES，Direct 等
    init.type = bgfx::RendererType::Enum::Count;
    // 设置供应商接口Vendor PCI ID，默认设置为0将选择第一个设备来显示。
    init.vendorId = 0;
    // 设置分辨率大小
    init.resolution.width = width_;
    init.resolution.height = height_;
    // BGFX_RESET_VSYNC
    // 其作用主要是让显卡的运算和显示器刷新率一致以稳定输出的画面质量。
    init.resolution.reset = BGFX_RESET_VSYNC;
    init.platformData = bpd;
    bgfx::init(init);

    // -----
    vert_lt_.init();

    vbh_ = bgfx::createVertexBuffer(
        bgfx::makeRef(defs::render::rect_verts.data(), sizeof(defs::render::rect_verts)),
        vert_lt_.vert_layout
    );

    program_ = TRY(load_program(cfg));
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
    bgfx::submit(0, program_);

    bgfx::touch(0);
}

void Renderer::frame()
{
    bgfx::frame();
}
} // namespace ss::render