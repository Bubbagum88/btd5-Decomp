# Bloonchipper: BloonStore, ShredBloon, Suck, MoveOnCurve, Daze, Vac

Addresses are image offsets. Ported in BTD5-bot #127.

## Status bits
ShredBloon 0x200000, MoveOnCurve 0x400000, Daze 0x800000, Vac 0x1000000, BloonChipperSuck 0x4000000.

## Bloon flags
* +0x295 **active**: target searches, projectile hits (`TestProjectileHit`) and DamageSpread skip
  inactive bloons.
* +0x296 **held**: status effects still update, but `MoveAlongPath` is skipped (bloons.md).
* +0x18 sprite visible.

## `CBloonStore` (a `CWeapon` subclass; ctor 0x52d8e0, built when the weapon has `UseBloonStore`)
* +0x1c8 vector of stored bloon pointers; +0x1e0 cap = 10. `BloonStoreCap` is read only in
  `ApplyUpgrade` (0x3f92c0).
* Update (vf10, 0x52e158) = `CWeapon::Update` with a gate **can_fire**: false if any stored bloon is
  MOAB-class (type flag >= 0x2000); otherwise the weight sum < cap, where Ceramic (0x800) and 0x1000
  weigh 3 and every other bloon 1.
* Wind-up finishes only when can_fire; it then pushes the weapon target (+0xc0) into the store and fires.
  Idle engages only when can_fire, and this idle branch skips the tower mode mask.
* The store rewrites the tower's RotatesToTarget each update (Supa-Vac: false when cooldown <= 8).
* Event handlers remove every entry of the bloon: BloonPopped 0x52df54, BloonEscaped 0x52ddfc,
  BloonLeftStore 0x52e0ac.

## Suck (`CBloonChipperSuckStatusEffect`, ctor 0x53f49c)
A marker that never expires. Removed when ShredBloon or MoveOnCurve is applied.

## ShredBloon (`CShredBloon`)
* Ctor 0x54f06c: duration s0 -> +0x14/+0x18, DamageRate s1 -> +0x34/+0x38, Amount (int) +0x44,
  ShredsMultipleLayers +0x48.
* OnApply (vf4, 0x54f148): RemoveStatus(0x5000011); active = 0, held = 1, paused = 0; position = tower
  position. Then:
  - remaining < rate: count 0.
  - Ceramic: count = (int)health, amount 1, remaining = rate * (float)count.
  - MOAB (0x2000): if rate < 1, rate = 0.8 (+0x38 and remaining); remaining = r + r, count 2, amount 100.
  - type >= 0x4000: as MOAB with remaining = r * 6, count 6, amount 100.
  - else remaining = rate, count 1.
* Update (vf6, 0x54f6c8):
  ```
  remaining -= dt
  if remaining >= 0 || count != 0:
      if rate >= 0 && count != 0:
          acc = dt + acc
          if acc >= rate + (-0.0001):
              acc -= rate; count--
              if multi && !MOAB-class: apply CMultiLayerDamageEffect(kill 0)
              TakeDamage((float)amount, type 8 Plasma)
              if popped && MOAB-class: count = 0; remaining = 0
  else expired
  ```
* OnRemove (vf5, 0x54f8bc): unless popped: BloonLeftStore event, visible, active = 1, paused = 0, apply
  MoveOnCurve(0.8).
* Clone (vf2, 0x54f618): count 0, acc 0, remaining copied (children re-run OnApply).
* Factory: `CApplyStatusEffectTask::Fire` 0x5612d8 (Shred call at 0x561740).

## MoveOnCurve (`CMoveOnCurveStatusEffect`, ctor 0x5492e0)
* OnApply (0x5493a4, needs the tower): RemoveStatus(Suck); target = path sample at the bloon's distance.
  Two tower RNG draws u: `r = Lerp(60, 100, u)`, `a = Lerp(-40, 40, u)` (`Math::Lerp` 0x821f4c);
  `ang0 = (angle + 180) +- 90`, `ang1 = a + ang0`; radians `(x * pi) / 180` (0x821eec).
  P0 = (30 cos ang0 + tx, 30 sin ang0 + ty), P1 = (sqrt(r*r + 25) cos ang1 + tx, ... sin ang1 + ty).
  Cubic Bezier P0, P1, target, target (`CBezierCurve` 0x704f3c) sampled at u/300 for u < 300
  (0x704ff0: `fma(P3,t3, fma(3P2*t2, s, fma(P0, s3, (3P1*t)*s2)))`).
  Eval 0x704f6c: index = fcvtzu(clamp(t) * 299). Position = eval(elapsed / 0.8); held = 1.
* Update (0x5496a4): remaining -= dt; elapsed = dt + elapsed; expired if remaining < 0; position = eval.
* OnRemove (0x54970c): if expired and not popped: RemoveStatus(Suck), held = 0.
* Clone (vf2) 0x5495fc.
* A MoveOnCurve added during the bloon's effect walk updates in the same tick (the walk goes by flag
  order, so an effect inserted mid-walk is still reached).

