// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/macro.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#ifndef NDEBUG // debug
// 这是bgfx要求的
#define BX_CONFIG_DEBUG 1
#else
#define BX_CONFIG_DEBUG 0
#endif