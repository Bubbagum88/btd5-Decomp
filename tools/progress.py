"""Render decomp progress: badges + a squarified treemap (SVG), like decomp.dev.

Reads symbols/<build>/functions.csv (+ optional symbols/<build>/manual.csv with
columns addr,name,level where level is 'named', 'documented', 'ported' or 'decompiled';
'ported' counts as documented).
Writes <game>/docs/progress/{progress.svg,badge-*.svg,progress.json}.

Levels, per function, weighted by code size:
  decompiled  source in tools/match compiles to the same bytes (level=decompiled)  1.00
  documented  behaviour written up in <game>/docs/mechanics (manual.csv level=documented) 0.80
  named       real name known: __PRETTY_FUNCTION__ string, ctor/dtor rule, CObserver<E> handler,
              or manual.csv level=named                                         0.60
  located     placed in a class via vtable slot (Class::vfN)                  0.25
  unknown     only start/size known                                           0.00
Third-party code (std, boost, json_spirit, libc++abi, ..., and every function in the
optional library.csv) is out of scope, shown grey.

Usage: python3 -I tools/progress.py btd5/symbols/android-4.8 btd5/docs/progress

Byte matching (what tools/match has proven, README charts): see tools/progress_matched.py
       python3 -I tools/progress.py matched | backfill | record LOG...
"""
import glob
import bisect, csv, json, os, re, sys
from html import escape

WEIGHT = {'decompiled': 1.0, 'documented': 0.8, 'named': 0.6, 'located': 0.25, 'unknown': 0.0}

SUBSYSTEMS = [  # (label, regex on class name), first match wins
    ('Third-party', r'^(std|boost|json_spirit|__cxxabiv1|__gnu_cxx|__cxx|google|Json|tinyxml|png|zlib|curl|ssl|crypto|asio|fmt|rapidjson|lua|Lua)\b|^(std|boost)::|^TiXml|^sha1|^SHA|^MD5|^md5|^Crc|^ogg|^vorbis|^Ogg|^Vorbis|^FT_|^hb_|^utf8|^Botan'),
    ('Unattributed', r'^\(unattributed\)$'),
    ('Co-op & network', r'Coop|Network|Opponent|Ally|Connection|NetMgr|Transport|KIWI|Socket|Matchmak|Lobby|Realtime|Packet|PubSub'),
    ('Towers & weapons', r'Tower|Weapon|Projectile|Upgrade|Specialt|Speciality|Lab|Sentry|Aircraft|Monkey(?!Money|City|Team)|Dart|Bomb|Tack|Ice|Glue|Sniper|Sub|Bucc|Ace|Heli|Mortar|Dartling|Wizard|Apprentice|Ninja|Engineer|Chipper|Spike|Village|Farm|Agent|Attack|Task|Turret|Orbit|Beam'),
    ('Bloons & rounds', r'Bloon(?!s(TD5|Base))|Wave|Round|Boss|MOAB|BFB|ZOMG|DDT|Ceramic|Regrow|Camo|StatusEffect|Spawn'),
    ('Game core', r'BloonsTD5Game|GameSystem|InGame|Game(?!Center)|Map|Path|Level|Track|Mask|Rule|Mode|Factory|Manager|Odyssey|Mastery|Sandbox|Challenge|Mission|Freeplay'),
    ('UI & screens', r'Screen|Popup|Button|HUD|Hud|Panel|Menu|Slider|Widget|UI|Dialog|Label|Text|Icon|Scroll|Tab|Overlay|Tutorial|Almanac|Store|Shop'),
    ('Profile, events & economy', r'Profile|Leaderboard|Quest|Reward|IAP|Purchase|SKU|Currency|Money|Token|Event|Daily|Bloonvasion|Crucible|MixNMatch|Collect|News|Social|Achievement|Unlock|Cloud|Save'),
    ('Engine (NewFramework)', r'.'),
]
SUB_RE = [(n, re.compile(p)) for n, p in SUBSYSTEMS]


