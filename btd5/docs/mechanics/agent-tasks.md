# Radadactyl, Redeploy and Tower Boost tasks (Android 4.8)

Small weapon tasks used by special agents and consumables. Addresses are image offsets; vf51 = Fire,
vf3 = Update, vf48 = Clone, vf 0x1a8 = Terminate.

## Radadactyl egg cycle

`Radadactyl.tower` has five slots, each `Radadactyl.weapon`, only slot 0 active. The egg weapon
(`TotalAmmo 1`, `FiresOnRoundEnd`, `CooldownTime 60`) runs `TimerFire 1.9 s` →
`LaunchAircraft RadadactylPlane.tower` (with a `ResetCooldown` subtask) and `EnableNextWeaponSlot
{Loop, DisableCurrentSlot}`.

### `EnableNextWeaponSlot` — `CEnableNextWeaponSlotTask` (ctor 0x571a28, factory case 0x3efb44)
`Loop` → +0x199, `DisableCurrentSlot` → +0x19a (bools, 0x376298). Fire (0x571ad4):
```
slot = CBaseTower::FindSlotOfWeapon(tower, weapon)     // 0x4b7c90
if slot:
    i = CBaseTower::FindSlotIndex(tower, slot) + 1      // 0x4b7c58, −1 when absent
    if Loop: i = i % slotCount                         // unsigned 64-bit division of (long)i
    if DisableCurrentSlot: slot.active(+0x10) = 0
    if i < slotCount: slots[i].active = 1
Terminate
```

### `ResetCooldown` — `CResetCooldownWeaponTask` (ctor 0x57f848, 0x1b8 bytes)
The name is the game's; the effect is a **restart**. Fire (0x57f9e4): `+0x1b0 =` the last tower in the task
tower's child-tower vector (`tower+0x118..+0x120`, the aircraft `LaunchAircraft` just made), then subscribe
`CTowerRemovedEvent`. When that tower is removed (vf58 0x57fa50, thunk 0x57fa8c):
`CWeapon::RestartCooldown(weapon)` (0x530fc0: timer +0x60 = 0, state +0x58 = 1, then the empty tower hook
0x4b7188), then Terminate. So the egg starts a full 60 s cooldown (rounds only, `FiresOnRoundEnd`) when its
plane dies.

### Plane lifetime — `DestroyAfterPops` (`CBaseTower::AddPops` 0x4b718c)
`RadadactylPlane.tower`: `DestroyAfterPops 100` (+0x188), `SlotsToFireOnDestroyAfterPops [2]` (+0x278 int
vector).
```
AddPops(tower, n, bloon):
    if tower.parent(+0x2d8): parent.AddPops(n)          // vf 0x198
    elif bloon: bloon+0x2e8 = tower.type(+0x108), bloon+0x2f0 = tower+0x110
    tower.pops(+0x130) += n
    if !removed(+0x184) and DestroyAfterPops > 0 and pops >= DestroyAfterPops:
        for i, s in enumerate(SlotsToFireOnDestroyAfterPops):
            if s >= 0 and s < slotCount and slots[i] != null and slots[s].weapon:   // note: slots[i]
                weapon.target(+0xc0) = 0 ; CWeapon::Fire(weapon)                  // vf 0x68
        removed = 1
```
The null check reads `slots[i]` (the list index), not `slots[s]`; harmless for the shipped `[2]`.

Caller: `CApplyDamageTask::Apply` (0x560620) calls `AddPops(tower, 1, bloon)` once per hit, after
`TakeDamage`, when the bloon came out popped (+0x298). So a pop counts one per bloon popped by a damage
task, not per layer, and children popped later by their own hits count again.
Slot 2 is `RadadactylPlaneRestoreAmmo.weapon`, which gives the egg its ammo back.

### `ResetPopCount` — `CResetPopCountTask` (ctor 0x57ff90)
Fire (0x58001c): `tower.pops(+0x130) = 0`, Terminate. The plane's slot 1
(`RadadactylPlaneResetPops.weapon`, `FiresOnRoundEnd`) fires it each round end, so the 100 pops must
come within one round.

### Sim port (BTD5-bot `btd5/sim`)
Ported: `Tower::pops`, `Sim::add_pops` (parent forward, DestroyAfterPops with the `slots[i]` check),
`TaskKind::{ResetPopCount, EnableNextSlot, ResetCooldown}`, and `LaunchAircraft` / `EnableNextWeaponSlot` as
`TimerFire` children. Assumptions (not verified against the game): pops from a damage hit are credited at
the end of the sim's projectile, tower and aircraft phases rather than inside the hit; the `ResetCooldown`
task is armed even when `MaxAircraft` blocked the launch (it then watches whichever plane is newest).

## `RedeployTower` — `CRedeployTowerTask` (ctor 0x57e6f8, factory case 0x3efa70)
Used by `HeliPilotAircraft/Redeploy.weapon` (an ability, cooldown 60). Fire (0x57e718) opens the
`InGameTowerSelectionScreen` on the `GameScreen` for the task's tower (screen push 0x75dcf4); the move itself
is UI (the heli's `RedeployTower` flight mode is in `aircraft.md`). Update (0x57e82c) terminates at once.

## `TowerBoost` — `CTowerBoostTask` (ctor 0x584d84)
Used by `GameDummy/BloonScrambler.weapon` (the Bloon Scrambler consumable). Fire (0x584df4):
```
screen = GameScreen ; dummy = screen+0x888 (the consumables tower)
w = first weapon in dummy's slots whose Type (+0x5c) == 195 (TowerBoost)
if w:
    oldTimer = w+0x60 ; oldState = w+0x58
    CWeapon::Fire(w)                                   // the 30 s ×0.5 cooldown/fire-delay boost
    CWeapon::RestartCooldown(w)                        // 0x530fc0
    c = stack.Cooldown(w.CooldownTime)  (AbilityCooldown when ManuallyFired)  − 30
    if oldState == 1: c = min(c, oldTimer)             // the getter is called again when c < oldTimer
    w+0x60 = c                                         // timer counts up to the cooldown
game+0x178 = 1
```
So the scrambler triggers a free Tower Boost and leaves its button with 30 s of cooldown left, or more if it
was already cooling down with more than 30 s to go. It does not terminate itself here.

## `CWeaponTaskMovement` (ctor 0x595394)
A movement that does nothing: ctor stores the type, vf5 (0x5953bc) stores the owner, vf6 (Update) is empty.
