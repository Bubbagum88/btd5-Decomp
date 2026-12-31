#!/usr/bin/env python3
"""propagate.py [--game btd5|mc] [sources]: find the addresses of the templates and small functions a source emits.

A function that matches names, by its calls, the address of everything it calls. When a called function is in
our object too, has the size that functions.csv gives, and its code and references are the same, its
`// MATCH` line is added to the source. This repeats until nothing new turns up. Nothing is guessed: the address comes
from the call, so two copies of the same code can't be mixed up.

-v also prints calls that contradict a line another file has (two symbols for one address, or two
addresses for one symbol): usually a const and a non-const version of a template, or a wrong type.
Run match.py on everything afterwards.
"""
import argparse
import csv
import glob
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

import match


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--game', choices=sorted(match.GAMES), default='btd5')
    ap.add_argument('-n', action='store_true', help='print only, change nothing')
    ap.add_argument('--branches', action='store_true', help='also leave out what any fetched branch already has')
    ap.add_argument('-v', action='store_true')
    ap.add_argument('srcs', nargs='*')
    a = ap.parse_args()
    g = match.GAMES[a.game]
    match.MAC_BUILT = a.game == 'mc'
    cc = os.environ.get(*g['cc']).replace('{NDK}', match.NDK).replace('{R25}', match.R25)
    flags = match.read_flags(g['flags'])
    img = match.Image(os.environ.get(*g['so']))
    srcdir = os.path.join(match.HERE, g['src'])
    every = sorted(f for p in ('*.cpp', '**/*.cpp') for f in glob.glob(os.path.join(srcdir, p), recursive=True))
    sizes = {int(r['addr'], 16): int(r['size'])
             for r in csv.DictReader(open(os.path.join(match.HERE, g['functions'])))}
    at, where = {}, {}
    for f in set(every):
        for addr, sym in re.findall(r'^// (?:MATCH|NEAR|SYM)\s+(0x\w+) (\S+)', open(f).read(), re.M):
            at.setdefault(int(addr, 16), sym)
            where.setdefault(sym, int(addr, 16))

    if a.branches:
        # what other branches have already: `git fetch` first
        git = lambda *x: subprocess.run(['git', '-C', match.HERE] + list(x), capture_output=True, text=True).stdout
        for b in git('for-each-ref', '--format=%(refname)', 'refs/remotes').split():
            for addr, sym in re.findall(r'^// (?:MATCH|NEAR|SYM)\s+(0x\w+) (\S+)',
                                        git('grep', '-hE', '^// (MATCH|NEAR|SYM) ', b, '--', g['src']), re.M):
                at.setdefault(int(addr, 16), sym)
                where.setdefault(sym, int(addr, 16))

    def build(f):
        obj = os.path.join(match.tempfile.gettempdir(), 'prop_%d_%s.o' % (os.getpid(), os.path.basename(f)))
        try:
            match.compile_src(cc, flags, f, obj, img)
        except SystemExit as e:
            print(e)
            return f, None
        o = match.Elf(obj)
        os.remove(obj)
        return f, o

    total = [0, 0]
    with ThreadPoolExecutor(4) as pool:
        for f, obj in pool.map(build, a.srcs or list(dict.fromkeys(every))):
            if obj is None:
                continue
            text = open(f).read()
            todo = [(int(x, 16), n) for x, n in re.findall(r'^// MATCH (0x\w+) (\S+)', text, re.M)]
            size = {s['name']: s['size'] for s in obj.symbols() if s['type'] == 2 and s['shndx']}
            seen, new = {n for _, n in todo}, []
            while todo:
                addr, sym = todo.pop()
                bad, n, refs, errs = match.compare(obj, img, addr, sym)
                if bad or isinstance(n, str) or errs:
                    continue
                for name, tgt in refs:
                    if name in seen or not isinstance(tgt, int) or name not in size:
                        continue
                    seen.add(name)
                    if tgt in at or name in where:
                        if a.v and at.get(tgt) != name:
                            print('conflict  %#x %s\n          here %s, there %#x' % (
                                tgt, at.get(tgt), name, where.get(name, 0)))
                        continue
                    bad, n, _, errs = match.compare(obj, img, tgt, name)
                    if sizes.get(tgt) != n or bad or errs:
                        if a.v:
                            print('differs   %#x %s' % (tgt, name))
                        continue
                    at[tgt], where[name] = name, tgt
                    new.append((tgt, name))
                    todo.append((tgt, name))
            if new:
                n = sum(size[s] for _, s in new)
                total[0] += len(new)
                total[1] += n
                print('%-40s +%d functions, %d bytes' % (os.path.relpath(f, match.HERE), len(new), n))
                if not a.n:
                    i = list(re.finditer(r'^// (MATCH|NEAR ).*\n', text, re.M))[-1].end()
                    lines = ''.join('// MATCH %#x %s\n' % x for x in sorted(new))
                    open(f, 'w').write(text[:i] + lines + text[i:])
    print('%d functions, %d bytes' % tuple(total))


if __name__ == '__main__':
    main()
