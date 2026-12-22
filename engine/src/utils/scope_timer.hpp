// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/utils/scope_timer.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once
#include <chrono>
#include <string>
#include <utility>

#include "defs/log.hpp"

class ScopeTimer
{
  private:
    std::string name_{ "untitled" };
    std::chrono::time_point<std::chrono::steady_clock> start_{};

  public:
    ScopeTimer(const ScopeTimer&) = delete;
    ScopeTimer(ScopeTimer&&) = delete;
    ScopeTimer& operator=(const ScopeTimer&) = delete;
    ScopeTimer& operator=(ScopeTimer&&) = delete;

    explicit ScopeTimer(std::string name) :
        name_(std::move(name)), start_(std::chrono::steady_clock::now())
    {
    }

    ScopeTimer() : start_(std::chrono::steady_clock::now())
    {
    }

    ~ScopeTimer()
    {
        const auto end = std::chrono::steady_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start_);
        LG_DEBUG("{}: {}ms", name_, duration.count());
    }

  private:
};