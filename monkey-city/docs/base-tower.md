# What every tower does (`CBaseTower`, Android 1.13)

Matched in `tools/match/mc/BaseTower.cpp`, `TowerManager.cpp` and `TowerModifiers.cpp`. Read from the binary, not checked in
the game. The order of towers is in [tick-order.md](tick-order.md), weapons are in [weapons.md](weapons.md).

## Each tick (`Update` 0x87a0bc)
1. An inactive tower does nothing. The sprite and the building timer go on, also while the battle is paused; the rest doesn't.
2. A tower with a duration ages only while a round is running, and goes when its age reaches the duration (with
   the `TowerDuration` modifiers).
3. **Weapons.** Each slot is on or off (`SlotEnabled` 0x8802d4: modifiers can switch it), then `Shoot`.
   - With `FiresWeaponsInSequence`, only one slot of each group of `ActiveWeaponSlots` is asked per tick. The turn passes on
     when it fired, when it is off, or when its limited ammunition is gone. Weapons that the player aims are asked as well.
4. **Turning.** With `RotatesToTarget`, the tower faces the mean of the directions of its aiming weapons that have a target.
5. `FireWeaponsAndDestroy` removes the tower.
6. With `NumberOfShotsToFire`, the extra slots fire once that many shots were made, and the count starts again. Only
   slots that are ready fire. Original bug: the loop counts `SlotsToFireEveryNShots`, but takes the slot numbers from
   `SlotsToFireOnBloonEscape`.

## Finding a target (`Shoot` 0x87a6b0, `FindTarget` 0x87af00)
- The weapon's own target mode goes before the tower's. Modes: 1 first, 2 last, 4 and 0x10 closest, 8 strongest,
  0x20 / 0x40 / 0x80 the first on the screen at any range, 0x100 the bloon that needs the least turn, only within half of
  the weapon's arc (with modifiers) to either side.
- For a weapon that aims by itself, the range is measured from a point a tenth of the way from the tower to its muzzle.
- The weapon's filter gets one more rule if the tower can't see camo.
- A weapon that finds nothing and shares ranges then tries the other towers, the closest first, with their position
  and range. Only active towers with `CanSpotForTowers` count. Aircraft count with the range of the first tower they made.
- If the tower itself can't see camo but the lending one can, camo bloons are allowed for that search. Original bug: from
  then on the shot counts as seeing camo, also when another tower finds the target.

## Pops (`AddPops` 0x8795e8)
Pops also count for the tower that made this one. At `DestroyAfterPops` the slots of `SlotsToFireOnDestroyAfterPops` fire
without a target and the tower goes. Original bug: the test for an empty slot looks at the wrong index.

`OnBloonEscape` (0x87bf20) fires the slots of `SlotsToFireOnBloonEscape` at the bloon, if they are ready and their filter
accepts it.

## Buffs from other towers (`UpdateModifiers` 0x76e738, `Merge` 0x76e274)
Buffs of the same kind don't stack. For each number, the first buff found that changes a value of 100 by more than 0.01
wins, not the strongest; others are ignored. An aircraft takes the buffs of its base. The merged numbers are
cost, range, delay, cooldown, ability cooldown, cash per pop, popping power, camo and popping all bloons.

## Upgrades and price
The price of an upgrade is added to the tower's worth. `GetByCost` sorts by worth, highest first.

## Fields of the tower file (loader 0x6e2a04, copy 0x6e7d80)
| Key | Offset |
|---|---|
| `CanSpotForTowers` | +0x128 |
| `UseDefaultRangeSize`, `DefaultRangeSize` | +0x158 |
| `SkipFirstFrameWhenFiring`, `AnimationDontReset` | +0x161, +0x162 |
| `AnimationWeaponSlotIndex`, `PlayAllAnimationsOnFire` | +0x164, +0x168 |
| `DrawWeaponsOnTop`, `ConfirmLevel4FirstUpgrade` | +0x169, +0x16a |
| `FireWeaponsAndDestroy`, `DestroyAfterPops` | +0x16c, +0x170 |
| `CanBePlacedMultipleTimes` | +0x1bd |
| `KillOnBloonContact`, `BloonKillRadius` | +0x1c8, +0x1cc |
| `RotatesToTarget`, `TargetIsWeaponOrigin` | +0x219, +0x22c |
| `FiresWeaponsInSequence`, `ActiveWeaponSlots` | +0x22d, +0x230 |
| `SlotsToFireOnDestroyAfterPops`, `SlotsToFireOnBloonEscape` | +0x278, +0x2a0 |
| `SlotsToFireEveryNShots`, `NumberOfShotsToFire` | +0x2b8, +0x2d0 |
