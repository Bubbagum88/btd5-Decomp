# Tower research rules (Android 1.13)

How the city decides whether a tower upgrade tier can be researched, how long it takes, what the
Bloonstone "finish now" costs and what a rewarded ad does. Tier data comes from
`TowerUpgrades.json` (see [buildings.md](buildings.md)). Tiers are 0-based (`tier` 3 = 4th
upgrade). Addresses are image offsets. Ported in BTD5-bot `monkey-city/sim/src/research.rs`.

## Flow

1. The research button (`CUpgradeResearchButton`, handler 0x8e3a6c) binds callback 0x8e4e08 with
   (tower upgrade def, tier def, research building, tier, path).
2. 0x8e4e08: if the building is already researching this exact (path, tier), it is the
   **finish now** path (Bloonstone price below; spends with 0x7ffe1c, then completes with 0x77d248).
   Otherwise it runs the check 0x8e29cc. On 0: `SpendCash` 0x7e9f5c(city, cost, "TowerUpgrade")
   (city +0x1d0, posts `CCityCashUpdated`), then `SpendBloonstones` 0x7ffe1c(profile,
   bloonstoneCost), then posts `CTowerUpgradeStarted(def, path, tier)`.
3. `CUpgradeBuildingInfoPanel::vf80` (0xa04684) handles the event and calls `StartTowerResearch`
   0x77fffc with `start = now`, `end = now + (int)(time * 60)` (32-bit multiply, sign-extended;
   `time` is minutes, `now` = clock ms / 1000). No modifier touches the time.
4. 0x77fffc returns at once unless the building definition +0x1b8 (`buildingCategory`) is 1, `Upgrade`
   ([tower-caps.md](tower-caps.md)). It
   stores building +0x10 = start, +0x18 = end, +0x2c = `path & 0xf | tier << 4`, state +0x2d =
   `(state & ~0x18) | 0x8`.
5. Completion `CompleteTowerResearch` 0x77d248: state &= ~0x18; posts
   `CTowerUpgradeComplete(type, path, tier, xpGiven)`; if building +0x2b ≤ tier+1, sets the
   building level to tier+2 (0x7180b0); tier 3 also bumps a per-tower counter; building +0x18 = now;
   posts `CUpdateBuildingGraphic`. It runs from the timer dispatcher 0x77c630 (state bit 3) when the
   player taps a building whose timer shows done (`CCityScreen::vf47` 0xa608d8), or right after a
   Bloonstone finish.

## Check 0x8e29cc (bit mask, 0 = can research)

| Bit | Meaning |
|---|---|
| 0x200 | no upgrade definition (returned alone) |
| 0x10 | no research building, or not built (state bit 0) |
| 0x1 | already owned: 0x7e9630 `level[path] >= tier` (city +0x160 map by tower type) |
| 0x4 | building busy: state & 0x18 (tower **or** bloon research running) |
| 0x2 | tier > 0 and tier−1 on the same path not owned |
| 0x20 | some `requiresBuilding` id has no built copy (0x715648 count == 0) |
| 0x8 | city level (obfuscated u32 at city +0x30, compared as int) < `minTownLevel` |
| 0x80 | city cash (u64) < cost (unsigned, cost sign-extended) |
| 0x100 | profile Bloonstones (u64 at profile +0x248) < `bloonstoneCost` |
| 0x40 | only with 0x80: cash capacity 0x721e70 < cost |

- One research at a time per building is the 0x4 bit; it is per building, and every tower type has
  its own research building.
- `requiresBuilding`: every listed building must have a built copy (all of them, not any). In the
  1.13 data all 42 tier-4 upgrades need one, plus 6 tier-2 and 5 tier-3 (e.g. Camo upgrades need
  `CentreOfCamoCountermeasures`).
- `requiresUpgrade`, `requiresTerrain`, `requiresTerrainProperty` are **not** checked (all empty in
  1.13 data).
- 0x715648 counts buildings with id hash +0x20 == hash in world list +0x110, adding the BUILT bit.
  Quirk: its second loop over list +0x128 compares that list's hash but adds the BUILT bit of the
  +0x110 entry at the same index.
- Cash capacity 0x721e70 = `(int)((float)obf(city +0x230) + rulesMod("CityCashCapacity"))`
  (scvtf, fadd, fcvtzs).
- Cash is spent before the Bloonstone spend in 0x8e4e08; both pass the check first.

## Bloonstone finish price 0x6815d8

`seconds = end − now`; `minutes = ceil(seconds / 60)` (integer: `s/60 + (s%60 > 0)`). Then float
bands of (width minutes, minutes per Bloonstone), static table 0x1674070:
(30, 1), (90, 3), (240, 6), (1080, 12), (FLT_MAX, 18). For each band, `v = Clamp(left, 0, width)`
(0xc4c398), `left -= width`, `sum += v / per`, stop when `left <= 0`. Result `(int)ceil(sum)`
(0xc4c380 is `frintp`). Examples: 15 min → 15, 30 min → 30, 2 h → 60, 24 h → 190.

## Rewarded ads

- Button `CUpgradeResearchButton::vf51` (0x8e3930) asks `C_AdHandler` 0x6a7a70 to show a rewarded
  ad with placement `tower_research_timer`. 0x6a7a70 returns 0 when the ad provider reports no ad
  (vtable +0x80); that is the only gate found. No daily cap or cooldown is in this path; the button
  writes 38.0 to its +0x2ac (use not traced).
- The reward is given on `CAdRewardEvent` (from IronSource `nativeOnRewardedVideoAdRewarded`), by
  `C_AdHandler::vf9` (0x6a86c8, `give_building_timer_reduction_reward`). **Ad length does not
  matter**: the reward is a fixed amount granted once the ad network reports the reward.
- Amount: `AdRewards::get_ad_reward_timer_reduction` (0x6a487c) reads remote config
  `settings` → `ad_reward_timers` → `<timer type>` and falls back to the caller's default: **900 s
  (15 min)** for `tower_research_timer`, `bloon_research_timer`, `build_timer`, `upgrade_timer`;
  0x4f1a00 s (60 days) for `mvm_repair`.
- Apply (state bit 3 required, and only when the building's on-screen timer exists, 0x77f0f8):
  `start -= r; end = (end − old_start) + start`. No clamp; the timer widget is reset with 0x89df54.
- Timer widget remaining 0x89e234: `end − now`, or 0 once `end <= now`.

## In battle

A tower can only buy an upgrade the city has researched: 0xb57e28 calls 0x7e9630 with the number of upgrades already bought on
the path as `tier` ([battle-setup.md](battle-setup.md)).

## Not traced
- The writer of the owned-level map (city +0x160); the read side implies "highest tier index,
  −1/absent = none".
- What the second world list (+0x128) holds.
- When the timer widget sets its done flag (+0x158) that lets a tap complete the research.