def class_of(name, source):
    if not name:
        return None
    q = name.split('(')[0] if source == 'pretty_function' else name
    if source == 'pretty_function':  # drop return type: last top-level space
        depth, cut = 0, 0
        for i, ch in enumerate(q):
            if ch == '<': depth += 1
            elif ch == '>': depth -= 1
            elif ch == ' ' and depth == 0: cut = i + 1
        q = q[cut:]
    parts, depth, cur, i = [], 0, '', 0
    while i < len(q):
        c = q[i]
        if c == '<': depth += 1
        elif c == '>': depth -= 1
        if depth == 0 and q[i:i + 2] == '::':
            parts.append(cur); cur = ''; i += 2; continue
        cur += c; i += 1
    parts.append(cur)
    if len(parts) < 2:
        return None
    ns = parts[:-1]
    if ns[0] in ('std', 'boost') or ns[0].startswith('std') or ns[0].startswith('__'):
        return ns[0]
    return re.sub(r'<.*', '', ns[-1]) or ns[0]


def subsystem(cls):
    for n, r in SUB_RE:
        if r.search(cls):
            return n


def manual_files(build_dir):
    """The hand names: manual/<area>.csv, then manual.csv."""
    files = sorted(glob.glob(os.path.join(build_dir, 'manual', '*.csv')))
    single = os.path.join(build_dir, 'manual.csv')
    return files + ([single] if os.path.exists(single) else [])


def load(build_dir):
    rows = list(csv.DictReader(open(os.path.join(build_dir, 'functions.csv'))))
    manual = {}
    for mp in manual_files(build_dir):
        for r in csv.DictReader(open(mp)):
            manual[int(r['addr'], 16)] = r
    library = set()                  # tools/match/libfind.py: identified third-party functions
    lp = os.path.join(build_dir, 'library.csv')
    if os.path.exists(lp):
        library = {int(r['addr'], 16) for r in csv.DictReader(open(lp))}
    funcs = []
    for r in rows:
        a, size, name, src = int(r['addr'], 16), int(r['size']), r['name'], r['source']
        lvl = {'pretty_function': 'named', 'ctor_dtor': 'named', 'observer': 'named', 'vtable': 'located'}.get(src, 'unknown')
        if a in manual:
            name, src = manual[a]['name'], 'manual'
            lvl = manual[a].get('level')
            lvl = 'documented' if lvl == 'ported' else lvl  # ported = documented and reimplemented in the sim
            lvl = lvl if lvl in ('decompiled', 'documented') else 'named'
        funcs.append(dict(addr=a, size=size, name=name, src=src, level=lvl,
                          cls=class_of(name, 'pretty_function' if src == 'pretty_function' else 'plain')))
    funcs.sort(key=lambda f: f['addr'])
    # functions of one class are usually contiguous in .text (same compilation unit):
    # attribute an unknown function to the class of the nearest named neighbour before it.
    # Only within a short distance: a long unnamed run is probably another
    # compilation unit, so it stays unattributed rather than inflating one class.
    MAX_GAP = 0x2000
    last, last_end = None, -1
    for f in funcs:
        if f['cls']:
            last, last_end = f['cls'], f['addr'] + f['size']
        elif last and f['addr'] - last_end <= MAX_GAP:
            f['cls'] = last
            last_end = f['addr'] + f['size']
        else:
            f['cls'] = '(unattributed)'
    for f in funcs:
        f['sub'] = 'Third-party' if f['addr'] in library else subsystem(f['cls'])
    return funcs


# --- squarified treemap ---------------------------------------------------------
def squarify(items, x, y, w, h):
    """items: list of (value, payload) sorted desc. Returns list of (payload, x, y, w, h)."""
    out, items = [], [i for i in items if i[0] > 0]
    total = sum(v for v, _ in items)
    if not items or w <= 0 or h <= 0:
        return out
    scale = w * h / total
    rest = [(v * scale, p) for v, p in items]

    def worst(row, side):
        s = sum(r for r, _ in row)
        return max(max(side * side * r / (s * s), (s * s) / (side * side * r)) for r, _ in row)

    while rest:
        side = min(w, h)
        row = [rest.pop(0)]
        while rest and worst(row + [rest[0]], side) <= worst(row, side):
            row.append(rest.pop(0))
        s = sum(r for r, _ in row)
        if w >= h:  # lay row vertically on the left
            cw = s / h; cy = y
            for r, p in row:
                ch = r / cw; out.append((p, x, cy, cw, ch)); cy += ch
            x += cw; w -= cw
        else:
            rh = s / w; cx = x
            for r, p in row:
                cw = r / rh; out.append((p, cx, y, cw, rh)); cx += cw
            y += rh; h -= rh
    return out


