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

Used by the bot: `btd5/sim/src/bloons.rs` (BaseSpeed), `projectiles.md` (`NumPersists` through
`ReadInt`).

## Open questions

- Where the adjustment object comes from (non-null reader `+0x08`), and the adjustment scale used.