## Daze (`CDazeStatusEffect`, flag 0x800000, ctor 0x543604)
The base Bloonchipper weapons (`Bloonchipper`, `BloonchipperLead`, `BloonchipperMoab`) list
`DazeEffect` (`Duration` 4.5, `NumPersists` -1) as terminate task 1, next to ShredBloon (task 0).
* Factory case 0x800000 (in 0x5612d8): `CDazeStatusEffect(StatusDuration(Duration), ...)`; the ctor
  calls `CModifySpeedStatusEffect(scale 0.5, duration)` (`fmov s0, #0.5` at 0x54361c), then sets
  duration (+0x14) and remaining (+0x18) to the duration.
* ModifySpeed (0x547e04): `scale * speed`, so a dazed bloon moves at half speed.
* Update (0x5439fc): `remaining = remaining - dt`; expired unless `remaining > 0` (`b.hi`), the same as
  Stun.
* Clone (0x543934): the child's remaining is the parent's **duration** (+0x14), so each pop child
  is dazed for the full time again. Stun's clone (0x551c98) copies the parent's remaining instead.
  Both copy +0x28/+0x2c (persists) through 0x547e90.
* OnApply (0x543704), OnRemove (0x543a84) and Draw (0x543918) only handle the `confused_status.json`
  sprite.

## Vac (`CVacStatusEffect`, flag 0x1000000, ctor 0x55280c): Supa-Vac
The `BloonchipperSupaVac` weapon (manual ability, cooldown 40) fires a `TimerFire` (0.2 s, 40 loops = 8 s)
whose `AreaOfEffect` (range 140, all targets) applies `VacStatus` (`Duration` 8) to bloons not already
Sucked, Vac'd or Shredded. MOAB-class bloons are immune (their `StatusImmunity`).

Fields: duration +0x14, remaining +0x18, expired +0x1c, tower +0x20, pull offset +0x58, arrived byte
+0x60, saved render layer +0x64. The ctor sets remaining = duration, +0x30 = 1 and stops-movement
(+0x10) = 1. **Neither the ctor nor the clone writes +0x60**, so a fresh effect's arrived flag is
whatever the heap held (game bug; a non-zero value skips the pull and starts the shake at once).

* Factory case 0x1000000: `CVacStatusEffect(StatusDuration(Duration))`.
* OnApply (0x552a28), with a tower: a dead tower (+0x184) only sets expired. Else
  `d = bloon − tower`; `len = sqrt(fma(dx, dx, dy*dy))` (`fmla`); `d /= len` unless 0;
  `offset = (r + r) * d` with `r` = the tower's `PlacementRadius` (+0x1d0). Subscribes to
  `CBloonPoppedEvent` and `CTowerRemovedEvent`; `RemoveStatus(MoveOnCurve 0x400000)`; then with
  `w = GetWeapon(last slot)` (0x4befc4 on `slots.end[-1]`): `remaining = fmax(duration − w.timer (+0x60), 0)`,
  so every pulled bloon lets go when the ability's 8 s end. Render layer +0x28c = 4.
* Update (0x552c7c), when not expired: `remaining -= dt`; if `remaining < 0` (`b.pl`): expired, apply
  `CMoveToPathStatusEffect(min 0.95, max 1.0, mask 0x23)` with the Vac's tower, forced, and drop the bloon
  pointer. Else with a tower, `target = offset + tower position`:
  * not arrived: `d = target − pos`; if `fma(dx, dx, dy*dy) <= 5.0` set arrived and return (no move);
    else `d /= sqrt(..)` (unless 0), `pos = pos + (d * 50) * dt` (vector `fmul`, `fmul`, `fadd`).
  * arrived: `u = (float)(u32)NextRandom(tower) * 2^-31`, `v = Lerp(-1, 1, u)` (0x821f4c),
    `j = (v * 50) * dt`, `pos = target + (j, j)`. The same `j` on both axes, so the bloon shakes along
    the diagonal, and each Vac'd bloon draws once per tick from the tower's RNG.
* `CBloonPoppedEvent` for its bloon (0x552e90): `CMoveToPathStatusEffect(1.0, 1.0, 0x23)` with the tower,
  forced (one RNG draw, distance unchanged). `PopBloon` (0x401858) dispatches the event **before** it places
  the children and clones the statuses, so the children inherit this MoveToPath (snapping them back toward
  the path) as well as a Vac clone (pulling them to the tower again). Both run; MoveToPath (flag 0x10) first.
* `CTowerRemovedEvent` for its tower (0x552fa8): expired; if it still has a bloon,
  `CMoveToPathStatusEffect(1.0, 1.0, 0x23)` with that tower, forced.
* OnRemove (0x5530e0): if the bloon is set, not popped and expired: restore the render layer.
* Clone (0x552bd8): duration, remaining (+0x18), persists and tower copied; offset 0; +0x60 not written.
* `CMoveToPathStatusEffect` ctor 0x54a174 is `(min, max, this, remove mask)`; its OnApply (0x54a1f4) runs
  the setup 0x54a264 (`distance = Lerp(min, max, unit(NextRandom)) * distance`, target = path sample,
  unit direction) unless already set up, then `RemoveStatus(mask)`.

## Tower turning
The tower turns (vf 0xc8) only on engage and wind-up with a target (towers-and-timing.md, Aim).
The Bloonchipper rotates only while its store rule sets RotatesToTarget.

## Not traced
BloonchipperCollect. Vac: the order `CEventManager` calls subscribers in (it decides the RNG draw order
when a tower with several Vac'd bloons is sold).