def colour(score, oos=False):
    if oos:
        return '#3b4048'
    # red -> amber -> green, like decomp.dev
    stops = [(0.0, (0x8b, 0x2b, 0x2b)), (0.25, (0xb0, 0x6a, 0x1c)), (0.5, (0xb8, 0x9b, 0x1f)), (1.0, (0x2e, 0xa0, 0x43))]
    for (a, ca), (b, cb) in zip(stops, stops[1:]):
        if score <= b:
            t = (score - a) / (b - a) if b > a else 0
            return '#%02x%02x%02x' % tuple(int(ca[i] + (cb[i] - ca[i]) * t) for i in range(3))
    return '#2ea043'


def score_of(fs):
    tot = sum(f['size'] for f in fs)
    return sum(f['size'] * WEIGHT[f['level']] for f in fs) / tot if tot else 0


def badge(label, value, col):
    lw, vw = 7 * len(label) + 12, 7 * len(value) + 12
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{lw + vw}" height="20" role="img" aria-label="{escape(label)}: {escape(value)}">'
            f'<rect width="{lw}" height="20" fill="#555"/><rect x="{lw}" width="{vw}" height="20" fill="{col}"/>'
            f'<g fill="#fff" font-family="Verdana,DejaVu Sans,sans-serif" font-size="11">'
            f'<text x="{lw / 2}" y="14" text-anchor="middle">{escape(label)}</text>'
            f'<text x="{lw + vw / 2}" y="14" text-anchor="middle">{escape(value)}</text></g></svg>')


