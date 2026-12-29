# Battles (Monkey City Android 1.13)

Monkey City runs the BTD5 battle engine: the same classes (`CBloon`, `CBloonWave`, `CBaseTower`,
`CGameScreen`, `CGameSystemPointers` …), the same JSON formats and the same fixed 60 Hz tick. This page
lists where the Monkey City build differs from BTD5 Android 4.8 (`btd5/docs/mechanics/`), function by
function. Addresses are image offsets in `libnative.so` (Ghidra address − 0x100000).

Rust: `monkey-city/sim/src/battle/` in the bot repo. It depends on `btd5-sim` for the parts that are the
same and ports only the parts that differ.

## Same as BTD5 (checked)

| What | BTD5 | Monkey City | Notes |
|---|---|---|---|
| Fixed tick | `CGameScreen::vf17` 0x5ce0a8 | 0xae1b80 | Same accumulator: `acc = min(acc + speed·frame_dt, 6·step)`, then `ProcessGame` (0xadd3bc) while `acc ≥ step`, and `acc < 0.001 → 0`. Step at +0x610 = 0x3c888889 (1/60 s), set in the constructor (0xad3a34). The stop flag is a global (0x176f528) rather than a field. |
| Bloon JSON | 20 `.bloon` files | 20 | Byte-identical after DGDATA, except Monkey City has **DDT** and no **Golden**. DDT: 300 HP, speed ×3.5, RBE 16656, 6 Ceramic children, `ApplyStatus: Camo`, `ApplyChildStatus: Regen`. |
| `BaseSpeed` read | ×9/14 (0x3f249249) | same | The bloon factory (0x6c0704) sets the JSON reader's scale (+0x28) to 0x3f249249 before reading `BaseSpeed`; the reader (0x6b60d4) computes `value × (double)scale` and rounds to float. |
| `Default.rounds` | | | Byte-identical. |
| Wave spawner | `CBloonWave` 0x52caac, tick 0x52cb1c | ctor 0x8e64d4, tick 0x8e655c | Same: `interval = duration / count`, `timer = −start`; each tick `timer += dt`, spawn and `timer −= interval` when `timer ≥ interval`. `SWaveInfo` is 0x18 bytes (BTD5 0x14); the extra word at +0x14 is not used by the tick. The wave keeps `count` at +0x20 (remaining), interval +0x24, timer +0x28. |
| `TakeDamage` core | 0x449754 | 0x77a6d0 | Immune (`immunity & type`) and not forced → only a `CBloonDamagedEvent`. Else `health −= mult(+0x2a0) · amount`, popped (+0x298) at `health ≤ 0`. +0x2a0 is 1.0 from the constructor. |
| `WasHitBy` | 0x449af4 | 0x77ab10 | Same ring check (+0x214, count +0x264); the projectile ID is at +0x1b0 (BTD5 +0x1c0). |
| Damage types | weapon factory cat. 1 | 0x68a330 cat. 1 | Same 8 names in the same order (`flag-tables.md`). |
| Weapon task types | cat. 2 | cat. 2 | Same 35 names in the same order. |
| Tower RNG | `CBaseTower::NextRandom` 0x4b98c4, +0x2e8 | 0x87c06c, +0x2ec | `minstd_rand` (×48271 mod 2^31−1); Monkey City also returns the new state. |

## Different

### Bloon type flags

`CBaseFactory<SBloonInfo, CBloon>` (0x68e700), category 0 (`flag-tables.md`):

| Bit | BTD5 | Monkey City |
|---|---|---|
| 0x100 | Lead | **Zebra** |
| 0x200 | Zebra | **Lead** |
| 0x1000 | Golden | **MOAB** |
| 0x2000 | MOAB | BFB |
| 0x4000 | BFB | ZOMG |
| 0x8000 | ZOMG | **DDT** |
| 0x10000–0x80000 | Bloonarius, Blastapopoulos, Vortex, Dreadbloon | same |

So "MOAB-class" is `type ≥ 0x1000` here (the code tests `> 0xfff`), and any port of a BTD5 type check
has to use the Monkey City values. The status table (category 1) adds **ContestedTerritory** at 0x10000000, which moves
`DamageMultiplier` to 0x20000000.

### Game rules (`CGameRules`, constructor 0x8589e4)

