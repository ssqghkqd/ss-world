// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/core/app.cpp
// Copyright (C) 2025-2026 ss
//

#include "core/app.hpp"

#include "defs/log.hpp"
#include "defs/type.hpp"

#include "core/clock.hpp"
#include "core/init.hpp"
#include "core/window.hpp"

#include "game/world.hpp"
#include "render/renderer.hpp"
#include "resources/audio_mag.hpp"
#include "utils/scope_timer.hpp"

namespace ss::core
{
eperr<void> App::init()
{
    TRY(init::init(r_));
    return {};
}

i32 App::run()
{
    const auto e = init();
    if (!e.has_value())
    {
        LG_CRI("致命错误: \n{}", e.error().what());
        return 1;
    }
    LG_DEBUG("初始化成功，游戏开始");

    mainloop();
    shutdown();
    return 0;
}

void App::mainloop()
{
    auto& window = r_.ctx().get<Window>();
    auto& clock = r_.ctx().get<Clock>();
    auto& render = r_.ctx().get<render::Renderer>();
    auto& world = r_.ctx().get<game::World>();
    auto& audiom = r_.ctx().get<res::AudioMag>();

    clock.start();

    while (!window.is_should_close())
    {
        clock.update();
        window.poll_events();

        render.start_frame();

        world.update(r_, sc<f32>(clock.dt()));

        render.render_frame(r_, world.get_render_data());

        render.end_frame();

        audiom.clean_sound(sc<f32>(clock.dt()));
    }
}

void App::shutdown()
{
    auto& render = r_.ctx().get<render::Renderer>();

    render.shutdown();
    log::shutdown();
}
} // namespace ss::core