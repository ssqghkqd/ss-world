// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/defs/log.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once

#ifndef NDEBUG // debug
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE
#else
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO
#endif

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include "defs/constant.hpp"
#include "defs/type.hpp"

namespace ss::log
{
inline sptr<spdlog::logger> get_logger()
{
    static sptr<spdlog::logger> logger = []()
    {
        // 控制台彩色输出
        auto sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        sink->set_pattern("[%H:%M:%S][%^%l%$][%s:%# %!]: %v");

        auto lg = std::make_shared<spdlog::logger>("ss", sink);
        if constexpr (defs::state::IS_DEBUG)
        {
            lg->set_level(spdlog::level::trace);
        }
        else
        {
            lg->set_level(spdlog::level::info);
        }

        SPDLOG_LOGGER_INFO(lg, "日志设置完成");

        return lg;
    }();

    return logger;
}

inline void shutdown()
{
    spdlog::shutdown();
}
} // namespace ss::log

#define LG_TRACE(...) SPDLOG_LOGGER_TRACE(ss::log::get_logger(), __VA_ARGS__)
#define LG_DEBUG(...) SPDLOG_LOGGER_DEBUG(ss::log::get_logger(), __VA_ARGS__)
#define LG_INFO(...) SPDLOG_LOGGER_INFO(ss::log::get_logger(), __VA_ARGS__)
#define LG_WARN(...) SPDLOG_LOGGER_WARN(ss::log::get_logger(), __VA_ARGS__)
#define LG_ERROR(...) SPDLOG_LOGGER_ERROR(ss::log::get_logger(), __VA_ARGS__)
#define LG_CRI(...) SPDLOG_LOGGER_CRITICAL(ss::log::get_logger(), __VA_ARGS__)