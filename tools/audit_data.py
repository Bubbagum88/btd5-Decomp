"""Audit the decrypted BTD5 game data for data bugs (documentation only - we do not fix them).

Checks, each a whole class of bug rather than a one-off:
  1. type-mismatch   .weapon whose "Type" differs from its filename (temple sacrifice levels)
  2. duplicate-key   the same key twice in one JSON object (json_spirit keeps one silently)
  3. empty-file      zero-byte / unparseable data files
  4. no-forcepersist explosive projectile (CollisionType Once + AreaOfEffect child) without
                     ForcePersists: extra pierce (Monkey Fort, Call to Arms, Popping Power) multiplies it
  5. unread-key      key in tower/weapon/upgrade/bloon/mode data that the binary never reads:
                     not a .rodata string and not assembled from inline string chunks in any
                     decompiled function (needs the Ghidra dump; skipped if not given)
  6. bad-modifier    key inside a "Modifier" block that CTowerStatModifier::FromJSON (0x3dbe94)
                     does not parse, so the buff silently does nothing
  7. dead-upgrade    upgrade TaskUpgrade selection (SelectByType / SelectByLocation) that matches
                     no weapon that can ever be in that slot, so the edits after it are lost
  8. unknown-name    TowerType / BloonType / StatusEffect / Bloon names that nothing defines

Usage:
  python3 -I tools/audit_data.py <Assets/JSON dir> [libnative.so] [decompiled dir ...]
(give the full dump and any retry dumps, e.g. decompiled-all decompiled-retry decompiled-retry2:
a key read only by a function missing from the dump would be reported as never read)
Prints a markdown report on stdout.
"""
import collections, glob, json, os, re, shutil, subprocess, sys


def load_all(root):
    files, dups, broken = {}, [], []
    for path in sorted(glob.glob(os.path.join(root, '**', '*'), recursive=True)):
        if os.path.isdir(path) or not re.search(r'\.(weapon|tower|bloon|upgrades|mode|json|path|props|map)$', path):
            continue
        rel = os.path.relpath(path, root)
        raw = open(path, 'rb').read()

        def hook(pairs, rel=rel):
            c = collections.Counter(k for k, _ in pairs)
            for k, n in c.items():
                if n > 1:
                    dups.append((rel, k, [v for kk, v in pairs if kk == k]))
            return dict(pairs)
        try:
            files[rel] = json.loads(raw.decode('utf-8-sig'), object_pairs_hook=hook)
        except Exception as e:
            broken.append((rel, len(raw), str(e)[:60]))
    return files, dups, broken


def walk(o, fn, path=()):
    if isinstance(o, dict):
        fn(o, path)
        for k, v in o.items():
            walk(v, fn, path + (k,))
    elif isinstance(o, list):
        for i, v in enumerate(o):
            walk(v, fn, path + (i,))


def inline_fragments(decomp_dirs):
    """Per-function sets of string pieces Ghidra shows (libc++ short strings are built from immediates)."""
    funcs = []
    for f in [f for d in decomp_dirs for f in glob.glob(os.path.join(d, '*.c'))]:
        text = open(f, errors='replace').read()
        for body in re.split(r'\n/\* (?=\S+  @ )', text):
            fr = set(re.findall(r'"([^"]{2,})"', body))
            for h in re.findall(r'0x([0-9a-f]{2,16})\b', body):
                h = ('0' + h) if len(h) % 2 else h
                fr.update(r.decode() for r in re.findall(rb'[\x20-\x7e]+', bytes.fromhex(h)[::-1]))
            funcs.append(fr)
    return funcs


def machine_code_fragments(so_path):
    """String pieces the compiler builds with mov/movk immediates (libc++ short strings), read
    straight from the machine code with llvm-objdump, so functions Ghidra failed on are covered."""
    if not shutil.which('llvm-objdump'):
        return set()
    mov = re.compile(r'^\s*[0-9a-f]+:\s+(mov|movk|movz)\s+([wx])(\d+), #(0x[0-9a-f]+|\d+)(?:, lsl #(\d+))?')
    regs, frags = {}, set()

    def flush(v, width):
        for r in re.findall(rb'[\x20-\x7e]+', v.to_bytes(8 if width == 'x' else 4, 'little')):
            frags.add(r.decode())
    od = subprocess.Popen(['llvm-objdump', '-d', '--no-show-raw-insn', '--section=.text', so_path],
                          stdout=subprocess.PIPE, text=True, errors='replace')
    for line in od.stdout:
        m = mov.match(line)
        if not m:
            continue
        op, w, n, imm, sh = m.groups()
        imm, sh = int(imm, 0), int(sh or 0)
        if op in ('mov', 'movz'):
            if n in regs:
                flush(*regs[n])
            regs[n] = [(imm << sh) & 0xffffffffffffffff, w]
        else:
            v = regs.get(n, [0, w])[0]
            regs[n] = [(v & ~(0xffff << sh)) | (imm << sh), w]
            flush(*regs[n])
    od.wait()
    return frags


