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

Usage:
  python3 -I tools/audit_data.py <Assets/JSON dir> [libnative.so] [decompiled-all dir]
Prints a markdown report on stdout.
"""
import collections, glob, json, os, re, sys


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


def inline_fragments(decomp_dir):
    """Per-function sets of string pieces Ghidra shows (libc++ short strings are built from immediates)."""
    funcs = []
    for f in glob.glob(os.path.join(decomp_dir, '*.c')):
        text = open(f, errors='replace').read()
        for body in re.split(r'\n/\* (?=\S+  @ )', text):
            fr = set(re.findall(r'"([^"]{2,})"', body))
            for h in re.findall(r'0x([0-9a-f]{2,16})\b', body):
                h = ('0' + h) if len(h) % 2 else h
                fr.update(r.decode() for r in re.findall(rb'[\x20-\x7e]+', bytes.fromhex(h)[::-1]))
            funcs.append(fr)
    return funcs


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


def main():
    root = sys.argv[1]
    so = open(sys.argv[2], 'rb').read() if len(sys.argv) > 2 else None
    decomp = sys.argv[3] if len(sys.argv) > 3 else None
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

    if so is not None and decomp:
        out += ['', '## 5. Keys the binary never reads', '']
        keys = collections.defaultdict(set)
        for rel, d in files.items():
            if re.search(r'\.(weapon|tower|upgrades|bloon|mode)$|Specialty', rel):
                walk(d, lambda o, p, rel=rel: [keys[k].add(rel) for k in o])
        funcs = inline_fragments(decomp)
        for k in sorted(keys):
            if k.startswith('_') or k.encode() in so:
                continue
            if any(covered(k, [x for x in fr if x in k]) for fr in funcs):
                continue
            fs = sorted(keys[k])
            out.append(f'- `{k}` ({len(fs)} file(s), e.g. `{fs[0]}`)')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
