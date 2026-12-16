// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/cfg/render.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

namespace ss::defs::cfg
{
namespace render
{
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
} // namespace render

struct Render
{
    std::string vs_path{};
    std::string fs_path{};

    u32 width{};
    u32 height{};
    render::PlatformData pd{};

    u32 bg_color{ };
};
} // namespace ss::defs::cfg