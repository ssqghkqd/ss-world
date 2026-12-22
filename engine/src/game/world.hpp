// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/game/world.hpp
// Copyright (C) 2025-2026 ss
//

#pragma once
#include <array>

#include "defs/game/game.hpp"

namespace ss::game
{

class World
{
  private:
    std::array<
        defs::game::Block,
        defs::game::WORLD_SIZE_X * defs::game::WORLD_SIZE_Y * defs::game::WORLD_SIZE_Z>
        blocks_{};

    defs::game::RenderData rd_{};
    bool rd_dirty_{ true };

  public:
    World() = default;
    ~World() = default;
    World(const World&) = delete;
    World& operator=(const World&) = delete;
    World(World&&) = delete;
    World& operator=(World&&) = delete;

    void init(rg& rc);
    void update(rg& r, f32 dt);

    auto get_render_data() -> defs::game::RenderData;

  private:
};
} // namespace ss::game