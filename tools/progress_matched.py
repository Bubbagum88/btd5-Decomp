#!/usr/bin/env python3
"""Byte-matching progress of both games: README section, charts and history (std only).

Counts what the sources in tools/match claim (`// MATCH addr sym`, `// NEAR addr sym`),
weighted by the sizes in symbols/*/functions.csv. It compiles nothing: match.py is what
proves a MATCH line, and pull requests only add lines that pass it.

Usage (from the repo root, through tools/progress.py):
  python3 -I tools/progress.py matched       rewrite progress/ and the README section
  python3 -I tools/progress.py backfill      rebuild progress/history.csv from git
  python3 -I tools/progress.py record LOG... refresh tools/match/startup-*.txt from the
        output of match.py (both games: every source, plus `--startup --list`)
"""
import bisect, collections, csv, datetime, json, os, re, subprocess
from html import escape

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = 'progress'
BEGIN, END = '<!-- matched:start -->', '<!-- matched:end -->'

# lo..hi is the game's own code (btd5/docs/matching.md, monkey-city/docs/matching.md "What is left");
# outside it is third-party code.
GAMES = {
    'btd5': dict(title='Bloons TD 5 (Android 4.8)', short='BTD5', src='tools/match/src',
                 sym='btd5/symbols/android-4.8', lo=0x3608b0, hi=0x8c10ec),
    'mc': dict(title='Bloons Monkey City (Android 1.13)', short='Monkey City', src='tools/match/mc',
               sym='monkey-city/symbols/android-1.13', lo=0x1d6650, hi=0xcd0000),
}
AREAS = {   # folder of tools/match/src -> what it holds
    'ability': 'Boss abilities', 'bloon': 'Bloons, rounds, paths', 'boss': 'Boss events',
    'coop': 'Co-op screens', 'event': 'Seasonal events, Odyssey', 'hud': 'In-battle interface',
    'loaders': 'Loaders and economy', 'map': 'Maps', 'menu': 'Menus and pop-ups',
    'net': 'Co-op networking', 'online': 'Online services', 'profile': 'Player profile',
    'proj': 'Projectiles, engine, app', 'quest': 'Daily quests', 'screen': 'Game and map screens',
    'shop': 'Shop and tower info', 'spawner': 'Bloon spawner', 'tower': 'Towers and weapons',
    'transition': 'Animation curves', '': 'Other sources',
}
NOT_STARTED = 'Not assigned to an area'
LINE = re.compile(r'^\s*//\s*(MATCH|NEAR)\s+(0x[0-9a-fA-F]+)\s+(\S+)')
LINE_ERE = r'^[[:space:]]*//[[:space:]]*(MATCH|NEAR)[[:space:]]+0x'


def path(*p):
    return os.path.join(ROOT, *p)


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True, text=True).stdout


def functions(g):
    with open(path(GAMES[g]['sym'], 'functions.csv')) as f:
        return {int(r['addr'], 16): int(r['size']) for r in csv.DictReader(f)}


def sources(g, rev=None):
    """[(tag, address, symbol, source path)] of the working tree, or of a commit."""
    src = GAMES[g]['src']
    out = []
    if rev:
        for line in git('grep', '-E', LINE_ERE, rev, '--', src).splitlines():
            _, file, text = line.split(':', 2)
            m = LINE.match(text)
            if m:
                out.append((m[1], int(m[2], 16), m[3], file))
        return out
    for d, _, fs in os.walk(path(src)):
        for f in sorted(fs):
            if f.endswith(('.cpp', '.c')):
                with open(os.path.join(d, f), errors='replace') as h:
                    for text in h:
                        m = LINE.match(text)
                        if m:
                            out.append((m[1], int(m[2], 16), m[3], os.path.relpath(os.path.join(d, f), ROOT)))
    return out


def startup_list(g, rev=None):
    """The start-up functions that startup.txt gives to files without a source."""
    name = GAMES[g]['src'] + '/startup.txt'
    if rev:
        text = git('show', '%s:%s' % (rev, name))
    else:
        with open(path(name)) as f:
            text = f.read()
    out = set()
    for line in text.splitlines():
        line = line.split('#', 1)[0]
        if line.strip() and line[0].isspace():
            out |= {int(x, 16) for x in line.split()}
    return out


