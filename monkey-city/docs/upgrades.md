# How towers are made and upgraded (Android 1.13)

Read from byte-matched functions of `TowerFactory.cpp` unless a line says otherwise. JSON keys are the game's, other names are ours.
Not checked in game.

## Making a tower (`CTowerFactory::Instantiate` 0x6e7d80, same instructions as the original but not yet the same registers)
In this order:
1. The fields of the loaded definition are copied, buffs included.
2. **Special items**: every item that the city has adds its modifiers to the towers that its filter accepts.
3. **Monkey Knowledge**: a card counts if its filter accepts the tower. Each rank up to the player's, 15 at most, adds its modifiers,
   unless the rank has a filter of its own that refuses the tower. Ranks add up.
4. The target mode, which the modifiers can change. The first four modes (1, 2, 4, 8) always come together.
5. The weapons of `DefaultWeapons`. An empty name leaves its slot empty. Then the aircraft and the picture.
6. Knowledge again: extra shots, always on the weapon in slot 0.

Steps 2 and 3 need a city in the profile. In a battle against another player the game copies the other side's data here and then
does not use it: the tower gets **your** knowledge and items, whoever owns it.

## Upgrading (`ApplyUpgrade` 0x6ec6fc)
The upgrade comes from `<tower>.upgrades`, by its name. It can change the tower, one weapon, or a list of weapons. If it is for the
aircraft, the same changes go to every aircraft that the tower made instead of to the tower.

### Weapon changes (`UpgradeWeapons` 0x6ef9a0)
`SlotIndex` names one slot, else `SlotIndices` several, else it is slot 0. Slots that the tower doesn't have are skipped.
What happens to the weapon itself is in `CWeaponFactory::ApplyUpgrade` 0x7018a4, not written yet.

### Tower changes (`UpgradeTower` 0x6ede54)
| Key | Effect |
|---|---|
| `Weapons` | an object with slot numbers (0 to 34) as keys. An empty name removes the weapon. A name puts a new weapon there, on or off as in the tower's `ActiveWeaponSlots`, and **the upgrades that the tower already has are applied again to that new weapon**, left path first |
| `EnableSlot`, `EnableSlots` | turns slots on |
| `Replace`, `Adjust` | new values, or amounts to add: see below |

Keys inside `Replace` and `Adjust`:
| Key | Effect |
|---|---|
| `Aircraft` | makes these aircraft; with `Replace` the old ones go first |
| `TargetingMode` | adds the mode and switches to it |
| `AvailableTargetModes`, `AvailableFlightModes` | added to the list, never removed |
| `CanTargetCamo`, `RotatesToTarget`, `FiresWeaponsInSequence`, `DontResetAnimation` | only with `Replace`; ignored in `Adjust` |
| `PlacementFiringSequence`, `FiringSequence` | replaced; every group starts at its first slot again |
| `SkipFirstFrameWhenFiring`, `UseDefaultRangeCircle`, `DrawWeaponsOnTop`, `InitialAngle` | replaced |
| `AircraftSpeed` | replaced, or changed by the amount in `Adjust` |

A wrong value in the file stops the upgrade halfway without a message (`JSON_PropertyException` is caught); what was done stays.

## Pro towers
`IsPro` 0x6ecdb8 looks for `Pro` in the tower-type table, `GetNonProVersion` 0x6ece54 gives the normal tower of a Pro one and 0, with
a line in the log, for types that are neither.

## Seen on the way
`STowerInfo::Has` tests whether an upgrade exists. It takes the *length* of the first path's list as the number of paths, so with
four upgrades it also reads the two lists that follow in memory (prices). It does no harm: only paths 0 and 1 are ever asked for,
and a longer list there only makes the test more lenient.
