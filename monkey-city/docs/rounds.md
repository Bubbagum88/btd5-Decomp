# Tile battle rounds (`CRoundGeneratorV2`)

Monkey City tile battles do not use `Default.rounds`. Each battle's rounds are generated from
`Assets/JSON/RoundGenerator.xml` and a seed stored in the tile. Android 1.13 image offsets; float
details are from the disassembly, which differs from Ghidra's C in several places (noted below).
Port: BTD5-bot `monkey-city/sim/src/rounds/`.

## Inputs for a plain tile (battle setup 0xa67370)

The rest of the setup (track, lives, cash): [battle-setup.md](battle-setup.md).

For a tile without a special (a special uses its mission's settings: difficulty +4, bloon flag +8,
theme +0xc, round mods +0x48; not ported):

| `SMonkeyCityRoundsData` | Value |
|---|---|
| [0] difficulty | `(int)(((float)tile.bits17_23 + word2) + (float)terrain.levelModifier)` (0x86d540, sum 0x681854 `ucvtf, fadd, fadd`; `fcvtzs` at 0xa67e08). With a special, its level is added to the terrain's first. |
| [1] max bloon flag | ladder below; 0x8000 (DDT) when the theme is 12 (DDT) and the ladder gave 0x4000 |
| [2] seed | `CTile`+0x164 = tile **word 1**, the low byte the VariantHints step (sub-seed 16) drew, so 0..255. Seed 0 makes Park–Miller return 0 forever. |
| [3] | battle-setup +0x108, not read by the generator |
| [4] theme | `PickTheme(difficulty, seed)` (0x843e4c) |
| [5] bytes | 0: contested; 1, 2: battle-setup +0x154/+0x155 (only used to drop even rounds, meaning not traced); 3: forces +200 rounds |

`CTile` (0x86d34c) copies the generator's 16-byte tile to +0x160..+0x16f, so +0x160 = word 0,
+0x164 = word 1, +0x168 = word 2 (float difficulty jitter), +0x16c = word 3. Tile pointers: grid
+0x70, width/height packed at +0x88 (0x8f324c).

Max bloon flag by difficulty d (each line overrides the previous): 2 (Red); d>1 4; >2 8; >3 0x10;
>4 0x20; >8 0x40 (Black); >9 0x80 (White); >10 **0x200 (Lead)**; >11 **0x100 (Zebra)**; >12 0x400; >14
0x800 (Ceramic); >19 0x1000 (MOAB); >24 0x2000 (BFB); >29 0x4000 (ZOMG). The generator maps the flag
to a bloon index (2→0 … 0x8000→14; Lead is index 8, Zebra 7), so difficulty 11 allows Lead but 12
only Zebra.

`SRoundMods` default: start round 0, rounds 0 (= from the calculator), budget multiplier 1.0, custom
rounds JSON `"[]"` (none), camo mode +0x58 = 1 and regen mode +0x5c = 1 (use each group's flag; 0 never,
2 always).

## XML loading (`ParseGeneratorXML` 0x8443fc)

Fills 15 theme slots of 0x228 bytes (vector at generator +0x28). Theme names → ids from the table at
0x14fa898: 0 Standard, 1 CamoCraziness, 2 RegrowRushOfDeath, 3 FastAndFurious, 4 HardAndHeavy,
5 CashStarve, 6 SneakyCamo, 7 MOABPush, 8 CamoRegrowPain, 9 ClusterChaos, 10 RoundRamp,
11 ZOMGZurprise, 12 DDT, 13 PackedMOAB, 14 PackedBFB. **`Standard` is applied to all 15 slots**, then
every other theme overwrites only the elements it has. List elements are matched by their `type`.

Theme layout (generator copies theme +0x20..+0x224 to its own +0x60, so generator offset = theme
offset + 0x40; generator +0x40 = theme id): +0 id, +0x20 weight, +0x24 MinimumTileDifficulty,
+0x28 BloonChances[17], +0x6c BloonFillRBEs[17], +0xb0 BloonRBEs[17], +0xf4 GroupingProbabilities[4]
(Single, Small, Large, XLarge), +0x104..+0x118 Small/Large/XLarge GroupMin/Random, +0x11c
LowerBloonChance, +0x120 SpacingRBEFactors[5], +0x134 SpacingValues[5], +0x148
SpacingProbabilities[5] (UltraClose, SuperClose, Close, Normal, Loose), +0x15c Camo/Regen/Early/Delay
Cost, +0x16c DelayLength (unused: the generator uses a literal 1.5), +0x170 Camo/Regen/Early/Delay
Probability, +0x180 DifficultyRequiredBeforeCamo/Regen, +0x188 MinCamoRound/MinRegenRound, +0x190
JumbleChance, +0x194 OrderByRank, +0x198 EasyDifficultyThreshold, +0x19c EasyRBEMaxDifficulty,
+0x1a0 MinMOABRoundDefault, +0x1a4 IsMVM, +0x1a5 IsMVB, +0x1a8 RequiredResearchLevel, +0x1ac
CashPerPop[5][3]: `Tier1` to `Tier5`, each with `NormalMultiplier`, `HardcoreMultiplier` and
`BloonBeaconMultiplier`, a pair of `StartsAt` (int) and `Multiplier` (float).