`CGameRuleFactory::Create` (0x6cac98) reads these `Rules` keys into `SGameRulesInfo` (offset in the info):
`CanEarnMoney` +0, `CanSave` +1, `PauseBetweenRounds` +2, `TargetRound` +4, `PriceModifier` +8,
`SellPriceModifier` +0xc, `SpeedModifier` +0x10, `SpeedMultiplier` +0x14, `TowerLifespan` +0x18,
`MoneyPerRound` +0x20, `PopRewardMultiplier` +0x24, `TowersAutoUpgrade` +0x28, `LoseLivesGracePeriod`
+0x2c, `LoseLivesTimer` +0x30, `LoseLivesAmount` +0x34, `MaxNumberOfEachTower` +0x38,
`MaxNumberOfTotalTowers` +0x3c, `DisableRegenBloons` +0x4c, `MOABHealthModifier` +0x50,
`BlockedPremiumUpgrades`, `BlockedSpecialties`, `BlockedLabUpgrades`, `BloonsForcedCamo`,
`BloonLevelOffsets`, `LockedUpgrades`, `UnlockedUpgradeTowers`, `LockedTowers`, `TowerCostModifier`,
`ItemTowerCostModifier`, `InventoryBonuses`, `BloonInitialHealthModifier`. `SpeedMultiplier`,
`MOABHealthModifier` and `PopRewardMultiplier` are not in BTD5's rules factory.

The rules object sits at `CGameSystemPointers` +0x1b8. Battle fields:

| Rules | From | Used by |
|---|---|---|
| +0x14 | `SpeedModifier` | `RoundSpeedBonus` (0x859644) |
| +0x18 | `SpeedMultiplier` | bloon speed (0x859680 returns it) |
| +0x58 | `MOABHealthModifier` | bloon spawn (0x6c1a48), MOAB-class |
| +0x5c, +0x60 | 1.0, 1.0 (constructor), minus Big Bloon Sabotage knowledge ([knowledge.md](knowledge.md)) | +0x5c: MOAB spawn health; +0x60: MOAB-class speed |
| +0xd0 | a map from type flag to float | health multiplier (0x8594e8); assumed `BloonInitialHealthModifier` |

### Bloon speed (`CBloon::Update`, vtable slot 3, 0x77a148; same formula in 0x779c90)

```
bonus = max(((round − 85) / 115) · 6.6, 1) · rules.SpeedModifier        # 0x859644, fmax
speed = rules.SpeedMultiplier · (BaseSpeed · (def.SpeedMultiplier + bonus))
if type ≥ 0x1000: speed ·= rules[+0x60]
```

BTD5: `BaseSpeed · (SpeedMultiplier + bonus)` with no rules factor and no MOAB factor. The disassembly
(0x77a1c8–0x77a228) is plain `fadd`/`fmul` in this order. Status effects then modify the speed through
their vtable +0x40, as in BTD5.

**The round number is obfuscated.** Update reads it through 0x676464 (our name `ObfuscatedInt::Get`) from
`*(systems + 0xf8) + 0x50`: a 16-byte value holding two copies of the int, each XORed with a 4-byte key
picked by a byte index (table at 0x1572d93). If the copies disagree it raises an `"unknown"` error. BTD5
reads a plain int at +0x28.

### Bloon movement (`CBloon::MoveAlongPath` 0x77a3e8)

```
ramp     = max(1, ((round − 85) / 115) · 6.6)          # std::max (0xc4c3d8): b if a < b else a
distance = max(0, distance + (ramp · speed) · dt)
```

Disassembly 0x77a43c–0x77a478: `fmul s0, ramp, speed; fmul s0, s0, dt; fadd s0, distance, s0`. **No
`fmadd`**, and **no per-segment `SpeedMult`**: BTD5 computes `fma(ramp · speed · segMul, dt, distance)`
with `segMul` from the path state when its bit 0x20 is set. Monkey City's path-state flag bits are also
different (Advance at 0x90b240; the flag tests after the move use bits 9 and 10 of +0x324, BTD5 bits 2
and 3 of +0x334). Field offsets: path +0x308, distance +0x310, path state +0x314 (BTD5 +0x318, +0x320, +0x324).

### Bloon health at spawn (0x6c1a48, after the bloon is built)

```
f = rules.HealthMultiplier(type, round)                 # 0x8594e8
TakeDamage(health − f · health, type 0, forced)         # health = h − 1.0 · (h − f · h)
if type ≥ 0x1000 and bloon[+0x2a8] == 0:
    health ·= rules[+0x58] · rules[+0x5c]              # damage-level thresholds scaled the same way
```

`HealthMultiplier`: for `type ≥ 0x1000` and `round > 85`, `0.02 · (round − 85) + 1.5` up to round 115,
then `0.05 · (round − 115) + 1.5 + 0.59999996`; then × the type's entry in the +0xd0 map. BTD5's
function (0x4b1894) is the same with its own MOAB threshold (0x2000), which is the same set of bloons.
Checked in the disassembly (0x6c1cc8..0x6c1d24): `f·h` then `h − f·h` (plain `fmul`, `fsub`); then
`m = rules[+0x58] · rules[+0x5c]` (`ldp s0, s1, [rules, #0x58]; fmul s8, s0, s1`), `health = health · m`,
and each key of the type's damage-state map (`SBloonInfo` +0x70) becomes `(int)(m · (float)key)`.
The test is unsigned (`b.lo` 0x1000), so DDT (0x8000) is included.

