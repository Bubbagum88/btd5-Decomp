# Status effects on bloons: what differs or is worth knowing

The common rules are in [`btd5/docs/mechanics/status-effects.md`](../../btd5/docs/mechanics/status-effects.md).
Everything here is read from the Android 1.13 binary, from functions in `tools/match/mc/` that compile to
the same bytes (except where noted). Nothing was checked in the running game.

| Effect | Rule | Function |
|---|---|---|
| Foam | Has the same flag as the signal flare (0x8000). A bloon has one or the other. | `CFoamStatusEffect::GetFlag` |
| Weaken (`CDamageMultiplierStatusEffect`, flag 0x20000000) | Damage taken x2. Ends with its time. A plain copy goes to the children, and the count of effects that point to the tower isn't raised. | 0x901e20 on, `mc/DamageMultiplierStatusEffect.cpp` |
| Contested territory (flag 0x10000000) | Multiplies health, and the health limits at which a MOAB's damage pictures change. | `OnApply` 0x901264 (7 words differ) |
| Cripple MOAB | At most 2 s on type 0x2000 (BFB) and 0.5 s on type 0x4000 (ZOMG). Bosses get speed 0 and show snow. | `mc/CrippleMOABEffect.cpp` |
| Daze | Children get the full time again, not what was left. | `mc/DazeStatusEffect.cpp` |
| Boss speed change | Sets the speed, where the normal effect multiplies it. Its copy is a normal effect, which multiplies. | 0x903eb0-0x9043e4 |
| Move along a curve | A bloon spat out by the Bloonchipper follows a Bezier curve back to the track. | `mc/MoveOnCurveStatusEffect.cpp` |
| Move back to the track | The copy for children does not take over the range. | `mc/MoveToPathStatusEffect.cpp` |

The curve's length table is wrong in the game: `CBezierCurve::Build` 0xb1c6f4 adds up how much the
distance from the origin changes per step, not the distance between the points. A bloon's speed along the
curve is therefore uneven. A simulator has to copy the error.