A theme with a name that isn't in the table is skipped. After the file is read the slots are sorted by
id. A missing calculator or `ContestedTerritories` value throws, and the whole load then counts as
failed; a missing theme value keeps what `Standard` set. All of this is matched code, except for one
swapped pair of instructions ([matching.md](matching.md)).

Contested territory (`ContestedTerritories`): +0x290 ContestDifficultyCurve, +0x294
ContestDifficultySteepness, +0x298 RoundOfDifficultyIncrease, +0x29c MOABHealthIncreasePerRoundPercent,
+0x2a0 SpeedIncreasePerRoundPercent, +0x2a4 CeramicHealthAfterDifficultyIncrease, +0x2a8 list of `Tier`
(MinCityLevel, Difficulty).
Calculator: +0x268 RoundsBaseValue, +0x26c RoundsIncrease, +0x270 RoundsCap, +0x274
RoundsCapReduction, +0x278 RoundsCapModifier, +0x27c RoundBudgetBaseValue, +0x280
BaseMultiplier, +0x284 Increment, +0x288 **GrowthMultiplier**, +0x28c **BaseGrowth**.

## Theme pick (0x843e4c)

```
eligible = weight > 0 and MinimumTileDifficulty <= (float)difficulty
total    = sum of eligible weights (f32, id order)
x        = ((float)(seed % 100) / 100.0f) * total
return the first eligible theme with x < running sum; 0 if none
```

## Round count (0x843f58, also inline in GenerateRounds and the round function)

`3` at difficulty 1; else `v = base + d·increase`, and if `v > cap`, `v = cap + (d − capReduction)·capModifier`;
`floor` (`fcvtms`; Ghidra shows a truncation). GenerateRounds makes rounds `start .. start + v`
inclusive, i.e. **v + 1 rounds**.

## GenerateRounds (0x848fc0)

```
n   = mods.rounds or RoundCount(d);  if data[5] byte 0 or 3: n += 200 (contested; not ported)
rng = CRndm at generator +0x10: state = seed, draws = 0
copy theme data[4] into the generator
end = n + mods.start + 1
budgets = RoundBudgets((float)d, mods.mult, end)                         # 0x84b1a8
for r in mods.start .. end-1:
    groups = GenerateRound(budgets[r], r, data, mods, end, &firstZOMG)   # 0x84b2f8
    keep it if r == start+n or r == 0 or r odd or (data byte 1 == 0 and byte 2 == 0)
if theme == 11 (ZOMGZurprise) and firstZOMG > 0:
    append {ZOMG, count 1, start = last wave's start + duration, duration 0, no spacing}
    to kept round [firstZOMG − 1]
```

### RoundBudgets (0x84b1a8)

```
f = base + baseMult·d ; inc = increment + d ; growth = baseGrowth + growthMult·d     (f32)
for i in 0..n:
    if i == n − 200: growth *= gen[+0x290]; inc *= gen[+0x294]   # contested only
    w = (int)f ; push (int)((float)w · mult) ; f = (float)w + inc ; inc += growth
```

## GenerateRound (0x84b2f8)

All probability tests draw from the generator's CRndm and compare **in double**:
`r = (double)draw / 2147483646.0` (constant 0xf7b6f0) against `(double)threshold`. Ghidra shows a float
division by 2.1474836e9.

