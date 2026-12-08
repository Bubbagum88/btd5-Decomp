# Damage, immunities and the lead/frozen pierce block (Android 4.8)

Source: Ghidra decompile plus `objdump` disassembly, 2026-12-08. Image offsets.
Ported: BTD5-bot `btd5/sim/src/{flags,bloons,projectile}.rs`.

## Flags
- Bloon `Type` → `SBloonInfo+0x38` (bloon factory category 0, `1 << index`; `CBloon::GetTypeFlag`
  0x448c34 reads it through `CBloon+0x270`). "MOAB-class" everywhere below means `type > 0x1fff`.
- `DamageType` (Damage task +0x19c) and the bloon's `DamageImmunity` (+0x284) use the same bits:
  weapon factory category 1 (Piercing 1, Fire 2, Explosive 4, Plasma 8, Juggernaut 0x10,
  MOABMauler 0x20, Ice 0x40, Foam 0x80). `CBloonFactory::CreateInfoFromJSON` (0x3b7f70) reads
  `DamageImmunity` with the convertor of the factory at `context+0x140` (+0x80), which is the one
  that has these names. Unknown names give 0.
- `CBloonFactory::Instantiate` (0x3b934c) copies the prototype's +0x284 to each bloon.
- Shipped data (`BloonDefinitions`): Lead 0x33, Golden 0xa3, Ceramic 0xa0, White 0xf0, Zebra 0xf4,
  Black 0xb4, Red–Pink/Rainbow 0xb0, MOAB-class 0x90, Dreadbloon 0x93.

## Damage task (`CApplyDamageTask`)
Parsed in `CWeaponFactory::CreateTask` (0x3ef814, decompile times out; read from the disassembly at
0x3f1b9c): `DamageType` → +0x19c through the category-1 convertor; `Amount` → +0x1a0 through the
integer reader 0x7b3e84; then optional `Include` / `Exclude` bloon filters → +0x1a8.

`CApplyDamageTask::Apply` (vf51 = vtable +0x198, 0x560620), against bloon `b`:
```
if b == null: terminate
if !filter(+0x1a8).Passes(b): terminate          // 0x43920c; empty filter passes
ignore = stack(+0x170).CanPopAllBloons(false)    // CModifierStack::vf23 0x4bd1fc (modifier +0x9e/+0x9f)
0x449718(b, stack)                               // b+0x2b4 = stack.vf15((float)b+0x2b0); not damage
dmg = (float)stack.Damage((float)(uint)amount)   // vf18 0x4bce60, see below
CBloon::TakeDamage(b, dmg, type, ignore)
if b popped and the task's owner (+0xd0) exists: owner.vf51(1, b)
terminate (vf 0x1a8)
```
`CModifierStack::vf18` (the Damage stat, stack vtable +0x90, modifier +0x68 as in
towers-and-timing §4): `v = (float)(uint)fmadd(v, mult, add)` per modifier (one `fmadd`, then
`fcvtzu`/`ucvtf`), final `fcvtzu`. With no modifiers the damage is the JSON integer.

## `CBloon::TakeDamage` (0x449754)
```
if (b.immunity(+0x284) & type) && !(ignore & 1): (dispatch a "blocked" CBloonDamagedEvent if +0x2ac); return
d = b.multiplier(+0x2a0, ctor 1.0) * amount      // fmul
b.lastDamageType(+0x310) = type
b.health(+0x29c) = health - d                    // fsub, not fused
if health <= 0: b.popped(+0x298) = 1
(events, damage-level sprites, ceramic/MOAB sounds)
```

## `CProjectile::OnHitBloon` (vf60 = +0x1e0, 0x57a07c)
```
if pierce(+0x228) == 0: return
if OnlyCollidePastCutOff(+0x28a) && !pastCutOff(+0x28b): return
leadOk = frozenOk = true
for task in collisionTasks (vector +0x290):
    c = task.Clone()  (vf48 +0x180); proj.vf 0x1c8(c); systems+0xe8 .vf 0x10(c)
    c.Apply(bloon)     (vf51 +0x198)                  // damage lands immediately
    if c.taskType(+0x118) == 2 (Damage):
        blocked = (c.damageType & bloon.immunity) != 0 && c.damageType != 0x10
        if bloon type in {Lead 0x100, Golden 0x1000, Dreadbloon 0x80000} && blocked: leadOk = false
        if bloon.status(+0x27c) & 1 (frozen) && blocked:                          frozenOk = false
if pierce > 0:                                        // negative pierce = unlimited: untouched
    pierce -= 1
    if !leadOk || !frozenOk:
        pierce = 0
        Lead/Golden: 0x433794(4) and 0x42c0f0(facing − 270, …) (presumably clink + spark);
        Dreadbloon: CBloonSparkEvent; else 0x433794(2)
    if pierce < 1 && TerminateOnZeroPersists(+0x234): Destroy (vf53 0x57a5a8)
if !destroyed(+0xd8) && collisionType(+0x22c) == Once && bloon type > 0x1fff:
    0x57632c(proj, bloon.id)                          // push_back on the vector at +0x1c8
movement(+0x168).OnHit(bloon)                         // vf 0x18, tail call
```
Consequences:
- Juggernaut (0x10) is in Lead's immunity list, so it does no damage to Lead, but it never zeroes
  pierce: the projectile loses one pierce and flies on.
