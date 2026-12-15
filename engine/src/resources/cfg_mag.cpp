// SPDX-License-Identifier: GPL-3.0-or-later
//
// engine/src/resources/cfg_mag.cpp
// Copyright (C) 2025-2026 ss
//

#include "resources/cfg_mag.hpp"

#include <string>
#include <yaml-cpp/yaml.h>

#include "defs/cfg/basic.hpp"
#include "defs/func.hpp"

#include "utils/file_utils.hpp"

namespace ss::res
{
eperr<void> CfgMag::load_basic(const std::filesystem::path& file_path)
{
    const auto content = TRY(utils::file_utils::read_file_to_string(file_path));

    try
    {
        auto basic = YAML::Load(content);
        basic_.game_name = basic["game_name"].as<std::string>();
        basic_.window_width = basic["window_width"].as<u32>();
        basic_.window_height = basic["window_height"].as<u32>();
    }
    catch (...)
    {
        RET_ERR("读取yaml错误"); // TODO
    }

    return {};
}

eperr<void> CfgMag::load_render(const std::filesystem::path& file_path)
{
    const auto content = TRY(utils::file_utils::read_file_to_string(file_path));

    render_.width = basic_.window_width;
    render_.height = basic_.window_height;
    try
    {
        auto render = YAML::Load(content);
        render_.vs_path = render["vs_path"].as<std::string>();
        render_.fs_path = render["fs_path"].as<std::string>();
        render_.bg_color = render["bg_color"].as<u32>();
    }
    catch (...)
    {
        RET_ERR("读取yaml错误"); // TODO
    }

    return {};
}

auto CfgMag::get_basic() -> defs::cfg::Basic
{
    return basic_;
}

auto CfgMag::get_render() -> defs::cfg::Render
{
    return render_;
}

} // namespace ss::res