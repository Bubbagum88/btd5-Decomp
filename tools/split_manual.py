#!/usr/bin/env python3
"""Move the lines of btd5/symbols/android-4.8/manual.csv into manual/<area>.csv.

The area is the folder of tools/match/src whose sources have a MATCH, NEAR or SYM line for the address, else "other".
The hand names are split like this so that pull requests from different areas do not conflict.

Run it from anywhere after adding lines to a manual.csv (a script may still write one), or in a merge that left a
manual.csv behind: then only the lines your branch added or changed are moved.
"""
import collections
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD = 'btd5/symbols/android-4.8'
HEADER = 'addr,name,level'


def git(*args):
    r = subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else ''


def rows(text):
    return [line for line in text.splitlines() if line.strip() and line != HEADER and not line.startswith(('<<<<<<<', '=======', '>>>>>>>'))]


def areas():
    out = {}
    src = os.path.join(ROOT, 'tools/match/src')
    for f in sorted(glob.glob(os.path.join(src, '**/*.cpp'), recursive=True)):
        area = os.path.relpath(f, src).split(os.sep)[0]
        area = 'other' if area.endswith('.cpp') else area
        for a in re.findall(r'^// (?:MATCH|NEAR|SYM)\s+0x([0-9a-fA-F]+) ', open(f, errors='replace').read(), re.M):
            out.setdefault(int(a, 16), area)
    return out


def main():
    single = os.path.join(ROOT, BUILD, 'manual.csv')
    folder = os.path.join(ROOT, BUILD, 'manual')
    if not os.path.exists(single):
        print('no manual.csv, nothing to move')
        return
    base = git('merge-base', 'HEAD', 'origin/main').strip()
    old = set(rows(git('show', base + ':' + BUILD + '/manual.csv'))) if base else set()
    new = [line for line in rows(open(single).read()) if line not in old]
    os.makedirs(folder, exist_ok=True)
    files = {os.path.basename(f)[:-4]: rows(open(f).read()) for f in glob.glob(os.path.join(folder, '*.csv'))}
    at = {int(line.split(',')[0], 16): (name, i) for name, lines in files.items() for i, line in enumerate(lines)}
    area = areas()
    changed = set()
    count = collections.Counter()
    for line in new:
        a = int(line.split(',')[0], 16)
        if a in at:
            name, i = at[a]
            if files[name][i] == line:
                continue
            files[name][i] = line
        else:
            name = area.get(a, 'other')
            files.setdefault(name, []).append(line)
            at[a] = (name, len(files[name]) - 1)
        changed.add(name)
        count[name] += 1
    for name in changed:
        with open(os.path.join(folder, name + '.csv'), 'w') as f:
            f.write('\n'.join([HEADER] + files[name]) + '\n')
    os.remove(single)
    print('moved', sum(count.values()), 'lines:', dict(count))


if __name__ == '__main__':
    sys.exit(main())