**Bloon +0x2a8 is the boss flag.** `CBloonFactory::vf5` (0x6c0704) sets it for type flags 0x10000,
0x20000, 0x40000, 0x80000 (Bloonarius, Blastapopoulos, Vortex, Dreadbloon; 0x6c0c6c..0x6c0c9c) and the
spawn copy carries it over (0x6c1b28). For a boss the spawn copy sets health from the profile instead:
the float at profile +0xbd8 (0x69db80) if non-zero, else 0x70f23c(level from profile +0xbe8, type); not
ported. So bosses skip the MOAB step. Ported: BTD5-bot `monkey-city/sim/src/battle/bloon.rs`
(`spawn_health`, `moab_scale`, `scale_threshold`, `is_boss`).

### Spawning extras (`CBloonWave` spawn, 0x8e65a4)

Camo and regen come from the wave's flag bytes (+0xc, +0xd). New: when `*(systems + 0x1d0) + 0x53c` is
set (a contested-territory battle) and the round has reached a start round (`*(systems + 0x1a0) + 0x298`),
each bloon gets a `CContestedTerritoryStatusEffect` (built as a `CModifySpeedStatusEffect` with flag
0x10000000, then its vtable replaced). It carries a health factor (effect +0x40) and a speed factor
(effect +0x44, also the first argument of the speed effect it is built on). What applies the
health factor is not traced; its meaning comes from how it is computed:

* Ceramic (0x800): health `obj[+0x2a4] / bloon health` (so the health becomes `obj[+0x2a4]`), speed 1;
* MOAB-class: `k = round + 1 − obj[+0x298]`, health `k · obj[+0x29c] + 1`, speed `k · obj[+0x2a0] + 1`;
* others: both 1.

(`obj` = `*(systems + 0x1a0)`.)

### Rounds

Tile battles do not use `Default.rounds`. `CRoundGeneratorV2` builds them from `RoundGenerator.xml`
(`LoadLocalGeneratorXML` 0x8441d8, `ParseGeneratorXML` 0x8443fc) in
`GenerateRounds(SMonkeyCityRoundsData, SRoundMods)` (0x848fc0), which returns the rounds as JSON. The
XML has a rounds calculator (`RoundsBaseValue` 2, `RoundsIncrease` 1, `RoundsCap` 25, budget values …)
and weighted themes of bloon chances. Its random draws come from a `CRndm` (Park–Miller ×16807, as the
terrain generator), in 0x84b2f8, which GenerateRounds calls. Seed and algorithm: see
[rounds.md](rounds.md) (the seed is the tile's word 1).

The round manager's `StartRound` 0x7681e8 first applies every round bonus whose period divides the round number
(`round % period == 0`, so also round 0; periods come from inventory towers), then builds the round's spawner,
then posts `CRoundStartedEvent`. If no spawner can be built it stays on the current round.

### Buying upgrades

`CTowerUpgradeScreen_Tablet::GetStatus` 0xb57e28 tests in this order, first hit wins:

| Test | Status |
|---|---|
| no tower, no definition or path > 1 | 4 invalid |
| tower type blocked in this battle | 7 |
| tower takes no upgrades (+0xe9), or the path is complete | 8 maxed |
| level is 2 and the other path is above 2, or the rules cap the path here | 3 locked |
| next level not researched in the city, and not unlocked by the rules | 6 |
| costs more than the cash (skipped in mode 3 and with the debug switch) | 1 |
| otherwise | 0 available |

### City-only systems that change battles (not traced)

* **Bloon research** (`City/BloonResearch.json`: FastBloons, ThermalBloons, HeavyBloonArmour,
  RubberRepair, CamoModTech, MultilayerTech …): unlocked by the player's MTL and buildings; how it modifies
  battle bloons is not traced. (Rules +0x5c/+0x60 are written by Monkey Knowledge, see knowledge.md.)
* Terrain: `TerrainTowers.json` bans and favours towers per tile terrain (see city-generation.md).

## Assumed or open

* +0xd0 map = `BloonInitialHealthModifier`: from the key order only.
* `ProcessGame` (0xadd3bc) tick order compared with BTD5's (0x5c54cc): see [tick-order.md](tick-order.md). Same order; no `ClearDeadTargets`; ability list at +0x218; towers have an extra bloon-proximity removal check.