def main():
    if sys.argv[1:2] and sys.argv[1] in ('matched', 'backfill', 'record'):
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # python3 -I leaves it out
        import progress_matched
        return progress_matched.main(sys.argv[1], sys.argv[2:])
    build_dir, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    funcs = load(build_dir)
    build = os.path.basename(os.path.normpath(build_dir))
    scope = [f for f in funcs if f['sub'] != 'Third-party']
    tot_b = sum(f['size'] for f in scope)
    lvl_b = {l: sum(f['size'] for f in scope if f['level'] == l) for l in WEIGHT}
    lvl_n = {l: sum(1 for f in scope if f['level'] == l) for l in WEIGHT}
    total_score = score_of(scope)
    named_pct = (lvl_b['named'] + lvl_b['documented'] + lvl_b['decompiled']) / tot_b
    documented_pct = (lvl_b['documented'] + lvl_b['decompiled']) / tot_b
    decomp_pct = lvl_b['decompiled'] / tot_b
    nfun = lvl_n['named'] + lvl_n['documented'] + lvl_n['decompiled']
    ndoc = lvl_n['documented'] + lvl_n['decompiled']

    stats = dict(build=build, functions_in_scope=len(scope), code_bytes_in_scope=tot_b,
                 score=round(total_score, 4), named_code=round(named_pct, 4),
                 documented_code=round(documented_pct, 4), documented_functions=ndoc,
                 decompiled_code=round(decomp_pct, 4),
                 by_level={l: dict(functions=lvl_n[l], bytes=lvl_b[l]) for l in WEIGHT},
                 third_party=dict(functions=len(funcs) - len(scope),
                                  bytes=sum(f['size'] for f in funcs) - tot_b))
    json.dump(stats, open(os.path.join(out, 'progress.json'), 'w'), indent=2)

    open(os.path.join(out, 'badge-total.svg'), 'w').write(badge('total', f'{total_score * 100:.2f}%', colour(total_score)))
    open(os.path.join(out, 'badge-named.svg'), 'w').write(badge('named code', f'{named_pct * 100:.2f}%', colour(named_pct)))
    open(os.path.join(out, 'badge-decompiled.svg'), 'w').write(badge('decompiled', f'{decomp_pct * 100:.2f}%', colour(decomp_pct)))
    open(os.path.join(out, 'badge-documented.svg'), 'w').write(badge('documented', f'{ndoc} functions', colour(min(1, documented_pct * 20))))
    open(os.path.join(out, 'badge-functions.svg'), 'w').write(badge('functions named', f'{nfun}/{len(scope)}', colour(nfun / len(scope))))

    # --- treemap -------------------------------------------------------------
    W, H, HEAD, PAD, LAB = 1000, 640, 34, 2, 14
    groups = {}
    for f in funcs:
        groups.setdefault(f['sub'], {}).setdefault(f['cls'], []).append(f)
    order = sorted(groups.items(), key=lambda kv: -sum(f['size'] for c in kv[1].values() for f in c))
    svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H + HEAD}" viewBox="0 0 {W} {H + HEAD}" font-family="Verdana,DejaVu Sans,sans-serif">',
           f'<rect width="{W}" height="{H + HEAD}" fill="#1b1f24"/>',
           f'<text x="10" y="22" fill="#e6edf3" font-size="14">BTD5 {escape(build)}: {total_score * 100:.2f}% total, '
           f'{named_pct * 100:.2f}% named code, {ndoc} functions documented, {nfun}/{len(scope)} named</text>',
           f'<rect x="0" y="{HEAD - 4}" width="{W * total_score:.1f}" height="3" fill="#2ea043"/>']
    outer = squarify([(sum(f['size'] for c in cl.values() for f in c), (sub, cl)) for sub, cl in order], 0, HEAD, W, H)
    for (sub, cl), x, y, w, h in outer:
        oos = sub == 'Third-party'
        allf = [f for c in cl.values() for f in c]
        s = score_of(allf)
        svg.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" fill="#11151a" stroke="#1b1f24"/>')
        title = f'{sub}' + ('' if oos else f' {s * 100:.1f}%')
        if w > 60:
            svg.append(f'<text x="{x + 4:.1f}" y="{y + 11:.1f}" fill="#e6edf3" font-size="10" font-weight="bold">{escape(title)}</text>')
        top = sorted(cl.items(), key=lambda kv: -sum(f['size'] for f in kv[1]))
        keep, rest = top[:60], top[60:]
        items = [(sum(f['size'] for f in fs), (c, fs)) for c, fs in keep]
        if rest:
            items.append((sum(f['size'] for _, fs in rest for f in fs), (f'{len(rest)} more classes', [f for _, fs in rest for f in fs])))
        for (c, fs), ix, iy, iw, ih in squarify(items, x + PAD, y + LAB, w - 2 * PAD, h - LAB - PAD):
            sc = score_of(fs)
            n_named = sum(1 for f in fs if f['level'] in ('named', 'documented', 'decompiled'))
            tip = f'{c}: {sum(f["size"] for f in fs)} bytes, {len(fs)} functions, {n_named} named, score {sc * 100:.1f}%'
            svg.append(f'<rect x="{ix:.1f}" y="{iy:.1f}" width="{iw:.1f}" height="{ih:.1f}" fill="{colour(sc, oos)}" '
                       f'stroke="#1b1f24" stroke-width="1"><title>{escape(tip)}</title></rect>')
            if iw > 46 and ih > 13:
                label = c if len(c) * 6 < iw - 6 else c[:max(1, int((iw - 10) / 6))] + '…'
                svg.append(f'<text x="{ix + 3:.1f}" y="{iy + 11:.1f}" fill="#f0f6fc" font-size="9">{escape(label)}</text>')
    svg.append('</svg>')
    open(os.path.join(out, 'progress.svg'), 'w').write('\n'.join(svg))
    print(json.dumps(stats, indent=2))


if __name__ == '__main__':
    main()