- An immune non-lead bloon (e.g. White vs Ice) costs one pierce only, unless it is frozen.
- Unlimited-pierce projectiles are never stopped by lead.
- The check uses the bloon's immunity even when `CanPopAllBloons` let the damage through, so such
  a projectile still loses its pierce on lead (bit for bit what the code does).

`Destroy` (0x57a5a8): returns if +0xd8 already set; runs the terminate tasks (+0x1f8; skipped when
+0x238 is set and pierce != 0), then sets +0xd8 = 1. `CollideProjectile` stops on +0xd8 or pierce == 0.

## `Once` bookkeeping
- Bloon ID (+0x1c8): `CBloon::CBloon` (0x4485b8) pre-increments the global 0xc92820 (prototypes
  count too), so IDs are unique but not small. Projectile ID is +0x1c0.
- `TestProjectileHit` (0x403268), after `OnHitBloon`: for `Once` and type < 0x2000, the projectile
  ID goes into the bloon's 20-ring (slots +0x214, count +0x264 saturating at 20, write index +0x268
  mod 20).
- MOAB-class bloons are remembered on the projectile instead (above).
- `CBloon::WasHitBy` (0x449af4): any of the first `count` ring slots == projectile ID → true; else
  tail-calls 0x57a428(proj, bloon): for each ID `m` on the projectile's list, `m == bloon.id` or
  `m` is one of the bloon's ancestor IDs (slots +0x1cc, count +0x20c) → true.
- `PopBloon` (0x401858), per child: if the parent is MOAB-class, push the parent's ID onto the
  child's 16-ring of ancestors (+0x1cc, write index +0x210 mod 16, count +0x20c saturating at 16);
  then push the parent's ancestors (slots 0..count), then the parent's projectile ring
  (slots 0..count). So a `Once` projectile that hit a MOAB never hits that MOAB's descendants.

## `DamageSpread` (`CDamageSpreadTask`, task type 33)

First Strike Capability (`MonkeySub/MonkeySubFirstStrike.weapon`): a collision task on the missile.
Ctor 0x56e358 (size 0x1b0), Clone 0x56e390, factory case 0x3efa48.

| Key | Offset | Reader | Default |
|---|---|---|---|
| `Range` | +0x19c | float, scale 0.625 | 0 |
| `MaxTargets` | +0x1a0 | int | 0 (never read by Fire) |
| `DamageType` | +0x1a4 | enum, category 1 | 0 |
| `Amount` | +0x1a8 | int, used as u32: the pool | 0 |
| `BossDamageMod` | +0x1ac | float, scale 1 | 1.0 |

Fire (vf51 0x56e3f8) at `(x, y)`:
```
SetPos(x, y)
filter = weapon filter (0x3eed8c → +0x10) + (camo 0x400 excluded unless CProjectile::CanSeeCamo(task))
list = CBloonManager::FindAllInRange(x, y, Range, filter)
std::sort(list, less 0x56e2ec)                   // 0x56e83c, libc++ classic __sort
    less(a, b) = RBE(a) == RBE(b) ? b.distance(+0x320) < a.distance : RBE(b) < RBE(a)   // u32
spread(list)                                     // 0x56e570
Terminate
```
Spread (0x56e570):
```
repeat:
    if list empty: return
    any = false
    for i = 0.. while pool(+0x1a8) != 0 and i < len:
        b = list[i]
        if !b.popped(+0x298):
            if !b.paused(+0x294) and b.active(+0x295):
                amt = ucvtf(pool); h = b.health(+0x29c)
                d = (h < amt) ? h : amt                          // fcmp + fcsel mi
                e = (h < BossDamageMod*amt) ? h : BossDamageMod*amt
                if b.boss(+0x2ac): d = e
                TakeDamage(b, d, DamageType, 0)
                pool = fcvtzu(ucvtf(pool) - d)
                if b.popped: owner tower(+0xd0).vf198(1, b)       // pop credit
                any = true
        elif GetTypeFlag(b) != 2 and b.children(+0x270) not empty and !paused and active:
            c = factory.def(first child name)
            v = c.health(+0x88) * GetBloonHealthMultiplier(c.type(+0x38), round +0x28)  // 0x4b1894
            d = (v < ucvtf(pool)) ? v : ucvtf(pool)
            TakeDamage(b, d, DamageType, 0)
            ApplyStatus(b, MultiLayerDamage effect (arg 1000, +0x34 Kill = 1), force 0)
            pool = fcvtzu(ucvtf(pool) - d)
            any = true
until !any
```
So the pool goes to the biggest bloons first, then each later pass pushes one child's health of
overkill into every popped parent; MultiLayerDamage hands that overkill to the children on pop.

Port: BTD5-bot #105 (`damage_spread.rs`). Not ported: the pop credit, bosses, paused/active.