```
maxIdx = index of data[1]
budget = budget_r;  if theme 10: budget = (int)((double)budget · 1.05)
                    elif theme 5 and (float)round/(float)total <= 0.25: budget = (int)((float)budget · 0.5)
last   = RoundCount(d)
easy   = min(EasyRBEMaxDifficulty, d) ; sq = sqrt((double)(2·easy))
boost  = d < 20 and sq − round > 0
remaining = budget
if boost: x = max(sq − round, 0) ; y = round · (x · easy) ; remaining = (int)(budget + (y + y))   (double)
minMOAB = max(0, MinMOABRound − ceil((float)(d − MinMOABRound) / 3.0f))   (fcvtps; Ghidra shows trunc)
list[k] = FillRBE[k] if FillRBE[k] <= (int)((float)budget / 10.0f) else 0, k = 0..16   (0x84d724)
if boost: zero the top floor(sqrt(d)) entries of list
sneaky = (int)(total·0.33f) == round or (int)(total·0.66f) == round

while remaining > 0:
    gb = max(round·5 + 5, (int)((float)remaining · 0.25f))
    r = draw
    if r <= P[Single]: type 0, count 1, spacing Normal(3), factor 1.0       (no more draws here)
    else:
        type = Small if r <= P[Small], Large if <= P[Large], XLarge if <= P[XLarge], else Small
        count = (int)(draw · (double)Random) + Min
        if d > EasyDifficultyThreshold:
            s = first k with draw < SpacingProbability[k], else Normal
            spacing = Normal if s == 0 and round < 3 else s ; factor = SpacingRBEFactor[spacing]
        else: spacing = Normal, factor = 1.0
    early = draw < EarlyProbability            ; if early: factor *= EarlyCost
    delay = draw < DelayProbability            ; if delay: factor *= DelayCost
    camo  = draw < CamoProbability  and MinCamoRound <= round  and d >= DifficultyRequiredBeforeCamo ; × CamoCost
    regen = draw < RegenProbability and MinRegenRound <= round and d >= DifficultyRequiredBeforeRegen ; × RegenCost
    if minMOAB > round: list[11..] = 0
    m = (float)count · factor
    for i from 16 down to 0 with list[i] != 0:          # strongest first
        if i >= 11:                                      # MOAB class
            factor = SpacingRBEFactor[spacing]
            Small: count = 1, m = 1.0·factor ; else count = 2 (Large) / 3 (XLarge) / unchanged, m = count·factor
        cost = (int)(m · (float)RBE[i])
        if gb <= cost: continue
        if draw < BloonChance[i]: pick i ; break
    picked:
        lower = max(i − 1, 0) if draw < LowerBloonChance else i
        if cost < RBE[lower] + gb: count += (gb − cost) / RBE[lower]      (int division)
        bloon = lower + (early and lower < 10)            # early bumps the bloon one rank
        if theme 3 and bloon in {Yellow, Pink} and spacing > Close: spacing = Close
        camo &= lower < 11 ; regen &= lower < 11
    none picked: bloon = Red
    if no groups yet and theme 2: count += 2, spacing = Close, regen = true
    elif theme 4: r = draw
        if maxIdx >= 10 and r < 0.5 and bloon <= 9 and gb > RBE[10]: count = roundf(gb / (factor·RBE[10])), bloon = Ceramic
        elif maxIdx >= 8 and r < 0.5 and bloon <= 7 and gb > RBE[8]: count = roundf(gb / (factor·RBE[8])), bloon = Lead
        (fcvtas: round half away from zero; Ghidra shows a truncation)
    if theme 8: (bloon Red and camo → count /= 2, bloon Blue) ; regen = camo
    elif theme 6: camo |= sneaky
    if bloon > maxIdx and maxIdx < 13: bloon = maxIdx
    if bloon > 10 and spacing < Close: spacing = Close
    if bloon == Red and regen: count /= 2, bloon = Blue
    if bloon == Red and count > gb: count = gb
    easyDelay = bloon > 0 and d <= EasyDifficultyThreshold
    if not contested and bloon != maxIdx and round == last and no groups yet:
        count = max(1, ceil((float)(gb / RBE[maxIdx]))) ; bloon = maxIdx
    delay |= easyDelay
    MOABCluster(15): count ·= 9, spacing UltraClose, bloon MOAB ; BFBCluster(16): count ·= 3, spacing min(·, SuperClose), bloon BFB
    ZOMG(13): firstZOMG = round if still 0
    push {bloon, count, spacing, camo, regen, early, delay, gb} ; remaining −= gb

reverse the groups
if not OrderByRank and d > EasyDifficultyThreshold:
    if n >= 2: for i = 0, 2, 4 … while i < n−1: if draw < JumbleChance and i != n−2: swap(i, i+1)
    SpreadMOABs (0x84d828)
else: std::sort by bloon (libc++ __sort 0x856b28, unstable; comparator 0x84d814)
```

Profile bytes +0x620..+0x623 (first MOAB/BFB/ZOMG/DDT seen) are set as a side effect; they don't
change generation.

**SpreadMOABs** (0x84d828): for n >= 3, collect indices i in 1..n−2 with bloon >= 11 (k of them).
For j = 0..k−1: take the element at index[j] of the *current* list out and insert it at
`n·(j+1) / (k+1)` (n = original length).

**Waves** (0x84c664): `t = 0`; per group `t += delay ? 1.5 : 0; StartTime = t;
Duration = (float)count · SpacingValue[spacing]; t += Duration`. JSON keys: `Bloon`, `IsCamo`,
`IsRegen`, `Count`, `StartTime`, `Duration`, spacing name. Bloon names: Red … DDT; anything else
`INVALID`.

## Checked / assumed

* Checked: the transcribed theme table equals what the parser rules read from the real XML
  (test `table_matches_game_xml` with `MC_ROUNDGEN_XML`).
* Not yet checked against the running game. A tile's round count (`RoundCount(d) + 1`) and first
  rounds are the next thing to compare.
* Assumed: battle-setup +0x154/+0x155 are 0 for tile battles; gen +0x290/+0x294 (contested only) not
  traced.
