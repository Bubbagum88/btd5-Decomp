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
| Regrow | 3 s per type. The clock stops under ice, Bloonchipper, move-on-curve and vacuum, and runs at half speed under glue. A bloon that grew above its lowest type gives no cash. A child starts its clock at 0. | `Update` 0x905c18 (1 word differs), `mc/RegenStatusEffect.cpp` |
| Bloonchipper hold | Ceramic: as many hits as it has health, 1 damage each. MOAB 2 hits, bigger ones 6, 100 damage each, at least 0.8 s apart when the base interval is below 1. Popping a MOAB-class bloon ends the hold. A bloon let go follows a curve for 0.8 s. | `mc/ShredBloon.cpp` |
| Vacuum | Pulls the bloon at speed 50 to the point at twice the tower's range, with a shake of up to 50 per second. The time the weapon was already active is taken off the duration. The bloon then goes back to the track. | `mc/VacStatusEffect.cpp` |
| Effect that fires a weapon | Flags say when: 1 applied, 2 popped, 4 removed, 8 each update, 0x20 only the last pop, 0x40 only the last layer. | `mc/WeaponStatusEffect.cpp` |
| Viral frost | Jumps to a bloon at most 10 behind. Two bugs to copy: the inner loop uses the outer loop's counter, and a fully immune bloon behind ends the spread. | `Fire` 0x908764 (3 words differ) |
| Move back to the track | The copy for children does not take over the range. | `mc/MoveToPathStatusEffect.cpp` |

The curve's length table is wrong in the game: `CBezierCurve::Build` 0xb1c6f4 adds up how much the
distance from the origin changes per step, not the distance between the points. A bloon's speed along the
curve is therefore uneven. A simulator has to copy the error.

## How the bloon uses them
From `mc/Bloon.cpp`. `ApplyStatus`, `Update`, `MoveAlongPath` and `TakeDamage` follow the original step by
step but are not byte-exact yet.
- Effects run in order of their flag on each update. A second effect of a kind already there is dropped.
- Damage is multiplied by the bloon's "damage taken" value. Popping a layer uses up one layer of effects
  that last a limited number of layers.
- In late rounds the speed is also multiplied by `max(1, (round - 85) / 115 * 6.6)`, which passes 1 at about
  round 103.

## The track
From `mc/Path.cpp` and `mc/SparseGraph.cpp`.
- Node flags: 4 tunnel, 8 under a bridge. Link flag 4: jump to the next node without distance.
- Position flags: 0x100 past the end, 0x200 between two points, 0x400 tunnel, 0x800 bridge.
- A track whose last node links to itself is a loop.