def covered(key, frags):
    """True if the pieces cover every character of key. Single characters (Ghidra often emits
    one-byte stack stores) only count when pieces of 3+ characters already cover 60% of it."""
    long_cov = [False] * len(key)
    for x in (f for f in frags if len(f) >= 3):
        i = key.find(x)
        while i != -1:
            for j in range(i, i + len(x)):
                long_cov[j] = True
            i = key.find(x, i + 1)
    if sum(long_cov) < 0.6 * len(key):
        return False
    cov = [False] * len(key)
    for x in frags:
        i = key.find(x)
        while i != -1:
            for j in range(i, i + len(x)):
                cov[j] = True
            i = key.find(x, i + 1)
    return all(cov)


# Keys CTowerStatModifier::FromJSON (0x3dbe94) reads, in parse order (see towers-and-timing.md §4)
MODIFIER_KEYS = {'Cost', 'TargetRange', 'FireDelay', 'Cooldown', 'ProjectileLifetime', 'ProjectileCutOff',
                 'StatusDuration', 'StatusSpeedScale', 'WeaponTargetingArc', 'CashPerPop', 'Damage',
                 'MotionCurveLoops', 'FireCount', 'AbilityCooldown', 'PoppingPower', 'DoublePierceChance',
                 'AircraftSpeed', 'ProjectileSpeed', 'TargetMode', 'CanTargetCamo', 'CanPopAllBloons',
                 'PlacementRect', 'EnabledSubtasks', 'Display', 'BaseDisplay', 'ActiveWeapon'}


def audit_modifiers(files):
    out = ['', '## 6. Modifier keys the stat parser ignores', '']
    hits = collections.defaultdict(set)

    def fn(o, path, rel):
        m = o.get('Modifier')
        if isinstance(m, dict):
            for k in m:
                if k not in MODIFIER_KEYS:
                    hits[k].add(rel)
    for rel, d in files.items():
        walk(d, lambda o, p, rel=rel: fn(o, p, rel))
    out += [f'- `{k}` in ' + ', '.join(f'`{r}`' for r in sorted(v)) for k, v in sorted(hits.items())]
    return out


def task_types(o, acc):
    if isinstance(o, dict):
        if 'Type' in o:
            acc.add(o['Type'])
        for v in o.values():
            task_types(v, acc)
    elif isinstance(o, list):
        for v in o:
            task_types(v, acc)
    return acc


def task_at(w, path):
    o = w
    for i in path:
        ts = o.get('Tasks', []) if isinstance(o, dict) else []
        if i >= len(ts):
            return None
        o = ts[i]
    return o


def audit_upgrades(files):
    out = ['', '## 7. Upgrade edits that can never apply', '',
           'Selection matches no weapon that can be in that slot (default or swapped in by any upgrade).', '']
    weapons = {os.path.basename(r): d for r, d in files.items() if r.endswith('.weapon')}
    for rel, t in sorted(files.items()):
        if not rel.startswith('TowerDefinitions') or not rel.endswith('.tower'):
            continue
        name = os.path.basename(rel)[:-6]
        ups = files.get(os.path.join('UpgradeDefinitions', name + '.upgrades'))
        if not ups:
            continue
        by_name = {u.get('Name'): u for u in ups.get('Upgrades', [])}
        slots = collections.defaultdict(set)
        for i, w in enumerate(t.get('DefaultWeapons', [])):
            if w:
                slots[i].add(w)
        for u in by_name.values():
            for sl, w in ((u.get('TowerUpgrade') or {}).get('Weapons') or {}).items():
                if w:
                    slots[int(sl)].add(w)
        for pi, path in enumerate(t.get('Upgrades', [])):
            for ti, un in enumerate(path):
                u = by_name.get(un)
                if not u or u.get('IsAircraftUpgrade'):
                    continue
                own = {int(k): w for k, w in ((u.get('TowerUpgrade') or {}).get('Weapons') or {}).items() if w}
                x = u.get('WeaponUpgrade') or u.get('WeaponUpgrades')
                for wu in (x if isinstance(x, list) else [x] if x else []):
                    for sl in wu.get('SlotIndices', [wu['SlotIndex']] if 'SlotIndex' in wu else []):
                        cands = [own[sl]] if sl in own else [c for c in slots.get(sl, ()) if c in weapons]
                        cands = [c for c in cands if c in weapons]
                        for op in wu.get('TaskUpgrade', []):
                            if op.get('Operation') == 'SelectByType' and cands and \
                                    not any(op.get('Type') in task_types(weapons[c], set()) for c in cands):
                                out.append(f'- {name} path {pi + 1} tier {ti + 1} "{un}", slot {sl}: no `{op.get("Type")}` '
                                           f'in {", ".join(sorted(cands))}')
                            if op.get('Operation') == 'SelectByLocation' and cands and \
                                    not any(task_at(weapons[c], op.get('Location', [])) is not None for c in cands):
                                out.append(f'- {name} path {pi + 1} tier {ti + 1} "{un}", slot {sl}: '
                                           f'no task at {op.get("Location")}')
    return out


