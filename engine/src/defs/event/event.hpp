// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/event/event.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#include <bitset>

#include "defs/input/key_code.hpp"

namespace ss::defs::events
{
struct InputStateEvent
{
    // 键盘
    std::bitset<KeyCount> key_state{};

    // 鼠标
    std::bitset<ButtonCount> button_state{};

    f32 dx{};
    f32 dy{};
};
struct WindowClose
{
};

struct WindowResized
{
    i32 width{};
    i32 heitght{};
};
} // namespace ss::defs::events