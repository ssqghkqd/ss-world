#pragma once

#include "defs/game/comp/player.hpp"
#include "defs/game/comp/tag.hpp"
#include <entt/entity/fwd.hpp>
namespace ss::defs::game
{
[[nodiscard]] inline auto find_player(rg& r) -> entt::entity
{
#ifndef NDEBUG
    u32 debug_player_count = 0;
#endif

    entt::entity player{};
    for (auto [entity] : r.view<comp::PlayerTag>().each())
    {
#ifndef NDEBUG
        ++debug_player_count;
#endif

        player = entity;
    }

    assert(debug_player_count == 1 && "玩家应该有且只有一个");
    return player;
}
} // namespace ss::defs::game