# Targeting and weapon firing (Android 4.8) — from decompiled code

Source: full Ghidra dump (20,272 functions), 2026-12-06. Image offsets as in `symbols/`.

## Choosing a target — `CBaseTower::FindTarget` (0x4b881c)
Mode = tower targeting mode (`tower+0x1FC`), unless the weapon overrides it
(`weapon+0xE4` set → `weapon+0xE8`). Bit-flag values:

| Mode | Search | Rule |
|---|---|---|
| `1` First | `FindFirst` 0x3ff9fc | in range; **furthest along the path** (`bloon+0x320`); tie → higher rank |
| `2` Last | `FindLast` 0x3ffe5c | in range; least far along; tie → lower rank |
| `4`, `0x10` Close | `FindClose` 0x4008a4 | nearest to the tower position, in range |
| `8` Strong | `FindStrong` 0x4002d0 | highest rank; tie → furthest along. Checks a priority list (`manager+0x3080`) first, then a second grid (`manager+0x1870`) |
| `0x20`,`0x40`,`0x80` | `FindFirstAnywhere` 0x40069c | First over the whole map, no range (infinite-range towers) |
| `0x100` | `FindAllInRange` 0x400bf4 + angle | among bloons in range, the one with the **smallest angle from the tower's facing**, limited to half the weapon's field of view |

`CBaseTower::FindTargetFar` (0x4b2e7c) is a second dispatcher with a fixed range of 1000
(modes 1, 2, 4, 8).

### In-range test (all range-limited searches)
```
candidate if: not popped, not paused, active,
              dist²(bloonPos, towerPos) <= (range + bloon.def.HitAddon)²   // def+0x44, HitAddon × 0.625
              and weapon.filter.Matches(bloon)                                // 0x43920c
```
Only MOAB-class bloons and bosses have a `HitAddon`, so towers reach them early (MOAB 45 × 0.625 = 28 units).
Ordinary bloons are measured to their centre. `TargetRange` itself is stored × 0.625 (see towers-and-timing §0).
Searches scan the 24×16 collision grid cells covering `pos ± range` plus a one-cell margin
(same grid as `docs/mechanics/projectiles.md`), then the off-grid list.

### `FindFirst` exactly (0x3ff9fc)
```
c0 = clamp((float)(int)((x - r) / cellW) + -1.0, 0, 23)   // float add, clamp in double, then (int)
c1 = clamp((float)(int)((x + r) / cellW) +  1.0, 0, 23)   // rows the same with y, cellH, 15
best = none
for col in c0..=c1: for row in r0..=r1: scan(gridA[col][row]); then scan(offGridA)
scan(list): for b in list (sorted distance desc, RBE desc):
    if best is none or b.distance > best.distance
                    or (b.distance == best.distance and RBE(b) > RBE(best))   // unsigned
        if eligible(b): best = b; break       // eligible: !popped, !paused, active, in range, filter
in range: fma(dx, dx, dy*dy) <= (HitAddon + range)^2      // dx/dy = bloon - tower; fmadd at 0x3ffc34
```
Exact ties keep the first bloon found. Ported: BTD5-bot `btd5/sim/src/targeting.rs`.

### Rank
`CBloon::GetRBE` (0x448c40) = `def+0x3C` (int, the bloon's RBE). Strong picks the highest; First/Last use it
as the tie-break. Read by the `.bloon` parser under a short key; most likely `RBE`
(**verify** against parsed values).

### Target filter — `CTargetingFilter::Matches` (0x43920c)
A list of rules, each on one bloon property from `CBloonTargetingFilter::GetProperty`
(0x4390bc): `1` type flag, `2` status flags (`+0x27C`), `4` `+0x280`, `8` immunity mask
(`+0x284`), `0x10` the bloon itself, `0x20` bloon ID (`+0x1C8`).
- "equals" rules (kind 1): any match → **rejected**
- mask rules: `(property & mask) != 0`, optionally inverted; all must pass
These come from the weapon/tower JSON filters (camo, MOAB-only, etc.).

## Firing — `CWeapon::Fire` (0x53228c)
```
if shots limit reached (+0x80 vs +0x78) or fire limit (+0x11C) reached: return
modifiers = tower's modifier stack (upgrades)
for each "every N shots" entry (map at +0x128): if shotCount % N == 0: add its modifier
shotCount += 1                                                     // +0x120
tasks = clone(weapon.Tasks)
for each task:
    apply modifiers (damage/pierce/speed/... from upgrades); camo detection from the stack
    register with the task manager
    aim: target = weapon target (+0xC0) if any; muzzle offset (+0x10C,+0x110) rotated by
         the tower's angle (+0x114 extra angle)
    task.Fire(target)
```
"Every Nth shot" upgrades are exact: `shotCount % N == 0`, counted per weapon.

## Not yet written up
Cooldown timer/`FireDelayTime` scheduling (tower update), `MultiFire`/`RandomFire`/
`TimerFire`/`AreaOfEffect`/status-effect tasks, the other movement types — all present in the
full dump; next passes.
