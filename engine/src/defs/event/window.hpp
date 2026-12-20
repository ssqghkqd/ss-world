// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/event/window.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once
namespace ss::defs::events
{
struct WindowClose
{
};

struct WindowResized
{
    i32 width{};
    i32 heitght{};
};
} // namespace ss::defs::events