def startup_parts(g):
    """[(address, address of the start-up function it belongs to)]"""
    p = path('tools/match/startup-%s.txt' % g)
    if not os.path.exists(p):
        return []
    with open(p) as f:
        return [tuple(int(x, 16) for x in line.split()) for line in f if line.startswith('0x')]


def count(g, F, rev=None):
    """(matched game addresses, start-up addresses, near addresses, source lines)"""
    lines = sources(g, rev)
    listed = startup_list(g, rev)
    match = {a for t, a, _, _ in lines if t == 'MATCH' and a in F}
    mains = {a for t, a, s, _ in lines if t == 'MATCH' and s.startswith('_GLOBAL__sub_I_') and a in F}
    mains |= listed & set(F)
    startup = mains | {p for p, owner in startup_parts(g) if owner in mains and p in F}
    near = {a for t, a, _, _ in lines if t == 'NEAR' and a in F} - match - startup
    return match - startup, startup, near, lines


def totals(g, F, match, startup, near):
    lo, hi = GAMES[g]['lo'], GAMES[g]['hi']
    inside = {a for a in F if lo <= a < hi}
    with open(path(GAMES[g]['sym'], 'library.csv')) as f:
        library = {int(r['addr'], 16) for r in csv.DictReader(f)} & set(F)
    match = match | (library & inside) - startup    # template copies that libfind.py rebuilt
    n = lambda s: dict(functions=len(s), bytes=sum(F[a] for a in s))
    rest = set(F) - inside
    return dict(total=n(inside), matched=n(match & inside), startup=n(startup & inside),
                near=n((near - match) & inside), third_party_total=n(rest),
                third_party_matched=n(rest & (library | match | startup))), (match | startup) & inside, inside


# --- areas -------------------------------------------------------------------------
def btd5_areas(F, done, inside, lines, startup):
    """The .text order is link order and a file begins at its start-up function, so every
    function belongs to one file. A file's area is the folder that matched most of it."""
    starts = sorted({a for _, a, s, _ in lines if s.startswith('_GLOBAL__sub_I_')} | startup_list('btd5'))
    file_of = lambda a: bisect.bisect_right(starts, a)
    votes = collections.defaultdict(collections.Counter)
    src = GAMES['btd5']['src'] + '/'
    for t, a, _, file in lines:
        folder = os.path.dirname(file[len(src):]).split('/')[0]
        if t == 'MATCH' and a in F and a not in startup and folder != 'startups':
            votes[file_of(a)][folder] += F[a]
    area_of = {k: AREAS.get(v.most_common(1)[0][0], v.most_common(1)[0][0]) for k, v in votes.items()}
    return group(F, done, inside, startup, lambda a: area_of.get(file_of(a), NOT_STARTED))


def mc_areas(F, done, inside, startup):
    """Monkey City's sources are one folder, so its areas are progress.py's class groups."""
    import progress
    sub = {f['addr']: f['sub'] for f in progress.load(path(GAMES['mc']['sym']))}
    rename = {'Third-party': 'Boost and std templates', 'Unattributed': 'Class not known yet'}
    return group(F, done, inside, startup, lambda a: rename.get(sub[a], sub[a]))


def group(F, done, inside, startup, key):
    areas = {}
    for a in inside - startup:
        r = areas.setdefault(key(a), dict(functions=0, bytes=0, matched_functions=0, matched_bytes=0))
        r['functions'] += 1
        r['bytes'] += F[a]
        if a in done:
            r['matched_functions'] += 1
            r['matched_bytes'] += F[a]
    return dict(sorted(areas.items(), key=lambda kv: -kv[1]['bytes']))


# --- history -----------------------------------------------------------------------
FIELDS = ['time', 'commit', 'game', 'matched_functions', 'matched_bytes', 'startup_functions',
          'startup_bytes', 'near_functions', 'total_functions', 'total_bytes']


def row(g, t, when, commit):
    return dict(time=when, commit=commit, game=g, matched_functions=t['matched']['functions'],
                matched_bytes=t['matched']['bytes'], startup_functions=t['startup']['functions'],
                startup_bytes=t['startup']['bytes'], near_functions=t['near']['functions'],
                total_functions=t['total']['functions'], total_bytes=t['total']['bytes'])


def read_history():
    p = path(OUT, 'history.csv')
    if not os.path.exists(p):
        return []
    with open(p) as f:
        return list(csv.DictReader(f))


