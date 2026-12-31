#!/usr/bin/env python3
"""Find the functions of object files (a library, or template instances) in a game
image and name them (std only).

A function is found when its bytes equal the image's at a function start from
functions.csv with the same size, relocated fields masked (see match.py), its
constants agree, and it is not ambiguous: either one address fits, or an already
found function refers to it at that address, or the functions it calls rule out the
other addresses. Names spread that way until nothing changes. Functions under MIN_WORDS unmasked words are only named by reference.

Usage: libfind.py --game mc [--out names.csv] name=dir-or-object [...]
       (objects are the .o files below a directory, e.g. an unpacked .a)
Output: addr,size,symbol,source
"""
import argparse, collections, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match
from elfmini import Elf

MIN_WORDS = 8


def load_objects(args):
    """[(source, symbol, size, words, masks, object, relocs)]"""
    out, seen = [], set()
    for a in args:
        lib, _, path = a.partition('=')
        files = [path] if os.path.isfile(path) else sorted(
            os.path.join(d, f) for d, _, fs in os.walk(path) for f in fs if f.endswith('.o'))
        for f in files:
            e = Elf(f)
            if e.e_machine != 183:
                continue
            relas = {}
            for s in e.sections:
                if s['type'] == 4:
                    relas[s['info']] = e.relas_for(s['info'])
            e.syms = e.symbols()
            for s in e.syms:
                if s['type'] != 2 or not 0 < s['shndx'] < len(e.sections) or s['size'] < 4 or s['size'] % 4:
                    continue
                code = e.bytes_of(e.sections[s['shndx']])[s['value']:s['value'] + s['size']]
                rel = {r[0] - s['value']: r[1:] for r in relas.get(s['shndx'], ())
                       if s['value'] <= r[0] < s['value'] + s['size']}
                words = list(struct.unpack('<%dI' % (len(code) // 4), code))
                masks = [0xFFFFFFFF] * len(words)
                for off, r in rel.items():
                    if off % 4 == 0:
                        masks[off // 4] = 0xFFFFFFFF & ~match.MASKS.get(r[0], 0)
                key = (s['name'], tuple(w & m for w, m in zip(words, masks)))
                if key in seen:
                    continue
                seen.add(key)
                out.append((lib, s['name'], s['size'], key[1], masks, e, rel, s['bind'] == 0))
    return out


COMMON = {0xd503201f, 0xd65f03c0, 0}


def find_gaps(img, words_at):
    """{word: [addresses]} of the code that functions.csv doesn't list (C code built without unwind tables)"""
    out = collections.defaultdict(list)
    text = next(s for s in img.elf.sections if s['name'] == '.text')
    at, end = text['addr'], text['addr'] + text['size']
    for addr in sorted(words_at) + [end]:
        if addr > at:
            for i, w in enumerate(struct.unpack('<%dI' % ((addr - at) // 4), img.read(at, (addr - at) // 4 * 4))):
                out[w].append(at + 4 * i)
        if addr in words_at:
            at = max(at, addr + 4 * len(words_at[addr]))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--game', choices=sorted(match.GAMES), default='mc')
    ap.add_argument('--so')
    ap.add_argument('--out')
    ap.add_argument('--verbose', action='store_true', help='print why a byte match was rejected')
    ap.add_argument('libs', nargs='+')
    a = ap.parse_args()
    g = match.GAMES[a.game]
    img = match.Image(a.so or os.environ.get(*g['so']))
    by_size, words_at = collections.defaultdict(list), {}
    for line in open(os.path.join(match.HERE, g['functions'])):
        f = line.split(',')
        if f[0].startswith('0x') and f[1].isdigit():
            addr, size = int(f[0], 16), int(f[1])
            by_size[size].append(addr)
            words_at[addr] = struct.unpack('<%dI' % (size // 4), img.read(addr, size // 4 * 4))
    gaps = find_gaps(img, words_at)
    text = next(s for s in img.elf.sections if s['name'] == '.text')
    text0, text1 = text['addr'], text['addr'] + text['size']
    funcs = load_objects(a.libs)

    cands = []                        # per object function: {addr: refs}
    for lib, name, size, words, masks, obj, rel, local in funcs:
        c = {}
        k = next((k for k, m in enumerate(masks) if m == 0xFFFFFFFF and words[k] not in COMMON), None)
        unlisted = [x - 4 * k for x in gaps.get(words[k], ())] if k is not None else []
        if k is None and name in img.exports and img.exports[name] not in words_at:
            unlisted = [img.exports[name]]
        for addr in by_size.get(size, []) + unlisted:
            w = words_at.get(addr)
            if w is None or len(w) != len(words):
                w = struct.unpack('<%dI' % len(words), img.read(addr, 4 * len(words)))
            if w[0] & masks[0] != words[0] or any(x & m != y for x, m, y in zip(w, masks, words)):
                continue
            refs, errs = match.check_refs(obj, obj.syms, rel, img.read(addr, size), addr, img)
            if not errs:
                c[addr] = refs
            elif a.verbose:
                print('%#x %s: %s' % (addr, name, errs[0]), file=sys.stderr)
        cands.append(c)

    found, wrong = {}, set()
    by_name = dict(img.exports)   # exported names are certain

    def accept(i, addr):
        lib, name, size = funcs[i][:3]
        found[addr] = (size, name, lib)
        if not funcs[i][7]:
            by_name[name] = addr
        for sym, tgt in cands[i][addr]:
            if isinstance(tgt, int) and (tgt in words_at or text0 <= tgt < text1) and not sym.startswith('.'):
                if by_name.setdefault(sym, tgt) != tgt:
                    wrong.add(sym)

    done = set()
    while True:
        n = len(done)
        for i, (lib, name, size, words, masks, obj, rel, local) in enumerate(funcs):
            if i in done or not cands[i]:
                continue
            at = by_name.get(name) if not local else None
            # The functions it calls may be known already: that tells equal instances apart.
            for addr in [x for x in cands[i] if len(cands[i]) > 1 and x != at]:
                if any(isinstance(t, int) and not y.startswith('.') and by_name.get(y, t) != t
                       for y, t in cands[i][addr]):
                    del cands[i][addr]
            if at is not None:
                if at in cands[i] and at not in found:
                    accept(i, at)
                done.add(i)
            elif len(cands[i]) == 1 and sum(m == 0xFFFFFFFF for m in masks) >= MIN_WORDS:
                addr = next(iter(cands[i]))
                if addr not in found:
                    accept(i, addr)
                done.add(i)
        if len(done) == n:
            break
    out = open(a.out, 'w') if a.out else sys.stdout
    print('addr,size,symbol,source', file=out)
    for addr, (size, name, lib) in sorted(found.items()):
        print('%#x,%d,%s,%s' % (addr, size, name, lib), file=out)
    tally = collections.Counter()
    total = collections.Counter(f[0] for f in funcs)
    for size, name, lib in found.values():
        tally[lib, 'n'] += 1
        tally[lib, 'b'] += size
    for lib in total:
        print('%s: %d of %d functions found, %d bytes' % (lib, tally[lib, 'n'], total[lib], tally[lib, 'b']),
              file=sys.stderr)
    if wrong:
        print('%d symbols seen at two addresses, e.g. %s' % (len(wrong), sorted(wrong)[:3]), file=sys.stderr)


if __name__ == '__main__':
    main()
