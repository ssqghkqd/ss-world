// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/render/renderer.cpp
// Copyright (C) 2025-2026 ss
//

#include "defs/cfg/basic.hpp"
#include "defs/cfg/render.hpp"
#include "defs/error.hpp"
#include "defs/event/input_state.hpp"
#include "defs/input/key_code.hpp"
#include "defs/render/shape.hpp"
#include "render/renderer.hpp"
#include "utils/file_utils.hpp"
#include "utils/log/log_marco.hpp"

#include <bgfx/bgfx.h>
#include <bgfx/defines.h>
#include <bimg/decode.h>
#include <bx/allocator.h>

#include <cmath>
#include <entt/signal/fwd.hpp>
#include <glm/ext.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace ss
{
constexpr vec3 up = { 0, 1, 0 };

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
    init.reset = BGFX_RESET_NONE;
    init.swapChain = swapchain;
    init.platformData = bpd;
    bgfx::init(init);

    // -----
    vert_lt_.init();

    vbh_ = bgfx::createVertexBuffer(
        bgfx::makeRef(defs::render::cube_verts.data(), sizeof(defs::render::cube_verts)),
        vert_lt_.vert_layout
    );

    program_ = TRY(load_program(cfg));

    tex_ = TRY(load_texture("textures/grass_block.png"));
    tex_u_ = bgfx::createUniform("s_tex", bgfx::UniformType::Sampler);

    auto& dp = r.ctx().get<entt::dispatcher>();
    dp.sink<defs::events::InputStateEvent>().connect<&Renderer::handle_input>(this);
    return {};
}

void Renderer::render(f32 t, f32 dt)
{
    constexpr f32 w = M_PI_2; // 角速度
    constexpr f32 r = 2;

    t_ = t;
    dt_ = dt;
    const auto& bg = cfg_.bg_color;
    const auto& width = cfg_.width;
    const auto& height = cfg_.height;

    const auto model1 = glm::translate(mat4(1), r * vec3(sin(w * t_), 0.0f, cos(w * t)))
                        * glm::rotate(mat4(1), 2 * w * t_, vec3(1, 0, 0));

    const auto model3 = glm::translate(mat4(1), vec3(0.0f, 2 * r * cos(w * t), r * sin(w * t)))
                        * glm::rotate(mat4(1), -3 * w * t, vec3(0, 1, 0));

    const auto model4 = glm::translate(mat4(1), vec3(3 * r * cos(w * t), r * sin(w * t), 0.0f))
                        * glm::rotate(mat4(1), 67 * w * t, vec3(0, 0, 1));

    const auto model2 = glm::translate(mat4(1), vec3(0, 0, 0));

    const vec3 front = { cos(pitch_) * cos(yaw_), sin(pitch_), cos(pitch_) * sin(yaw_) };

    const auto view = glm::lookAt(pos_, pos_ + front, up);

    const f32 aspect = sc<f32>(width) / sc<f32>(height);
    const auto proj = glm::perspective(glm::radians(90.0f), aspect, 0.1f, 100.0f);

    // -----

    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, bg, 1.0f, 0);
    bgfx::setViewRect(0, 0, 0, width, height);

    bgfx::setViewTransform(0, glm::value_ptr(view), glm::value_ptr(proj));

    bgfx::setTransform(glm::value_ptr(model1));
    bgfx::setVertexBuffer(0, vbh_);
    bgfx::setTexture(0, tex_u_, tex_);
    bgfx::submit(0, program_);

    bgfx::setTransform(glm::value_ptr(model2));
    bgfx::setVertexBuffer(0, vbh_);
    bgfx::setTexture(0, tex_u_, tex_);
    bgfx::submit(0, program_);

    bgfx::setTransform(glm::value_ptr(model3));
    bgfx::setVertexBuffer(0, vbh_);
    bgfx::setTexture(0, tex_u_, tex_);
    bgfx::submit(0, program_);

    bgfx::setTransform(glm::value_ptr(model4));
    bgfx::setVertexBuffer(0, vbh_);
    bgfx::setTexture(0, tex_u_, tex_);
    bgfx::submit(0, program_);

    bgfx::touch(0);
}

void Renderer::frame()
{
    bgfx::frame();
}

void Renderer::handle_input(const defs::events::InputStateEvent& e)
{
    constexpr f32 v = 5.0f;
    constexpr f32 sensitivity = 0.002f;

    yaw_ += e.dx * sensitivity;
    pitch_ -= e.dy * sensitivity;

    pitch_ = glm::clamp(pitch_, glm::radians(-89.0f), glm::radians(89.0f));
    // 防万向节死锁

    const vec3 front = { cos(pitch_) * cos(yaw_), sin(pitch_), cos(pitch_) * sin(yaw_) };

    const vec3 front_xz = { front.x, 0.0f, front.z };

    vec3 dir{ 0, 0, 0 };

    if (e.key_state[sc<size_t>(defs::KeyCode::W)])
    {
        dir += front_xz;
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::S)])
    {
        dir += -front_xz;
    }

    if (e.key_state[sc<size_t>(defs::KeyCode::D)])
    {
        // 前 叉乘 上 = 右
        dir += glm::cross(front_xz, up);
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::A)])
    {
        // - 前 叉乘 上 = 左
        dir += -glm::cross(front_xz, up);
    }

    if (e.key_state[sc<size_t>(defs::KeyCode::SPACE)])
    {
        dir += up;
    }
    if (e.key_state[sc<size_t>(defs::KeyCode::LSHIFT)])
    {
        dir += -up;
    }

    if (glm::length(dir) > 0)
    {
        dir = glm::normalize(dir);
    }

    pos_ += v * dt_ * dir;
}

} // namespace ss::render