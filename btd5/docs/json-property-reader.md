# JSON property reader (Android 4.8)

Build: Android 4.8. Addresses are image offsets (Ghidra − 0x100000).

The data factories (bloons, weapons, towers, ...) read numbers through a small reader object. The
class is `JSON_PropertyReader`: it is the parameter type in `CMap::LoadModifiers(JSON_PropertyReader &, ...)`
(0x4575b8) and `CDailyQuestPopBloon::SetTypeDataFromJSON(JSON_PropertyReader, ...)`, and its getters throw
`JSON_PropertyException("No property or adjustment could be found by this name")`.

## Layout

| Offset | Type | Meaning |
|---|---|---|
| `+0x00` | `mObject*` | base object (the definition being read) |
| `+0x08` | `mObject*` | adjustment object (may be null) |
| `+0x20` | byte | missing keys allowed (no exception) |
| `+0x24` | float | adjustment scale |
| `+0x28` | float | value scale |

`CBloonFactory` keeps its reader at factory `+0x08`, so it sets the value scale through factory `+0x30`:
9/14 (0x3f249249) just before `"BaseSpeed"` and back to 1.0 just after (`CBloonFactory::Create`
0x3b7f70). See `mechanics/bloons.md` for that unit.

## Getters

`JSON_PropertyReader::GetDouble(reader, double *v, key)` (0x3b5040). `*v` holds the default on entry:
```
inBase = LookupDouble(base, &json, key)        // 0x3b51b4: false when the object is null or lacks key
inAdj  = LookupDouble(adjustment, &adj, key)
if inBase: *v = json * (double)scale           // value read straight into *v, then fmul
if inAdj:  *v = fma(adj, (double)adjScale, *v) // fmadd d0, adj, adjScale, v
if neither and not +0x20: throw JSON_PropertyException
```

`JSON_PropertyReader::ReadFloat(reader, float *v, key)` (0x7b3d7c) widens `*v` to double, calls
`GetDouble`, and stores `(float)` of the result. So a float field is `(float)((double)json × (double)scale)`
(one rounding, at the end). A missing optional key keeps the default unscaled.

`JSON_PropertyReader::GetInt(reader, int *v, key)` (0x381c50, through `LookupInt` 0x381d9c) works the same
way without scaling: `*v = json` if the base has the key, then `*v += adj` (plain integer add) if the
adjustment has it. `JSON_PropertyReader::ReadInt` (0x7b3e84) is the wrapper the factories call.

`JSON_PropertyReader::GetBool(reader, bool *v, key)` (0x381968): `*v = json` if the base has the
key, then `*v |= adj` if the adjustment has it. An adjustment can only turn a flag on.

The guarded wrappers `TryReadBool` (0x376298), `TryReadInt` (0x376450) and `TryReadFloat` (0x37b370)
return false without touching `*v` when neither object has the key. Otherwise they clear the
missing-keys flag around the read.

The enum/flag reader (0x3ba95c) takes the names from the base, else from the adjustment, and
**replaces** the value with their flags (`*v = 0`, then OR each name).

Where the adjustment object comes from: upgrades. `CWeaponFactory::ApplyUpgrade` (0x3f8960) and the
tower upgrade (0x3e08c0) read `Replace` as the base and `Adjust` as the adjustment. A `TaskUpgrade`
`Adjust` step is the adjustment alone, and a `Replace` step is the base alone. See
`mechanics/upgrades.md`.

Used by the bot: `btd5/sim/src/bloons.rs` (BaseSpeed), `projectiles.md` (`NumPersists` through
`ReadInt`).

## Open questions

- The value scale at the time of `CWeaponFactory::ApplyUpgrade` is whatever `Create` left (1.0).
  So a `Replace` `TargetRange` would be unscaled. No shipped upgrade does that.