def write_history(rows):
    with open(path(OUT, 'history.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, FIELDS, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def utc(iso):
    return datetime.datetime.fromisoformat(iso).astimezone(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%MZ')


def add_history(rows, new):
    """Append a row when a game's numbers differ from its last one."""
    for r in new:
        last = [x for x in rows if x['game'] == r['game']]
        if not last or any(str(last[-1][k]) != str(r[k]) for k in FIELDS[3:]):
            rows.append(r)
    return rows


def backfill(step_hours=1):
    """One row per game for the last commit of each hour since the first MATCH line."""
    F = {g: functions(g) for g in GAMES}
    log = [l.split() for l in git('log', '--first-parent', '--reverse', '--format=%H %cI', 'HEAD', '--',
                                  'tools/match').splitlines()]
    last = {}
    for h, iso in log:
        last[utc(iso)[:13]] = (h, utc(iso))
    rows = []
    for h, when in last.values():
        new = []
        for g in GAMES:
            match, startup, near, lines = count(g, F[g], h)
            if lines:
                new.append(row(g, totals(g, F[g], match, startup, near)[0], when, h[:9]))
        add_history(rows, new)
    os.makedirs(path(OUT), exist_ok=True)
    write_history(rows)
    print('%d rows' % len(rows))


# --- drawing -----------------------------------------------------------------------
STYLE = '''<style>
 text{font-family:system-ui,-apple-system,Segoe UI,Helvetica,Arial,sans-serif;fill:#52514e;font-size:12px}
 .bg{fill:#fcfcfb;stroke:#e4e3df}.h{fill:#0b0b0b;font-size:15px;font-weight:600}.big{fill:#0b0b0b;font-size:26px;font-weight:700}
 .n{fill:#0b0b0b}.track{fill:#e9e8e4}.grid{stroke:#e4e3df;stroke-width:1}
 .m{fill:#2a78d6}.s{fill:#1baf7a}.r{fill:#eda100}.l1{stroke:#2a78d6}.l2{stroke:#1baf7a}
 @media (prefers-color-scheme:dark){text{fill:#c3c2b7}.bg{fill:#1a1a19;stroke:#33332f}.h,.big,.n{fill:#fff}
  .track{fill:#33332f}.grid{stroke:#33332f}.m{fill:#3987e5}.s{fill:#199e70}.r{fill:#c98500}.l1{stroke:#3987e5}.l2{stroke:#199e70}}
</style>'''
W = 860


def text(x, y, s, cls='', anchor='start'):
    return '<text x="%g" y="%g" class="%s" text-anchor="%s">%s</text>' % (x, y, cls, anchor, escape(s))


def bar(x, y, w, h, parts, total, tip=''):
    """A track with segments from the left, 2px apart; parts = [(bytes, class)]."""
    out = ['<g><title>%s</title><rect x="%g" y="%g" width="%g" height="%g" rx="3" class="track"/>' % (escape(tip), x, y, w, h)]
    at = x
    for v, cls in parts:
        pw = w * v / total if total else 0
        if pw >= 1:
            out.append('<rect x="%.1f" y="%g" width="%.1f" height="%g" rx="2" class="%s"/>' % (at, y, max(1, pw - 2), h, cls))
            at += pw
    return ''.join(out) + '</g>'


def pct(a, b):
    return '%.1f%%' % (100 * a / b) if b else '0%'


def mb(n):
    return '%.2f MB' % (n / 1e6) if n >= 1e6 else '%.0f KB' % (n / 1e3)


def done_of(t):
    return (t['matched']['functions'] + t['startup']['functions'], t['matched']['bytes'] + t['startup']['bytes'])


def svg(width, height, body):
    return ('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" role="img">\n%s\n'
            '<rect x="0.5" y="0.5" width="%g" height="%g" rx="8" class="bg"/>\n%s\n</svg>\n'
            % (width, height, width, height, STYLE, width - 1, height - 1, '\n'.join(body)))


def chart(g, t, areas):
    n, b = done_of(t)
    tb, tn = t['total']['bytes'], t['total']['functions']
    o = [text(20, 30, GAMES[g]['title'], 'h'), text(W - 20, 34, pct(b, tb), 'big', 'end'),
         bar(20, 46, W - 40, 20, [(t['matched']['bytes'], 'm'), (t['startup']['bytes'], 's'), (t['near']['bytes'], 'r')], tb),
         text(20, 85, '{:,} of {:,} functions and {} of {} match byte for byte'.format(n, tn, mb(b), mb(tb)), 'n')]
    x = 20
    for cls, label in (('m', 'Matched ' + pct(t['matched']['bytes'], tb)),
                       ('s', 'Start-up code (mostly name lists) ' + pct(t['startup']['bytes'], tb)),
                       ('r', 'Close, not exact: {:,} functions, {}'.format(t['near']['functions'], pct(t['near']['bytes'], tb))),
                       ('track', 'Left')):
        o.append('<rect x="%g" y="97" width="10" height="10" rx="2" class="%s"/>' % (x, cls))
        o.append(text(x + 15, 106, label))
        x += 35 + 6.2 * len(label)
    o.append(text(20, 132, 'By area (start-up code not included)'))
    o.append(text(W - 20, 132, 'matched functions', '', 'end'))
    y = 142
    for name, r in areas.items():
        o.append(text(20, y + 11, name, 'n'))
        o.append(bar(205, y + 1, 440, 12, [(r['matched_bytes'], 'm')], r['bytes'],
                     '%s: %s of %s' % (name, mb(r['matched_bytes']), mb(r['bytes']))))
        o.append(text(702, y + 11, pct(r['matched_bytes'], r['bytes']), 'n', 'end'))
        o.append(text(W - 20, y + 11, '{:,} / {:,}'.format(r['matched_functions'], r['functions']), '', 'end'))
        y += 21
    return svg(W, y + 10, o)


def trend(rows):
    H, L, R, T, B = 260, 52, 130, 46, 30
    when = lambda r: datetime.datetime.strptime(r['time'], '%Y-%m-%dT%H:%MZ')
    share = lambda r: (int(r['matched_bytes']) + int(r['startup_bytes'])) / int(r['total_bytes'])
    times = [when(r) for r in rows]
    t0, t1 = min(times), max(times)
    span = (t1 - t0).total_seconds() or 1
    top = 1.0
    X = lambda t: L + (W - L - R) * (t - t0).total_seconds() / span
    Y = lambda v: T + (H - T - B) * (1 - v / top)
    o = [text(20, 28, 'Code bytes matched over time (start-up code included)', 'h')]
    for i in range(5):
        v = top * i / 4
        o.append('<line x1="%g" x2="%g" y1="%.1f" y2="%.1f" class="grid"/>' % (L, W - R, Y(v), Y(v)))
        o.append(text(L - 6, Y(v) + 4, '%g%%' % round(v * 100, 1), '', 'end'))
    ends = []
    for g, cls in (('btd5', 'l1'), ('mc', 'l2')):
        rs = [r for r in rows if r['game'] == g]
        if not rs:
            continue
        pts = ' '.join('%.1f,%.1f' % (X(when(r)), Y(share(r))) for r in rs)
        pts += ' %.1f,%.1f' % (X(t1), Y(share(rs[-1])))
        o.append('<polyline points="%s" fill="none" stroke-width="2" stroke-linejoin="round" class="%s"/>' % (pts, cls))
        ends.append([Y(share(rs[-1])) + 4, '%s %s' % (GAMES[g]['short'], '%.1f%%' % (100 * share(rs[-1])))])
    ends.sort()
    for i in range(1, len(ends)):
        ends[i][0] = max(ends[i][0], ends[i - 1][0] + 15)
    o += [text(W - R + 8, y, s, 'n') for y, s in ends]
    o.append(text(L, H - 10, t0.strftime('%Y-%m-%d %H:%M UTC')))
    o.append(text(W - R, H - 10, t1.strftime('%Y-%m-%d %H:%M UTC'), '', 'end'))
    return svg(W, H, o)


def readme(data, when):
    o = [BEGIN, '## Byte-matching progress', '',
         'Code that compiles to the same bytes as the original game. Written by `python3 -I tools/progress.py matched`'
         ' (last change %s); history in [`%s/history.csv`](%s/history.csv).' % (when, OUT, OUT), '',
         '| Game | Bytes matched | Functions matched | Without start-up code | Close, not exact | Third-party code rebuilt |',
         '|---|---|---|---|---|---|']
    for g, d in data.items():
        t = d['totals']
        n, b = done_of(t)
        o.append('| %s | **%s** (%s of %s) | {:,} of {:,} | %s | {:,} | %s |'.format(
            n, t['total']['functions'], t['near']['functions']) % (
            GAMES[g]['title'], pct(b, t['total']['bytes']), mb(b), mb(t['total']['bytes']),
            pct(t['matched']['bytes'], t['total']['bytes'] - t['startup']['bytes']),
            pct(t['third_party_matched']['bytes'], t['third_party_total']['bytes'])))
    o.append('')
    for g, d in data.items():
        o += ['![%s progress by area](%s/%s.svg)' % (GAMES[g]['title'], OUT, g), '']
    o += ['![Matched code over time](%s/trend.svg)' % OUT, '', END]
    return '\n'.join(o)


def report():
    os.makedirs(path(OUT), exist_ok=True)
    data, new = {}, []
    head = git('rev-parse', '--short=9', 'HEAD').strip()
    when = utc(git('log', '-1', '--format=%cI').strip())
    for g in GAMES:
        F = functions(g)
        match, startup, near, lines = count(g, F)
        t, done, inside = totals(g, F, match, startup, near)
        areas = (btd5_areas(F, done, inside, lines, startup) if g == 'btd5'
                 else mc_areas(F, done, inside, startup))
        data[g] = dict(totals=t, areas=areas)
        new.append(row(g, t, when, head))
        with open(path(OUT, g + '.svg'), 'w') as f:
            f.write(chart(g, t, areas))
        n, b = done_of(t)
        print('%-11s %s  %d of %d functions, %d of %d bytes, %d near' % (
            GAMES[g]['short'], pct(b, t['total']['bytes']), n, t['total']['functions'], b, t['total']['bytes'],
            t['near']['functions']))
    rows = add_history(read_history(), new)
    write_history(rows)
    with open(path(OUT, 'trend.svg'), 'w') as f:
        f.write(trend(rows))
    with open(path(OUT, 'matched.json'), 'w') as f:
        json.dump(data, f, indent=1)
        f.write('\n')
    with open(path('README.md')) as f:
        doc = f.read()
    section = readme(data, max(r['time'] for r in rows)[:10])
    if BEGIN in doc:
        doc = doc[:doc.index(BEGIN)] + section + doc[doc.index(END) + len(END):]
    else:
        at = doc.index('\n## ')
        doc = doc[:at] + '\n' + section + '\n' + doc[at:]
    with open(path('README.md'), 'w') as f:
        f.write(doc)


# --- start-up parts ----------------------------------------------------------------
def record(logs):
    """match.py prints a function that it checked as `MATCH addr ...` (or `START addr size`).
    Those that no source line or startup.txt names are the parts of start-up functions."""
    for g in GAMES:
        F = functions(g)
        lines = sources(g)
        named = {a for t, a, _, _ in lines if t == 'MATCH'} | startup_list(g)
        mains = sorted({a for t, a, s, _ in lines if t == 'MATCH' and s.startswith('_GLOBAL__sub_I_')}
                       | startup_list(g))
        parts = dict(startup_parts(g))
        for log in logs:
            with open(log, errors='replace') as f:
                for line in f:
                    m = re.match(r'(MATCH|START) +(0x[0-9a-f]+)', line)
                    if not m:
                        continue
                    a = int(m[2], 16)
                    i = bisect.bisect_right(mains, a)
                    # the destructors stand right before their start-up function; BTD5 and
                    # Monkey City addresses overlap, so only take a log's own game
                    if a in F and a not in named and i < len(mains) and mains[i] - a < 0x10000 and \
                            ('%s.log' % g in os.path.basename(log) or os.path.basename(os.path.dirname(log)) == g):
                        parts[a] = mains[i]
        with open(path('tools/match/startup-%s.txt' % g), 'w') as f:
            f.write('# Parts of start-up functions that match.py checks but no MATCH line or startup.txt names:\n'
                    '# "part start-up-function". A part counts while its start-up function does.\n'
                    '# Written by tools/progress.py record from match.py output.\n'
                    + ''.join('0x%x 0x%x\n' % kv for kv in sorted(parts.items())))
        print(g, len(parts), 'parts')


def main(cmd, args):
    if cmd == 'matched':
        report()
    elif cmd == 'backfill':
        backfill()
    else:
        record(args)
