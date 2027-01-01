# Byte-matching Monkey City (Android 1.13 libnative.so)

A one-to-one decomp of Monkey City is possible with the exact original compiler
and headers. Status 2026-12-31: 5,968 game functions (1,517 KB) match byte for byte, and 5,671
library functions are identified. Another 3,566 functions (3.65 MB) are start-up code that also matches; it is counted
apart because it is mostly name lists ([below](#start-up-code)). Tool: `tools/match/` (shared with BTD5, see
[`btd5/docs/matching.md`](../../btd5/docs/matching.md)).

## Toolchain (verified)
- `.comment` has only `Android clang version 3.8.256229` and `GCC 4.9.x 20150123`.
  Two NDKs have both: r12b and **r13b**. The game was built with **r13b**
  (`android-ndk-r13b-linux-x86_64.zip` on `dl.google.com`); r14b already has clang
  3.8.275480. Game code is clang, OpenSSL is GCC.
- What tells r13b from r12b is libc++. Code in the game zeroes a `std::string` before
  filling it from a literal, which only r13b's headers do (`_LIBCPP_VERSION` 3900). Its
  prebuilt libc++ also explains 1,118 functions, against 904 for r12b's.
- That NDK also has the original libc++abi, libgcc and bionic headers. BTD5 needs
  NDK r25b for the same.
- Boost is 1.63 (paths in assert strings), OpenSSL 1.0.2n, libcurl 7.57.0,
  libpng 1.6.17, zlib 1.2.8, Lua 5.3.2 (version strings). JSON values are json_spirit; the
  header of version 4.06 matches. `MC_JSON_SPIRIT` points to the directory that holds it.
- XML files are read with TinyXML++ (ticpp). The 2009 version in Ubuntu's `wxformbuilder` 3.1.59 source
  package is a few lines older than the game's. `tools/match/ticpp_mc.py` makes up the difference;
  `MC_TICPP` points to the directory with its headers.
- The NDK's clang needs `libncurses.so.5`/`libtinfo.so.5`. Symlinks to version 6 on
  `LD_LIBRARY_PATH` work.

## Compiler flags (`tools/match/flags-mc.txt`)
| Flag | Evidence |
|---|---|
| `-fstack-protector` (not `-strong`) | `CaptureXP` 0x68173c passes addresses of locals and has no canary; functions with char buffers (0x681d98) have one |
| `-O3` | more template instances found at -O3 than at -O2 (123 against 108 with the r12b headers) |
| no fp contraction | `CaptureCash` 0x6817e0 keeps `fmul` + `fadd` (this clang's default) |
| `-fvisibility=hidden` | calls between game functions are direct, not through the PLT |
| `-g` | this clang counts debug notes when it decides how to schedule a short block, so code compiled without `-g` differs: the start-up functions 0x4f774c and 0x2561a0, `CMap::LoadMarkers` 0x7bae88 and others. Nothing that matched without it changed |
| `-DNDEBUG` | `boost::shared_ptr::operator->` has no null check (`OwnsTile` 0x715124) |
| `-fno-strict-aliasing` | `vector::push_back` reloads the end pointer after storing the element (`AddOwnedTile` 0x714f30) |
| frame pointer kept | prologues set `x29` (default for this target) |

## Matched units (`tools/match/mc/`)
Run `python3 tools/match/match.py --game mc`. `MC_NDK` and `MC_BOOST` point to NDK r13b
and the Boost 1.63.0 headers. The file name `BloonsMonkeyCityFixedFormulae.cpp`, the
`CITY_FORMULA` namespace and the event classes are in the binary; other names are ours.

| Unit | Covers |
|---|---|
| `BloonsMonkeyCityFixedFormulae.cpp` | capture cash, XP, Bloonstones, Bloontonium, tiers, Bloonstone prices, battle worth, prizes of events |
| `Tile.cpp`, `TileSort.cpp`, `TileDefinition.cpp`, `TileGrid.cpp`, `OwnedTiles.cpp` | all of `CTile`: difficulty, rewards, drawing; tracks, neighbours, owned tiles |
| `CityManager.cpp`, `Buildings.cpp`, `BuildingTimer.cpp`, `CollectionTimer.cpp`, `City.cpp`, `Currency.cpp`, `Research.cpp` | building counts and limits, build blockers, timers, farm and factory income, tower research, city XP and levels, cash and Bloonstone changes |
| `TerrainGenerator.cpp`, `TerrainSeeds.cpp`, `Perlin.cpp` | the whole city map generator: seeds, noise, tile grid, `Generate` (8,200 bytes) and its 16 steps |
| `CityTiles.cpp`, `TileSprites.cpp` | the generated map turned into the city's tiles, the borders between grounds, which picture a tile gets |
| `Tower.cpp`, `TowerModifiers.cpp`, `TowerPool.cpp`, `Bloon.cpp`, `BloonWave.cpp` | order in which towers act, tower random numbers, Monkey Knowledge changes, towers left for a battle, bloon speed and hit checks, all of `CBloonWave` (bloons of a wave, their camo, regen and contested territory effects) |
| `BaseTower.cpp`, `TowerManager.cpp` | what every tower does each tick, targets, upgrades, touch, buffs from other towers ([base-tower.md](base-tower.md)) |
| `Map.cpp`, `MapMask.cpp`, `MapMaskLoader.cpp` | the map, its mask, where a tower fits ([placement.md](placement.md)) |
| `Aircraft.cpp`, `PursuitInfo.cpp` | planes, helicopters, the Chinook ([aircraft.md](aircraft.md)) |
| `Shapes.cpp` | boxes, circles, lines and rays ([hit-shapes.md](hit-shapes.md)) |
| `GameRules.cpp`, `Knowledge.cpp`, `UpgradeMask.cpp` | tower and upgrade prices in a battle, bloon health and speed scaling, knowledge ranks |
| `AttackTilePanel.cpp`, `MVMTile.cpp` | difficulty and capture tier of an attack, when it can be skipped (`CAttackData` in the binary) |
| `UpgradeStatus.cpp` | whether an upgrade can be bought in a battle |
| `GeneratorXml.cpp` | the loader of `RoundGenerator.xml`, with its name lookups, the sort of the themes and the XML helpers it uses |
| `RoundGenerator.cpp`, `RoundManager.cpp`, `Round.cpp` | the round generator: theme, round count, budgets, affordable bloons, `GenerateRounds` (7,904 bytes); all of the round manager and the round spawner |
| `SetupTileBattle.cpp`, `ContestedManager.cpp`, `BattleLookup.cpp`, `RulesWriter.cpp` | everything a tile battle starts with ([special-battles.md](special-battles.md)), the JSON rules it writes |
| `BuildTowerPool.cpp`, `BuildingLookup.cpp`, `ResearchDone.cpp`, `BuildingDone.cpp` | which towers a battle offers; what happens when a building, repair, resource upgrade, bloon research or tower upgrade is finished |
| `SkipBattle.cpp`, `TileReward.cpp`, `SpecialItems.cpp` | skipping a battle, paying the reward, the items of chests and their bonuses |
| `TowerFactory.cpp`, `Factories.cpp`, `BaseFactory.cpp`, `BloonAbilityFactory.cpp` | towers, bloons and abilities from their files ([loaders.md](loaders.md)), making and upgrading towers ([upgrades.md](upgrades.md)) |
| `WeaponFactory.cpp`, `WeaponTaskNode.cpp`, `UpgradeFactory.cpp` | weapons, their tasks and movements, and upgrades from their files ([weapon-files.md](weapon-files.md)); `ReadTask` 0x6f8854 (30.5 KB) is the largest match so far |
| `BuildingDefinitionFactory.cpp`, `BuildingDefinition.cpp`, `ResourceBuildingUpgradeFactory.cpp`, `TowerBuildingUpgradeFactory.cpp`, `BloonResearch.cpp`, `BloonResearchFactory.cpp`, `SpecialMissionFactory.cpp`, `KnowledgeBountyFactory.cpp` | files of the city: buildings and where they stand, upgrades, research, special missions, Knowledge bounties. `CBuildingDefinitionFactory::Load` 0x6c4ebc is 16.3 KB |
| `SpecialItemLoader.cpp`, `TerrainDefinitions.cpp`, `TerrainDefinitionManager.cpp`, `TerrainNames.cpp` | special items, terrains, special terrains and the difficulty of the tracks from their files, and the name lookups |
| `PlayerProfile.cpp`, `SavedProfile.cpp`, `SavedCity.cpp`, `SavedParts.cpp`, `JSONArchive*.cpp` | the player's profile, reading it and its cities from JSON |
| `SavedProfileWriter.cpp`, `SavedPartsWriter.cpp`, `SavedProfileFile.cpp`, `CityStateFile.cpp`, `ProfileCopy.cpp` | writing the profile, its encrypted text, the city's binary file |
| `ProfileControl.cpp`, `ProfileLoad.cpp`, `ProfileUpload.cpp`, `CloudCallbacks.cpp`, `SettingsFiles.cpp` | the thread that saves the profile, loading it, its upload, the settings files |
| `GameScreenStart.cpp`, `GameScreenEvents.cpp`, `GameScreenUpdate.cpp` | the game screen: setup of a tile battle, every event, the step of 1/60 s, drawing ([battle-screen.md](battle-screen.md)) |
| `GameProfileLoad.cpp`, `BinaryHeap.cpp` | reading `Game.save`; the queue of popups |
| `Observers.cpp`, `SharedData.cpp` | templates only: the listener of each event type, `boost::make_shared` for each kind of data |
| `GameProfile.cpp`, `TowerPlacementScreen.cpp` | a battle's state, placing towers |
| `MonkeyCityWorld.cpp`, `ObjectCells.cpp`, `CityCamera.cpp`, `CityView.cpp`, `PlaceOnMap.cpp`, `BuildingTimers.cpp`, `BuildingGraphicStore.cpp`, `TileBuildingOverlay.cpp` | a city's state and cells, path pictures, tiles in view, fog, taking a building off the map |
| `CityManagerMain.cpp`, `CityManagerTiles.cpp`, `CityManagerBuildings.cpp`, `CityManagerLoad.cpp`, `CityManagerPlace.cpp`, `CityManagerCounts.cpp`, `CityManagerTileCounts.cpp`, `CityManagerItems.cpp` | `CCityManager`: loading of a city, attacks on it, placing, removing and upgrading of buildings, the counts behind quests, limits and research |
| `BattleRewards.cpp`, `CityBuilder.cpp` | what a battle pays ([rewards.md](rewards.md)); the buildings of a new city and of a saved one ([city-economy.md](city-economy.md)) |
| `GameRuleFactory.cpp`, `GameSetupFactory.cpp`, `RoundFactory.cpp`, `KnowledgeFactory.cpp`, `TowerModifierReader.cpp` | rules, setup and rounds of a game mode ([battle-files.md](battle-files.md)); Monkey Knowledge and tower modifiers ([knowledge.md](knowledge.md)) |
| `JsonReader.cpp`, `JsonPropertyReader.cpp`, `FlagStringConvertor.cpp` | `JSON_PropertyReader`: values by name or index, with adjustments put on top |
| `StatusEffect.cpp`, `StatusEffects.cpp`, `BeeSting.cpp`, `NapalmStatusEffect.cpp`, `StunStatusEffect.cpp`, `DazeStatusEffect.cpp`, `ContestedTerritoryStatusEffect.cpp`, `CrippleMOABEffect.cpp`, `DamageMultiplierStatusEffect.cpp`, `GlueStatusEffect.cpp`, `IceStatusEffect.cpp`, `ModifySpeedStatusEffect.cpp`, `MoveOnCurveStatusEffect.cpp`, `MoveToPathStatusEffect.cpp` | what a shot leaves on a bloon ([status-effects.md](status-effects.md)) |
| `RegenStatusEffect.cpp`, `ShredBloon.cpp`, `VacStatusEffect.cpp`, `WeaponStatusEffect.cpp`, `ViralFrostStatusEffect.cpp` | regrow, Bloonchipper, vacuum, effects that fire weapons, viral frost |
| `Path.cpp`, `SparseGraph.cpp`, `SparseGraphHelper.cpp`, `DepthFirstPathFinder.cpp`, `PathManager.cpp`, `PathModifierFactory.cpp` | the track as a graph, its loader, positions on it, entrances and how they change ([tracks.md](tracks.md)) |
| `Weapon.cpp`, `WeaponSlot.cpp`, `WeaponTaskManager.cpp`, `EventManager.cpp`, `BloonEffects.cpp` | when a tower's weapons fire, ammunition, banks; events ([weapons.md](weapons.md)) |
| `WeaponTask.cpp`, `ApplyDamageTask.cpp`, `MultiFireTask.cpp`, `AreaOfEffectTask.cpp`, `DamageSpreadTask.cpp`, `RayIntersectionTask.cpp`, `ApplyStatusEffectTask.cpp`, `TimerFireTask.cpp`, `RandomFireTask.cpp`, `TargetingFilter.cpp`, `Line.cpp` and the other `*Task.cpp` | what a shot does ([weapon-tasks.md](weapon-tasks.md)) |
| `BloonAbility.cpp`, `SpawnBloonAbility.cpp`, `StunTowersAbility.cpp`, `SlowTowersAbility.cpp`, `ShieldAbility.cpp`, `BossHealth.cpp` | boss abilities ([bosses.md](bosses.md)) |
| `Projectile.cpp`, `ForwardMovement.cpp`, `GoToTargetMovement.cpp`, `MotionCurveMovement.cpp`, `MoveToTouchMovement.cpp`, `RotateAroundTowerMovement.cpp`, `TargetMovement.cpp`, `ReturnToSenderMovement.cpp`, `BeeMovement.cpp`, `BeeSwarmMovement.cpp`, `WeaponTaskMovement.cpp` | projectiles: pierce, hits, how they end; every way they move ([projectiles.md](projectiles.md)) |
| `BloonManager.cpp`, `BloonFactory.cpp` | the grid of bloons, target searches, collisions, popping, regrowing, making bloons |
| `Geometry.cpp`, `Angles.cpp`, `MathHelper.cpp`, `BezierCurve.cpp`, `WorldPosition.cpp` | the game's math functions, curves, positions of nested objects |
| `Obfuscated.cpp`, `Fnv.cpp` | the anti-tamper values, the name hash |

Same logic, not the same bytes yet (`NEAR`):

| Function | Words that differ |
|---|---|
| `CPlayerTaskManager::StartQuests` 0x757fd8 | 429 of 587, registers and when temporary strings are freed |
| `CPlayerTaskManager::IsPossible` 0x758e18 | 22 words, two stack slots are swapped |
| `CPremiumItemsManager::Load` 0x75c7a0 | 7068 of 7216 bytes; every key and step is there |
| `CPremiumItemsManager::GetItem` 0x75e658 | one address: the empty item it returns sits elsewhere |
| `CAircraftManager::Steer` 0x7042f4 | 52 of 88, the loop and the rectangle test are laid out differently |
| `CBasePositionableObject::Draw` 0xb7000c | 9 of 22, the compiler puts the tail call after the return |
| `CBasePositionableObject::SetParent` 0xb70340 | the original tests the bool with a separate `and` |
| `CRoundGeneratorV2::GenerateRound` 0x84b2f8 | 51 of 2,257, order of instructions and choice of registers in 4 places |
| `CRoundGeneratorV2::ParseGeneratorXML` 0x8443fc | 2 of 2,710, one swapped pair before the call of `std::sort` |
| `SetupTileBattle` 0xa67370 | same steps and frame; in the first half some values are in other registers or on the stack, the second half is identical |
| `CContestedTerritoriesManager::GetRoundsToBeat` 0x732bc0 | the original loads one pointer again |
| `Perlin::Perlin` 0x85ad30 | 11 of 159, when the generator's log flag is loaded |
| `CTerrainGenStep_Specials::Place` 0x868d34 | 178 of 325, shape of the loop that tests for free tiles of a large special |
| `CContestedTerritoryStatusEffect::OnApply` 0x901264 | 7, two stack slots are swapped |
| `CBezierCurve::GetPoint` 0xb1c664, `Build` 0xb1c6f4 | 2 and 8, order of instructions |
| `ReportEvent::Add` 0x8a8b30, 0x8a8d7c | about 40, order in which temporary strings are destroyed |
| `CRegenStatusEffect::Update` 0x905c18 | 1 |
| `CViralFrostStatusEffect::Fire` 0x908764, `CAreaOfEffectTask::Fire` 0xa303f8 | 3 and 4 |
| `CBloon::Update` 0x77a148, `ApplyStatus` 0x779d08, `MoveAlongPath` 0x77a3e8, `TakeDamage` 0x77a6d0 | 5, 27, 73 and 254 |
| `CBloonTargetingFilter::Get` 0x76cac8 | 23 |
| `CReturnToSenderMovement::Update` 0xa49618 | order of blocks, one pointer kept in a register |
| `CBloonManager::GetBloonsInRange` 0x708278 | 11, choice of registers in the counting loop |
| `CBloonFactory::SpawnCopy` 0x6c1a48, `AddAbilities` 0x6c20ac | 17 and 8, two swapped registers; when the boss level is widened |
| `BossHealth` 0x70f23c, `CShieldAbility::Update` 0x8fcdd0 | order of instructions |
| `CCollectableTask` 0xa3375c, 0xa33a20, `CTextEffectTask` 0xa413b4, `CChangeTerrainTask` 0xa32d38 | order of loads, registers |
| `CHarpoon::Fire` 0xa38af8, `CChainWeaponTask::Update` 0xa31e54, `CRBELimitedProjectile::Clone` 0xa3e158 | order of loads or blocks |
| `CSacrificeTask::EnableWeapons` 0xa40a04, `CApplyTowerModifierTask::Fire` 0xa2f2ac | 2 and 1 |
| `CRandomFireTask::Shoot` 0xa3eb80 | 14, two registers swapped, direction of one counter |
| `CWeapon::GetMuzzle` 0x8ead78, `Fire` 0x8eae8c, `CEventManager::Send` 0xbaf478 | 6 and 4; order of instructions |
| `CBloonSpawnedEventWeaponTask::On` 0xa30f14 (thunk) | 52, how `this` is adjusted |
| `CBaseTower::~CBaseTower` 0x878c10, `TowerModifiers::SkipsFirstFrame` 0x8801e8 | 29, one extra test before a loop; 17, order of blocks |
| `CTowerManager::IsAt` 0x76d65c, `DeleteRemoved` 0x76dfd4, `OnTouch` 0x76ef84 | 2, 1 and 9 |
| `CMapMask::IsAll` 0x908fd4, 0x9091e8, `IsAny` 0x90942c, 0x90963c, `CAreaMapMaskModifier::Touches` 0x909e90 | 59, 66, 43, 33 and 5 |
| `CWeaponFactory` constructor 0x68a330 | 912, 8 bytes longer |
| `CBloonAbilityFactory::Create` 0x6bf674 | 27, when a list is cleared |
| `CMap::GetBounds` 0x7ba6a4, `LoadDefinition` 0x7ba8a0 | 1 and 14 |
| `CWeaponFactory::ApplyUpgrade` 0x7018a4 | 1 of 756 |
| `CRoundFactory::Create` 0x6db16c | 8 of 660, two registers swapped |
| `CTowerFactory::ReadTowerTargetingFilter` 0x6e9144 | 2 of 193, which register holds the 0 |
| `CMonkeyKnowledgeFactory::Load` 0x6d57b4, its map node 0x6d7c70 | 247 of 1,687, same instructions with other registers; 32 of 86, order |
| `CGameScreen::HandleEvent(CRoundEndedEvent)` 0xae1c4c | about 60 of 1,433, other registers and block order |
| `CGameScreen::IsLoaded` 0xae55dc | 4, `ccmp` instead of two branches |
| `CGameProfile::Load` 0x7efdd4, `SetupGameRules` 0xad8f08, `MakeProfile` 0xad93cc | order of blocks and stack slots |
| `CTowerFactory::Instantiate` 0x6e7d80 | same instructions, 24 bytes longer: copies between registers and the order of blocks |
| `create_building` 0x8ec278 | same blocks and calls, 36 bytes shorter of 4,836: the registers of the manager and the picture store, and where the clean-up code sits |
| `SetUpObject` 0x8ed8f8 | 17 instructions shorter of 297: how the four lake sides of a Port are tested |
| `CBuildingGraphicStore::Get` 0x78de4c | 1: the empty result is stored with one `stp` instead of two `str` |
| `ClosestSide` 0xac83c0 | 86 words; the original masks half the cell size to 16 bits before it makes it a float |
| `CTileBuildingOverlay::IsBlocked` 0xacad58 | 8 words: the flag of `moving` is made two instructions earlier |

Seen on the way:
- `CountBuiltBuildings` 0x715648 has a bug. In its second list (city state +0x128) it compares
  the id there, but adds the "built" flag of the building at the same index in the
  first list (+0x110). The simulator does not model this.
- `CaptureXP` calls `Clamp(0, 5, tier)`, with the arguments in the wrong order. It
  returns `min(5, tier)`, which is the same for the tiers that exist (0 to 5).
- `CaptureBloontonium` 0x68184c returns 0 whatever it is given.
- `DifficultyForTier` 0x681b14 is the reverse of the capture tier: tier (at least 1; 3 at
  most if `d < 6`, 4 at most if `d < 10`) to difficulty, with `d = cityLevel * scale`. Tier 5
  gives `d * 1.8`, the others `d * (high + low) * 0.5` of the tier's band. Its callers
  are not traced.
- `Perlin::Perlin` with seed 0 copies the built-in permutation from index 1 on and leaves
  entry 0 unset, whatever the allocator returned. Other seeds set it.
- `CollectionTimer::GetIncome` 0x8a808c gives no income if the clock went back. The tamper
  report it then sends has the current time as both `now` and `last_collected`, so the
  report cannot show the jump.
- `CTowerManager::SortTowers` is plain `std::sort`, which does not keep the order of equal
  towers. Ties depend on the exact algorithm, now matched down to the helpers.

## How to get a match
What usually decided the last differing words:
- **Getters.** Fields read through a by-value getter get their own copy on the stack.
- **Small helpers.** Code that was in an inlined member function branches differently from
  the same code written out in place.
- **What the unit can see.** Bodies that were in another file must stay there, or this clang
  inlines them. `Obfuscated` has to be visible, or callers of `Set` do not tail-call.
- **Declaration order** of locals sets stack slots. A named `std::string` and a temporary
  are destroyed at different points.
- **Ternary or `if`.** `it == end ? 0 : x` and `it != end ? x : 0` pick opposite `csel`s.
- **Types.** Pointers to a derived class differ from pointers to the base (`GetCaptureXP`).
- Virtual destructors are inline, so that the unit emits the vtable. Globals reached through
  the GOT need default visibility.

- **Loops.** `n = v.size(); if (n > 0) for (...)`, `for (i = 0, n = v.size(); ...)` and a `long`
  counter each set up differently. So does a lambda passed to a loop helper, against the
  loop written out.
- **Early exits.** The order of the tests, and which bound is loaded first, decides the layout.
  A division happens at its first use, so where a temporary is declared matters.
- **`switch` or `if`.** Case order gives block order, the compares come out sorted. A clamp
  followed by `goto` into a case kept a branch that an assignment turned into `csel`
  (`River::Carve`).
- **By reference.** Helpers that take `const int &` compare as `x < limit`; by value the
  operands swap.
- **Bitfields.** Nibbles in their own `unsigned char` struct keep byte accesses separate.
- **Tail calls.** A local whose address is passed on blocks them, unless the callee's body is
  visible and does not keep the pointer.
- **Constant tables** visible outside the unit are not turned into `memcpy`.
- **One file.** What a function does with its arguments is only known when its body is visible.
  The map steps match only in one source file, because they call `IsOrNextTo`.
- **`static` helpers** get their reference arguments turned into values, which swaps compares.
  A plain `inline` helper keeps them.
- **Doubles copied as integers** (`mov x9, #0x400c...; stp x9, x9`): a setter that takes
  `const double &`. By value the stores become one vector store.
- **Stack slots.** A temporary bound to a reference keeps its own slot. Inside an inlined
  function (`operator=(T v) { Set(v); }`) the slot is shared with later ones.
- **Base class constructors.** A field written before the vtable pointer belongs to a base
  class (`CCityLeveledUp` derives from `CCityPopupEvent`).
- **Factories.** `boost::make_shared<T>(...)` brings its control block, the constructor and the
  destructors of `T` along, about 8 functions per class.
- **Unused lookups** in the original still move code (`Difficulty` fetches a definition that it
  never reads).
- **`size() == 0` or `empty()`.** The first compares end with begin, the second begin with end.
  `v[v.size() - 1]` and `v.back()` also differ in how the end pointer is kept.
- **`push_back` or `emplace_back`.** Full is tested with `b.eq` or `b.hs`.
- **Order of `&&` and `||`.** Simple tests are merged and sorted; a test with two loads stops
  that. Then the source order shows, so try the permutations.
- **Structs.** A member copied as a whole (`theme = themes[i]`) gives one `memcpy` for its plain
  fields. A size that is off by 4 shifts everything, and can look like a scheduling difference.
- **Enums** index with `ldr`/`uxtw`, ints with `ldrsw`/`sxtw`.
- **`last = end - 1`** written that way, not as the sum it stands for, keeps its own addition.
- **Macros.** `MAX` evaluates an argument twice; `std::min` takes references and forces its
  arguments into memory.
- **Exceptions.** `catch (X e)` by value copies the exception (`__cxa_get_exception_ptr`).
- **Conditions built up in steps.** `can = !(a || b); if (c) can = false;` keeps the tests apart where
  `!a && !b && !c` merges them (`CanSkipBattle`).
- **Loop bounds by reference.** `const int now = r;` with a named end iterator before the loop loads a
  reference argument once and rotates the loop.
- **Shared addresses.** `const int &have = v[i]` lets two branches use one computed address. Two
  accesses through different types are not merged.
- **Temporaries.** `bool free = A("x") || b;` in its own statement destroys the string before the next test.
- **Comparators** that take references load their own members before the values they compare.
- **Arrays of small structs** are filled in a different order than separate members, or than the same
  array inside a struct (`CTile::CTile`).
- **String tests.** `s != ""` gives a `csel` size test, `!s.empty()` a branch. `size() > 0` instead of
  `!empty()` can move the blocks of a whole loop.
- **Getters by value.** `std::vector<T> Get() const { return v; }` saves the reload after `operator new`
  that a plain copy has.
- **Limits.** `if (!(d < N)) x = v;` compares with N and selects on `lt`; `if (d >= N)` compares with N - 1.
- **try blocks** around only the call that throws; a larger block changes the order of the landing pads.
- **Constructors with a body.** Members set in the body are stored one by one; the same members in the
  initialiser list can be merged into one `memset`. A `char` array member turns the stack check on, a pointer array doesn't.
- **boost hash maps** with an enum key use the mixing hash, with an `int` key a prime modulus.
- **Fields one by one.** `p.x = q.x; p.y = q.y;` stores two words where `p = q` stores one doubleword.
- **Default arguments.** A call that passes `false` for a flag is specialised and inlined; the same call with
  `true` stays a call. Look for the missing throw.
- **`std::sort` tells the comparator's arguments.** By-value structs make a much larger `__sort`.
- **`__FILE__` and `__LINE__`** in library headers end up in the code; `#line` sets them.
- **Early returns.** `if (ok) return;` inside a `try`, with the error text in an `else`, keeps two copies of
  the destructor call; an early return for the error merges them.
- **Order of `&&` tests** matters even when the instructions come out in the same order: it decides which
  jumps skip a test already known to fail.
- **`std::array`**: `rand() % list.size()` keeps the 64-bit division that `% 5` loses.
- **Function pointer parameters.** A non-static helper that gets a function pointer is compiled on its own
  before it is inlined, so a float that it only copies goes through an integer register. `static` loses that.
- **Loads in both branches.** `bool ok = Test(); float r = v; if (ok) r = f(r);` keeps one load per branch;
  the same load written in both branches is hoisted. `ldr`/`ldr` where `ldp` is expected means two copies of a
  block were merged late: write the calls in both branches.
- **Float compares.** `b.mi`/`b.gt` against `b.lt`/`b.hi`, `b.ls` against `b.le` show how the source wrote the
  comparison and which branch came first.
- **`Vec2`** has a user-written `operator=` (field by field) and an implicit copy constructor (8 bytes at
  once). `operator*(const float &)` takes a reference, which decides the operand order of `fmul`.
- **Merged statics.** A file's statics start with `boost::none` and three references to boost::system
  categories, so the first function static is at +0x20. Include `<boost/none.hpp>` and
  `<boost/system/error_code.hpp>`, and keep one class per file.
- **Thunks** (`_ZThn56_...`) show member types: the address `this - 56` folds differently for a `char` array
  member than for pointers.
- **Temporaries for `const float &`** get stack slots in order of creation. Named locals change the order.
- **`std::vector<T> &v = member;`** computes the member's address before the loop.
- **Empty destructors** written out of line are a 4-byte jump to the base's.
- **Clamps.** `t < 0 ? 0 : t` gives `fmax`, `t > 0 ? t : 0` gives `fmaxnm`.
- **`empty()`** compares begin with end, `size() > 0` end with begin.
- **Fields copied together** (`ldr q`) are a nested struct in the original.
- **Setters.** `slot->SetEnabled(on)` loads the object before the value, a plain assignment the value first.
- **`push_back`** of an object of the exact type tests with `b.eq`, of a converted value with `b.hs`.
- **`new` in a ternary** keeps the null check after it, in `if`/`else` it disappears.
- **Vtable address without the GOT**: the class has only inline functions and its vtable is in this unit.
- **A 4-byte destructor** that exists on its own was written out of line; an inline one leaves none.
- **Local copies** (`Vec2 from = a;`) stop the compiler from merging float operations into vectors.
- When a few words are left, generate variants: compiling 1,000 small sources takes about
  half a minute, and the ones that match show which choice mattered.
- **`Clone`.** Merged `this != p` checks come from a `static` copy helper that gets both objects; fields copied
  again after `new X(*this)` leave extra stores.
- **By value or by reference.** `SetX(Vec2 v)` gives `ldp`, `const Vec2 &` two `ldr`. Getters that return by value
  give early loads and stack copies.
- **Running values.** A value parameter changed through a lambda that captures it by reference stays in `s0`; a
  local copy goes through a `w` register.
- **`switch` with two cases** tests the later case first.
- **`if (n > max) n = max;`** and `std::min` compare in opposite order.
- **Bits.** `x >> 3 & 1` loads a byte, `x & 8` the whole word.
- **Order of locals.** `int x1 = c.x1, y1 = c.y1;` before nested loops decides the order in which a returned struct is
  taken apart; a local for `size()` decides the direction of the loop.
- **`best = &*i`** in an `if` keeps a branch, `best = b` becomes `csel`.
- **`h > 0 ? h : 0`** becomes `fmaxnm`; `!(x >= y)` gives `b.lt`. Compare with a double constant when the original has `fcvt`.
- **Stack protector.** `char pad[]` in a struct on the stack turns it on; use `int` padding.
- **`dynamic_cast`.** Type info through the GOT needs a non-inline virtual destructor in the target class, a direct
  `adrp` a class with only pure or inline virtuals.
- **`push_back(lvalue)`** compares with `b.eq`, `push_back(rvalue)` with `b.hs`.
- **`const int &` getters** stop two neighbouring ints from being loaded as one 64-bit value; a local copy of one argument
  before the call decides which load comes first.
- **Function-local statics** need the statics of `boost/none.hpp` and `boost/system/error_code.hpp` for the right offsets.
- **Undefined registers at a call** mean an unused parameter of a function in the same file.
- **Loops that end on two tests:** `while (!found && tries <= 100) { ...; ++tries; }` and
  `if (tries++ > 100) break;` give different code; try both.
- **`b.gt` or `b.hi`.** `if (a > b) return false;` gives `b.gt`/`b.le`; a positive `a <= b` gives `b.hi`/`b.ls`.
- **Single `|`** in a condition gives one preset result and no jumps between the tests.
- **Inlined first.** Stack slots of an inlined function come before the caller's. A value one slot off may belong to a small
  getter that you wrote out in place.
- **`char` or `bool` members** in a struct that is copied: `and #0xff` or `and #1`.
- **`csel eq` or `ne`.** A flag read through a `bool` getter gives the opposite select of the plain field.
- **Unions.** Two stack slots with 4 unused bytes between them: the type holds an int (a union), not four chars.
- **Local types.** A comparator in an anonymous namespace makes `std::sort` local, and then its helpers are inlined.
- **One result.** Two `return false` with different targets: one leaves early, the other falls to the end of the function
  with a `bool` set at the start.
- **Reassigning by ternary** (`d = d > a ? x : d < b ? y : d;`) stores in every case, `if`/`else if` skips the store.
- **Lambda or loop.** If a helper that returns `bool` keeps its `tst`/`cset`, try the plain loop with a named element.
- **Empty destructors** written by hand on locals give each `return` its own exit and landing pads that only resume.
- **By-value helpers.** Stack slots shared with an inlined function's locals: the value was one of its by-value parameters.
- **`MAX`/`MIN` macros** work out their arguments twice: look for repeated calls to `Sqrt`.
- **Loops entered at the test** (`b` to the condition): the variable was copied from a `const &` parameter. By value, the loop is
  rotated behind a guard.
- **Reference getters.** `const float &GetLeft() const` keeps two neighbouring floats as two loads; as plain fields they become one
  8-byte load.
- **Repeated bodies.** Unpaired `str` of neighbouring fields in a shared tail: the source wrote that body twice, once per branch.
- **`d = root; root = Sqrt(root);`** reuses the stack slot of the argument for the result.
- **`v.push_back(std::move(p))`** or a temporary compares with `b.hs`, a named object with `b.eq`.
- **Two `Vec2` members** are cleared with 8-byte stores, an array of two isn't.
- **`GetPosition() + Vec2(c, s) * r`** and the same written per component load the fields in a different order.
- **The Mac's `qsort`.** The game was built on a Mac. Clang 3.8 sorts stack slots with the C library's `qsort`, and the Mac's puts
  equal elements in another order than Linux's. `macqsort.c` has that order and `match.py` loads it into clang. Without it,
  functions with large frames stay a few registers off.
- **Seen bodies.** If the original saw the body of a function that it still called, it knows which arguments stay unchanged. Then
  there is no test before a short string is freed (`tbz` on its first byte). Missing or extra tests: a template's body has to be in
  the header, or must not be (`json_read.h`).
- **`cmp w,#1` in the landing pads** with an empty handler: there is a `try` around the body.
- **Statics in functions** share one block per file. Their offsets are right only when all functions with statics are there.
- **`std::pair`** members are always inlined, a struct's own copy constructor isn't.
- **Functions in headers.** If two functions differ only in extra loads of a string's fields after a call, the original saw that
  the string isn't kept: the function that returns it has its body in the header (`FlagStringConvertor`).
- **Order of blocks.** When only a frame base register or the order of a few stores differs, swap the branches of an `if`.
- **By value through a getter.** `std::vector<T> all(t->list)` and `all = t->GetList()` compute the end differently. An inline
  function that takes its argument by value puts the temporaries at the top of the frame.
- **`static` or not.** A `static` variable sits in the file's block of constants, a global one after it.
- **`mov x25,x0; mov x0,x25` after every `new`**: the whole function is inside a `try`.
- **Ternaries.** `T *t = old ? static_cast<T *>(old) : new T;` and the same with `if` differ in the test and in copies of registers.
- **Which file.** If the original still frees a vector that ours knows to be empty, the called function wasn't in the same file, or
  it calls one that wasn't. Moving `WeaponTaskNode` to its own file fixed `GetTasks` that way.
- **A value that nobody uses.** Clang drops the return value of a `static` function if no caller reads it. If the original keeps it,
  the function isn't `static`.
- **One more local.** `T *info = Get(...); list.push_back(info);` and the same in one line differ in register pressure, and
  with it in which constants are moved out of the loop.
- **Last `case`.** Its place in the source decides the layout of the blocks and which endings are shared.
- **Order of zeros.** Of several locals that start at zero, the first one's register is shared by the others.
- **Small structs.** One with a constructor is aligned to 8 bytes where an array of the same size isn't.
- **Loaders with `e.what()`** have `try { ... } catch (JSON_PropertyException &e) { log }` and return what was read so far. What
  stands before the `try` decides the order of the landing pads.
- **`and w8,w0,#1; tbz`** after a call that returns `bool`: an early exit (`return`, `continue`). Without the `and`: a nested `if`.
- **Vector range functions.** Four arguments: `insert`. Three: `assign`, or a member assigned in the constructor's body.
- **`fmaxnm`** is `x > c ? x : c`. `std::max` with a literal goes through a temporary and gives `csel`.
- **Inline helpers can cost.** `if (a) x.p = &v; else x.Set(v);` written out in full each time matched where a helper gave other schedules.
- **A string argument that isn't destroyed after the call**: the called function was visible, so it is `inline` in a header.
- **Zeroing of a map's whole node** that isn't cut short: the value has a constructor of its own. With an implicit one, clang zeroes the
  value apart. Marking the constructor `inline` raises the size limit for inlining it.
- **A loop counter kept apart from its `+ 1`** (`add w26,w25,#1`): the loop runs `for (int i = 1; i <= n; ++i)` and the body uses `i`.
- **A constructor inlined as zeroing, then a call with (this, text), and a handler that joins the code again before the destructor**:
  `Archive a; try { a.Open(text); a >> value; } catch (X &) {}` in the body itself. A helper function puts the object elsewhere in the frame.
- **Copy assignment (`assign`) where a move would do**: the class declares its destructor.
- **The rest of a long loop body behind a check**: `if (known) continue;` and a nested `if` give the same instructions but other
  registers and landing pads. Try it early for a large loop.
- **`b.eq` against the vector's end instead of `b.hs`** in `push_back`: the argument is a named variable (`const T &`), so the element
  type is the variable's type, enums included. A temporary gives `b.hs`.
- **`cmp begin, end` with `begin` first** is `empty()`, `size() == 0` compares the other way around.
- **A map walk that copies the iterator before the climb** is `it++`, not `++it`.
- **An element's struct of two ints moved as one 64-bit register**: it is copied first, then added to (`GridPoint(p) + GridPoint(x, y)`).
- **Tools:** `trc.py` and `trace.py` (in the project files, `match-tools`) run a function's instructions without its branches and list the calls with the
  texts and stack offsets of their arguments: JSON keys that the compiler wrote as numbers, and a wrong order of the variables.
- **`std::string x = "";` and `std::string x;`** set up the variable at different places.
- **An obfuscated number:** `Set(v)` reads `v` again after `rand()`, `= v` reads it once, `x += v` evaluates `v` before its own `Get`.
- **An inlined search with swapped compare operands:** `infos.find(x) == infos.end()` in place, or a helper that takes the key by value.
- **`if (a == X || b == Y) {...}` and `if (a != X && b != Y) continue;`** differ in the first branch; `if (city) {...} return false;` and
  `if (!city) return false;` differ in where the shared clean-up stands.
- **`bus->Post(new X)`** loads the bus first, `X *e = new X; bus->Post(e);` loads it last.
- **A vector that is copied where a move would do:** the function returns `const std::vector<T>`.
- **A pair and a struct with the same two members** give other code in `std::sort` and `std::swap`: `std::pair` swaps member by member.
- **A small function that the caller doesn't inline** stands in another source file: split the file there.
- **Stack slots follow the order in which the code first needs them.** A variable declared before the reads and set after them has its
  slot above the temporaries of the reads.
- **`SetObject` twice in a row** in a loader is real: the original repeats lines like that.
- **`v.push_back(x)` that takes the rvalue path** (`b.hs`) although `x` is a variable: the element type differs from the type of `x`.
- **`sbfiz x,#3,#32` before a vector index:** the coordinates are cast to `short` and multiplied with an `unsigned short` width.
- **A loop entry test like `x-5 <= x+5` that stays in the code:** the arithmetic is unsigned.
- **A block that returns 0 and stands after the body:** `__builtin_expect(cond, 1)`.
- **Extra selector moves in the landing pads** mean a `try`/`catch` in the function, also when the `catch` itself is not visible.
- **`if ((a && x) || (b && y))`** in one condition and two separate `if`s differ in how the loop around them is unrolled.
- **An inlined helper that takes its bounds by reference** keeps loop guards that are removed otherwise.
- **`actor->Stop()` with `if (shared_ptr s = weak.lock()) s->Stop();` inside** has one null test less than the same line in place.
- **`it++` of a set iterator** leaves a copy of the old one (`mov x13, x10`).
- **`mul` or `add` with swapped operands:** the values are unsigned, or pass through a small inline function (`UnsignedProduct`).
- **`return std::move(x);`** copies where `return x;` builds in place.
- **Default arguments** (`std::string a = std::string()`) moved into a member zero the string with overlapping stores.
- **A small struct returned by value** from an inline getter (`GetFlags().offline`) is loaded whole as one integer.
- **`case` order** decides the order of compares in the search tree and the block layout.
- **`if (a) { ...; return X(); } ... return X();`** keeps two branches where `if`/`else` gives a `csel`.
- **A condition through a small static helper** keeps its own address computation.
- **Templates and the small functions they call** have to be in different files, or they are inlined.
- **`x.Set(expr)`** keeps the temporary in the caller's frame, `x = expr` doesn't.
- **A default argument that is a temporary** has no destructor code when the called member is inline in the same file.
- **A member of type `std::pair`** isn't merged into the `memcpy` of its neighbours in an implicit copy.
- **Names moved into a value** (`std::string n` + `std::move`) zero the source once more than a copy.
- **`if (!element || Enter())` with one body** and an `if`/`else` with two bodies: both occur in the archive templates.
- **Two copies of one template at two addresses** are usually its const and non-const version.
- **`const` and non-const `get_obj`/`get_array`** of a JSON value are two instantiations; check which address is called.
- **`NamedValue<int>("X", int(member))`** puts the number below the text on the stack; a named local doesn't.
- **An object declared outside `try`** with its work inside decides the landing pads.
- **`push_back(lvalue)`** compares the capacity with `!=`, `push_back(rvalue)` with `<`.
- **`x + width * y` or `y * width + x`** changes the operand order of the `madd`.
- **`if (f()) { ...; return true; } return false;`** or an early return: only one has the `and w8, w0, #1`.
- **Big implicit copy constructors** match at once when all member types and groupings are right (`CPlayerProfile`, 11 KB): an array is
  copied in a loop, a nested struct can have its own copy function, plain neighbours are one `memcpy`.
- **Unknown globals** are read through the GOT when declared with default visibility and with `adrp`+`add` when hidden.
- **A lock scope written out in each place** and a small inline helper differ: the helper's stack slots move to the top of the frame.
- **Landing pads** tell which file pointers are `std::unique_ptr` and which are raw with a `delete`.
- **`const char *a[3]; a[0] = ...;`** fills at run time, an initializer copies a constant.
- **Order of declaration** of a loop's counter and its result decides their registers.
- **`x.size() == 0` or `x.empty()`** changes compare operands and branch order.
- **An explicit template specialization** drops unused parameters at its calls unless it is marked `inline`.
- **boost::bind functors** need `typedef void result_type;` and a constructor in another source, or it gets inlined.
- **Include order:** boost thread and chrono before `mc_min.h`, `json_reader.h` before anything that includes json_spirit.
- **A name lookup by length and `memcmp`** is a loop over `static const char *const names[]` with `if (name == names[i])`.
- **`and w8, w0, #1` before `tbz`:** the condition is written negated.
- **A member that is read once** is a by-value parameter, read twice a `const T &`. The same holds for a getter that returns a small
  struct: call it twice to keep the order of the stores.
- **`size_t n = v.size(); i < n`** gives `sub`/`asr`/`cbz`, `i < v.size()` gives `cmp`/`b.eq`.
- **`cmp` + `ccmp`** on a pointer: `cond ? static_cast<T *>(p) : 0` with a test after it.
- **A null check left around `dynamic_cast`:** the cast sits in a small template member of the event.
- **Two loads merge** into a wider one unless a loop (`for (path = 0; path < 2; ++path)`) unrolls late. Two stores of `false` merge too:
  the source has them apart.
- **`a - CVec2(0, 1)`** adds only y, **`a + CVec2(1, 0)`** also adds 0 to y.
- **Fields stored before the vtable pointer:** a base class holds them (`CBaseRoundEvent`).
- **A `case` that falls through** keeps the order of the blocks: `ProcessGame` 0xadd3bc has one.
- **Stores of a local that nothing reads:** the local is a struct whose first member is passed on. All `Update(const float &)` get such a time
  struct; the sources name only its first member.
- **`delete` macros** take their argument three times, so `SAFE_DELETE(v[i--])` counts three.
- **One vtable offset too few in a destructor:** a base class has one more virtual function than declared.
- **`extern` through the GOT** needs default visibility; type info is hidden once the class has only inline virtual functions.
- **Arguments in registers hide their order:** floats and integers use separate registers, so only the order within each kind
  is known. What is loaded before the first call in the argument list tells the rest (`SpawnMonkeys` 0x8edf58).
- **A chain of field stores in another order** changes which register each parameter gets: the parameter that is used last gets
  the lowest register. Read the wanted order from the registers, then try orders (10 stores took about 60 tries).
- **Two byte stores but one 16-bit load** of the same pair: the pair is two `signed char`, read through a bit-field view.
- **`x <= a + n` instead of `x < a + n + 1`** lets the compiler reduce the loop's first test to the sign of `n`.
- **A copy of a `shared_ptr` followed by its release** where a move would do: the result went to a named local first.
- **A flag kept as `or` of two `cset`s outside the loop:** `bool large = w > 1 || h > 1;` declared inside the loop body.
- **Observer base:** `HandleEvent(T *, bool &)` calls `HandleEvent(T *)`, both virtual with a body. `Observers.cpp` has all event types.

## Start-up code
Nearly every file of the game has a function that fills the constants of the headers it includes (`_GLOBAL__sub_I_<file>`), at
0x1d6650-0x65c000. That is 4.7 MB, more than a third of the binary's code. The headers are in `tools/match/mc/constants/`: log channels,
texture formats, easing curves, terrains, special items, building kinds, sounds, tutorial steps and 30 protected numbers.

- `mc/startup.txt` lists the files that have nothing of their own there, with their headers in order. `match.py` checks them
  together with the small functions that free the lists. Of about 568 files it covers 416; 45 more have their start-up function in their source, and 107 have constants of their own and are left.
- **The order of these functions is the order in which the files were linked**, and that is also the order of their code. So the
  list shows where each file begins, how many files there are between two known ones, and what they include. 35 of them in a row
  are the weapon tasks, in alphabetical order.
- A source that has its start-up function also gets the right addresses for its statics.

## Finding templates
`tools/match/propagate.py --game mc [files]` follows the calls of functions that match and adds the templates and small functions they
call, when the object has them with the same code. The address comes from the call, so same-sized copies can't be mixed up.
The first run over all sources added 311 functions. Run it after every new source, then the full `match.py`.

`tools/match/vtprop.py` does the same for virtual functions and thunks, which nothing calls directly: it pairs the slots of each object's
vtables with `vtables.csv`. Its first run added about 400 functions. Run it from `tools/match/` with the same environment.

## Library code
`tools/match/libfind.py` compiles nothing itself: it takes object files, masks the
relocated fields and looks for each function at the known function starts, then
follows calls to name more. `tools/match/build_libs_mc.sh <sources>` builds the
libraries and writes `symbols/android-1.13/library.csv`.

| Source | Functions found | Bytes |
|---|---|---|
| OpenSSL 1.0.2n (GCC 4.9, flags from its own `compiler:` string) | 3,710 | 608 KB |
| libc++, libc++abi, libgcc (prebuilt in the NDK) | 1,311 | 426 KB |
| libpng 1.6.17 (clang -O3), boost 1.63 (clang -O2) | 357 | 114 KB |
| TinyXML++ of 2009 (clang -O3) | 85 | 32 KB |
| STL/boost templates (`mc/lib/instances.cpp`) | 208 | 70 KB |

Template names can have the wrong type arguments: `map<string,int>` and
`map<string,float>` compile to the same bytes. zlib was tried and does not match with
these flags. Lua, curl, libjpeg are not done. TinyXML++ is partly
done: the game's copy is a newer version, and functions that throw hold its line numbers.
- **Destructors.** An implicit one, an inline `{}` and one in the `.cpp` file inline their bases differently.
- **`std::map::find`** and a test of the result in the same function compare with `end()` twice; an inline `const` helper that
  returns the value or 0 compares once.
- **Alloca order** (stack offsets of temporaries) follows the order of blocks in the source, code order needn't: swap
  `if`/`else` or `case` blocks when only offsets differ.
- **`unsigned long n = v.size();`** before the test keeps the `asr` apart from the `cmp`.
- **Copying a small struct with `ldr q0`** needs a type without constructors.
- **Queue loops.** `for (; !q.empty(); q.pop_front())` and `while` with a pop at the end differ in the block-size compare.

## What is left
| Part | Functions | Bytes |
|---|---|---|
| Start-up and import code, 0x1d6650-0x65c000 (3.65 MB of it done) | 4,682 | 4.7 MB |
| Game, engine and template code, 0x65c000-0xcd0000 | 18,171 | 6.7 MB |
| Third-party code not identified yet, 0xcd0000+ | 2,900 | 1.2 MB |

Of the game part, 12,303 functions are under 256 bytes but hold only 0.8 MB. The
195 functions over 4 KB hold 1.6 MB. A full match is a long project; unit by unit,
starting with the rules the bot needs, is the useful order.
