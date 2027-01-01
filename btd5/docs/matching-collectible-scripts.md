# Collectible event scripting (`tools/match/src/menu/CollectibleScripts.cpp`)

The collectible event's pop-ups are Lua scripts. `0x596b94` (name is ours) gives their state six modules. Each is first removed from `_LOADED`, so the game's version replaces one already there.

| Module | Functions |
|---|---|
| `profile` | `get_monkeymoney_multiplier` (multiplier 101), `get_collectible_currency` (profile +0x4f8), `get_collectible_reward_index` (profile +0x4fc, plus 1), `give_collectible_currency`, `try_spend_collectible_currency`, `set_collectible_reward_index` (stores the argument minus 1 and sends `CollectibleRewardIndexUpdated`), `save` |
| `screen` | `kill` closes the pop-up |
| `sfx` | `play(name)` plays the sound and returns its number |
| `special_events` | `give_collectible_reward(event id, index from 1)`, `show_collectible_popup` (only on the track selection screen while a collectible event runs) |
| `ui` | `make_scissor`, `set_scissor_enabled`, `get_agent_avatar_icon`, `get_tower_avatar_icon` (`<name>_avatar`) |
| `window` | `has_borders` is true when the `InGameBorders` screen exists |

`special_events`, `ui` and `window` add their functions to the global table of that name when there is one.

A reward given by a script is always read with `doubled` true (`CGameRewardData::ReadFromJSON`, `0x4ac09c`).