def audit_names(files, so):
    out = ['', '## 8. Names nothing defines', '']
    towers = {d.get('TypeName') or os.path.basename(r)[:-6] for r, d in files.items()
              if r.startswith('TowerDefinitions') and isinstance(d, dict)}
    bloons = {d['Type'] for r, d in files.items() if r.startswith('BloonDefinitions') and isinstance(d, dict) and 'Type' in d}
    statuses = set()
    for d in files.values():
        walk(d, lambda o, p: statuses.add(o['Status'])
             if o.get('Type') == 'StatusEffect' and isinstance(o.get('Status'), str) else None)
    bad = collections.defaultdict(set)

    def fn(o, p, rel):
        for sect in ('Include', 'Exclude'):
            f = o.get(sect)
            for k, vals in (f.items() if isinstance(f, dict) else ()):
                known = {'TowerType': towers, 'BloonType': bloons, 'StatusEffect': statuses}.get(k)
                for v in (vals if isinstance(vals, list) and known is not None else ()):
                    if isinstance(v, str) and v not in known:
                        bad[(k, v)].add(rel)
        for k in ('LockedTowers', 'RelatedTower', 'TowerType', 'PlacementTowerType', 'Bloon'):
            v = o.get(k)
            for x in (v if isinstance(v, list) else [v]):
                if isinstance(x, str) and x and x not in (bloons if k == 'Bloon' else towers):
                    bad[(k, x)].add(rel)
    for rel, d in files.items():
        if 'SKUCache' not in rel:
            walk(d, lambda o, p, rel=rel: fn(o, p, rel))
    for (k, v), rels in sorted(bad.items()):
        builtin = so is not None and (v.encode() + b'\0') in so
        if k == 'StatusEffect' and builtin:
            continue  # engine status (Camo, MoveOnCurve, ...) defined in code, not data
        out.append(f'- {k} `{v}` ({len(rels)} file(s), e.g. `{sorted(rels)[0]}`)'
                   + ('' if so is None else f'; in binary: {"yes" if builtin else "no"}'))
    return out


def main():
    root = sys.argv[1]
    so = open(sys.argv[2], 'rb').read() if len(sys.argv) > 2 else None
    decomp = sys.argv[3:] or None
    files, dups, broken = load_all(root)
    out = ['# Data audit', '']

    out += ['## 1. Weapon Type differs from filename', '']
    for rel, d in files.items():
        if rel.endswith('.weapon') and isinstance(d, dict):
            stem = os.path.basename(rel)[:-7]
            if d.get('Type') != stem:
                out.append(f'- `{rel}`: Type `{d.get("Type")}`')

    out += ['', '## 2. Duplicate keys (one value silently wins)', '']
    out += [f'- `{r}`: `{k}` = {v}' for r, k, v in dups]

    out += ['', '## 3. Empty or unparseable files', '']
    out += [f'- `{r}` ({n} bytes): {e}' for r, n, e in broken]

    out += ['', '## 4. Explosive projectiles (AreaOfEffect on hit) without ForcePersists', '']
    for rel, d in files.items():
        if not rel.endswith('.weapon'):
            continue
        hits = []

        def find(o, path):
            kids = [t.get('Type') for t in o.get('Tasks', []) if isinstance(t, dict)]
            if o.get('Type') == 'Projectile' and o.get('CollisionType') == 'Once' \
                    and not o.get('ForcePersists') and 'AreaOfEffect' in kids:
                hits.append(o.get('GraphicName') or o.get('SpriteFile') or '?')
        walk(d, find)
        if hits:
            out.append(f'- `{rel}`: ' + ', '.join(f'`{h}`' for h in hits))

    out += audit_modifiers(files) + audit_upgrades(files) + audit_names(files, so)

    if so is not None and decomp:
        out += ['', '## 5. Keys the binary never reads', '']
        keys = collections.defaultdict(set)
        for rel, d in files.items():
            if re.search(r'\.(weapon|tower|upgrades|bloon|mode)$|Specialty', rel):
                walk(d, lambda o, p, rel=rel: [keys[k].add(rel) for k in o])
        funcs = inline_fragments(decomp)
        mc = machine_code_fragments(sys.argv[2])
        if not mc:
            out.append('(llvm-objdump not found: checked against the Ghidra dump only)')
        for k in sorted(keys):
            if k.startswith('_') or k.encode() in so:
                continue
            if any(covered(k, [x for x in fr if x in k]) for fr in funcs):
                continue
            if covered(k, [x for x in mc if x in k]):
                continue
            fs = sorted(keys[k])
            out.append(f'- `{k}` ({len(fs)} file(s), e.g. `{fs[0]}`)')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
