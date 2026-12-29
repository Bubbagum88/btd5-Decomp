# CreateTower — Shadow Double and Engineer sentries (Android 4.8)

Addresses are image offsets. `CCreateTowerTask` is task type 20 (ctor 0x56d000, size 0x1d0,
factory case 0x3efadc in 0x3ef814).

## JSON

| Key | Offset | Type | Default |
|---|---|---|---|
| `TowerType` | +0x1b0 | tower type flag (enum reader 0x3ba95c on the tower name table) | 0 |
| `TowerColour` | +0x1cc | RGBA (tint only) | 255,255,255,255 |
| `TowerLifetime` | +0x1c4 | float; present sets +0x1c0 | 0 / false |
| `HasParentTower` | +0x1c8 | bool | false |
| `UseParentTowerUpgradeLevel` | +0x1c9 | bool | false |

Shipped users: `NinjaMonkey/ShadowDouble.weapon` (under a `RandomFire` with
`OnlyTargetPlacementLocations`, lifetime 10, no parent) and the Engineer's `SpawnTurret` /
`SpawnTurretTier4` (under `RandomFire` → `Effect`, lifetime 25, parent, parent levels).

## Fire (vf51 0x56d214), args (x, y, dx, dy)

```
owner = tower of the task (+0xc8 handle)
if HasParentTower and owner.dead (+0x184): Terminate; return
name = name of TowerType's lowest set bit + ".tower"          // same lookup as RandomFire 0x57c544
t = TowerFactory 0x3e2730(name, owner +0x2f4 player)          // level 0
t.tint = TowerColour; t.SetPos(x + dx, y + dy) (vf 0x58)
if HasParentTower: 0x4b7798(t, owner): t+0x2d8 = owner, subscribe CTowerRemovedEvent
if UseParentTowerUpgradeLevel and owner:
    repeat owner.upgrades[0] (+0x190) times: CTowerManager::UpgradeTower(t, path 0, unpaid) // 0x441010
    repeat owner.upgrades[1] (+0x194) times: UpgradeTower(t, path 1, unpaid)
t+0x137 = 0 (not upgradable / sellable in the UI), t+0x1f8 = 1, t+0x1c8 = 1 (buffs dirty)
if game +0x6e4 (co-op): t+0x135 = 0
if lifetime: t+0x2e0 = 1, t+0x2e4 = TowerLifetime
task+0x1b8 = t; subscribe CTowerRemovedEvent
towerManager.vf9(t) (0x43f6a4: push to pending +0x40); towerManager+0xc8 = 1 (flush)
fire the subtasks (0x3eebdc) at (x + dx, y + dy)            // Effect only in shipped data
if no lifetime: Terminate
```

The pending list is flushed at the end of `CTowerManager::Update` (0x4403dc, game-loop.md §5):
`Add` (push_back, placement fire, `CTowerSpawnedEvent`), `ApplyTowerBuffs` when dirty, then
`SortTowers`. So the new tower is not updated in the frame it is built.

## Lifetime

- Task update (vf3 0x56d6d4): if +0x1c0 and round +0x34 (round in progress):
  `life = life − dt`; at `<= 0`: tower +0x184 = 1, fire the subtasks at the tower position
  (0x56d750), Terminate.
- Tower update (`CBaseTower::Update` 0x4b7da0), after the modifier stack and before the weapons
  (and after an early return when game +0x188 → +0xf0 is set): if +0x2e0 and round +0x34:
  `+0x2e4 −= dt`; at `<= 0`: +0x184 = 1.

Both start together and the weapon-task manager updates before the tower manager, so the task
kills the tower and the tower manager removes it in that same frame (a dead tower is removed at
its turn without updating).

`CTowerRemovedEvent` of the built tower ends the task (`OnTowerRemoved` 0x56d6b0, vf58 0x56d690).
A tower with a parent dies when the parent is removed (`CBaseTower::vf53` 0x4b77f8: +0x2d8 = 0,
+0x184 = 1), and its pops are credited to the parent too (`CBaseTower::vf51` 0x4b718c forwards
to the parent's vf 0x198).

### `UseParentTowerUpgradeLevel` (0x56d42c)

`owner` here is the firing tower (task +0xd0), whether or not `HasParentTower` is set. Each
`UpgradeTower(t, path, pay 0)` (0x441010) looks up **the new tower's own** upgrade file (by its
type, 0x390d24) and applies the next level with 0x3de144. Only if that succeeds does it raise the
level (`IncrementPathLevel` 0x4b9418). Then it runs the sprite refresh (0x3db2d8), the upgrade
event and the placement-fire refresh (0x4b7320). There is no price, and the path lock is not
checked (the upgrade screen checks it before calling).

Shipped users: only the Engineer's `SpawnTurret` / `SpawnTurretTier4` (Shadow Double sets it
false). `MonkeyEngineerSentry.upgrades` (and `…Tier4`) mirrors the Engineer's eight upgrade
names, but every block is empty except **Sprockets** (path 1, tier 3: `WeaponUpgrade` slot 0
`CooldownTime` −0.27). So an Engineer at x/3 or x/4 builds sentries whose gun fires every
0.66 − 0.27 = 0.39 s. The other tiers only raise the sentry's levels. Neither sentry has a
`PlacementFiringSequence`, so the refresh fires nothing.

BTD5-bot: `Sim::create_tower` with `Sim::template_upgrades` (the env loads
`UpgradeDefinitions/<template>.upgrades`). Assumed there: no such upgrade rebuilds a weapon slot
(none shipped), so no weapon files are loaded.

## Port

BTD5-bot #104: `create_tower.rs`, `Sim::create_tower`, `Sim::pending_towers`, `Tower::life`,
`random_fire.rs` placement spots. Not ported: tint, subtasks,
+0x135/+0x137/+0x1f8, the +0x188→+0xf0 early return, pop forwarding. The sentries need the
`Effect` task, which fires its subtasks when its sprite timeline or `Duration` ends (vf3 0x571408,
vf53 0x5712dc); not ported.
