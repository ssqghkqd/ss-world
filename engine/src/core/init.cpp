// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/core/init.cpp
// Copyright (C) 2025-2026 ss
//

#include "core/init.hpp"

#include "core/clock.hpp"
#include "core/input_reg.hpp"
#include "core/window.hpp"

#include "defs/cfg/cfg.hpp"
#include "defs/constant.hpp"
#include "defs/error.hpp"
#include "defs/type.hpp"

#include "game/world.hpp"
#include "render/renderer.hpp"
#include "resources/audio_mag.hpp"
#include "resources/cfg_mag.hpp"

namespace ss::core::init
{
void fill_reg(rg& r)
{
    r.ctx().emplace<entt::dispatcher>();

    r.ctx().emplace<Window>(r);
    r.ctx().emplace<render::Renderer>();
    r.ctx().emplace<game::World>();
    r.ctx().emplace<Clock>();
    r.ctx().emplace<input::InputRegister>(r);

    r.ctx().emplace<res::CfgMag>();
    r.ctx().emplace<res::AudioMag>();
}

eperr<void> load_config(rg& r)
{
    auto& cfgm = r.ctx().get<res::CfgMag>();
    TRY(cfgm.load_basic(defs::reference::cfg_basic_path));
    return {};
}

eperr<void> init_renderer(rg& r)
{
    auto& render = r.ctx().get<render::Renderer>();
    auto& window = r.ctx().get<Window>();
    auto& cfgm = r.ctx().get<res::CfgMag>();

    const auto pd = TRY(window.get_platform_window_data());
    const auto basic = cfgm.get_basic();

    TRY(render.init(
        {
            .r = &r,
            .pd = pd,
            .width = basic.window_width,
            .height = basic.window_height,
        }
    ));
    return {};
}

void init_basic(rg& r)
{
    auto& clock = r.ctx().get<Clock>();
    clock.start();
}

void init_game(rg& r)
{
    auto& world = r.ctx().get<game::World>();

    world.init(r);
}

eperr<void> init_window(rg& r)
{
    auto& window = r.ctx().get<Window>();

    const auto basic = r.ctx().get<res::CfgMag>().get_basic();

    TRY(window.init());
    TRY(window.create_window(basic.window_width, basic.window_height, basic.game_name.c_str()));

    return {};
}

eperr<void> init_audio(rg& r)
{
    auto& audio = r.ctx().get<res::AudioMag>();

    TRY(audio.init());

    const auto h = TRY(audio.load_sound("audio/internet-overdose.opus"));
    TRY(audio.play_sound(h, 5.0f));
    return {};
}

eperr<void> init(rg& r)
{
    fill_reg(r);

    TRY(load_config(r));

    init_basic(r);

    init_game(r);

    TRY(init_window(r));

    TRY(init_renderer(r));

    TRY(init_audio(r));

    return {};
}

} // namespace ss::core::init