"""Carry names from an Android (arm64, Itanium C++ ABI) symbols folder to the Windows (x86, MSVC) build of
the same game, by matching each class's vtables slot by slot.

Both builds keep their RTTI, so every polymorphic class can be found in both by name. Within a class the
virtual functions are declared in the same order, so slot i on Android is slot i on Windows, except:
  * a virtual destructor takes two Itanium slots (D1 complete, D0 deleting) but one MSVC slot (scalar
    deleting destructor). A pair is collapsed when it is named as a destructor, or, when exactly one pair
    is still unaccounted for, when exactly one adjacent pair has D0 calling operator delete and D1 not;
  * secondary vtables sit at different offsets (pointers are half the size), so subobjects are paired in
    order of their offsets.
A class is used only when the slot counts then agree exactly; anything else is left unnamed. A Windows
function reached from several different Android functions (MSVC folds identical functions) is left unnamed
too.

Writes <out>/functions.csv, vtables.csv, typeinfo.csv, manual.csv, gameplay.csv and binary.sha256 for
ghidra_scripts/ImportSymbols.java (addresses are offsets from the image base, like the Android folders).

Usage: python3 -I tools/transfer_names.py <Windows .exe> <Android libnative.so> <Android symbols dir> <out dir>
"""
import glob
import bisect, collections, csv, hashlib, os, re, struct, subprocess, sys


# ---------------------------------------------------------------- Windows (PE, MSVC x86) -------------
class PE:
    def __init__(self, path):
        self.d = d = open(path, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3C)[0]
        assert d[pe:pe + 4] == b'PE\0\0' and struct.unpack_from('<H', d, pe + 4)[0] == 0x14C, 'need a 32-bit x86 PE'
        ns = struct.unpack_from('<H', d, pe + 6)[0]
        osz = struct.unpack_from('<H', d, pe + 20)[0]
        opt = pe + 24
        self.base = struct.unpack_from('<I', d, opt + 28)[0]
        self.secs = {}
        for i in range(ns):
            n, vs, va, rs, ro = struct.unpack_from('<8sIIII', d, opt + osz + 40 * i)
            self.secs[n.rstrip(b'\0').decode()] = (va, vs, ro, rs)

    def in_sec(self, name, v):
        va, vs, _, _ = self.secs[name]
        return self.base + va <= v < self.base + va + vs

    def vtables(self):
        """[(decorated class name, subobject offset, vtable VA, [slot targets])] from the RTTI."""
        d, base = self.d, self.base
        tds = {}
        for m in re.finditer(rb'\.\?A[VU][^\x00]+?@@\x00', d):
            off = m.start() - 8                                   # pVFTable, spare, name
            for va, vs, ro, rs in self.secs.values():
                if ro <= off < ro + rs:
                    tds[base + va + off - ro] = m.group()[:-1].decode('latin1')
                    break
        rva, rvs, rro, rrs = self.secs['.rdata']
        cols = {}                                                 # CompleteObjectLocator: 0, offset, cd, pTD, pCHD
        for o in range(rro, rro + rrs - 20, 4):
            sig, offs, _, ptd, _ = struct.unpack_from('<IIIII', d, o)
            if sig == 0 and ptd in tds and offs < 0x10000:
                cols[base + rva + o - rro] = (tds[ptd], offs)
        out = []
        for o in range(rro, rro + rrs - 4, 4):                    # vtable = [COL ptr] then slots
            p = struct.unpack_from('<I', d, o)[0]
            if p not in cols:
                continue
            slots, q = [], o + 4
            while q < rro + rrs:
                f = struct.unpack_from('<I', d, q)[0]
                if not self.in_sec('.text', f) or (q != o + 4 and f in cols):
                    break
                slots.append(f)
                q += 4
                if q < rro + rrs and struct.unpack_from('<I', d, q)[0] in cols:
                    break
            name, offs = cols[p]
            out.append((name, offs, base + rva + o - rro + 4, slots))
        return out, tds


def demangle_msvc_type(t):
    """'.?AVInner@Outer@@' -> 'Outer::Inner'; templates and other special forms -> None."""
    m = re.match(r'\.\?A[VU](.+)@@$', t)
    if not m or '?' in m.group(1) or '$' in m.group(1):
        return None
    return '::'.join(reversed(m.group(1).split('@')))


# ---------------------------------------------------------------- Android (ELF arm64) --------------------
def android_calls(so, funcs):
    """function start -> set of direct bl/b targets."""
    ks = [f[0] for f in funcs]
    calls = collections.defaultdict(set)
    pat = re.compile(r'^\s*([0-9a-f]+):\s+(?:bl|b)\s+0x([0-9a-f]+)')
    p = subprocess.Popen(['llvm-objdump', '-d', '--no-show-raw-insn', '--section=.text', so],
                         stdout=subprocess.PIPE, text=True, errors='replace')
    for line in p.stdout:
        m = pat.match(line)
        if m:
            a = int(m.group(1), 16)
            i = bisect.bisect_right(ks, a) - 1
            if i >= 0 and a < funcs[i][0] + funcs[i][1]:
                calls[funcs[i][0]].add(int(m.group(2), 16))
    p.wait()
    return calls


def operator_delete(so):
    out = subprocess.run(['llvm-objdump', '-d', '--section=.plt', so], capture_output=True, text=True).stdout
    return {int(m.group(1), 16) for m in re.finditer(r'^([0-9a-f]+) <_Zdl[^>]*@plt>:', out, re.M)}


def read_csv(path):
    with open(path, newline='') as f:
        return list(csv.DictReader(f))


# ---------------------------------------------------------------- matching -------------------------------
def main():
    exe, so, adir, out = sys.argv[1:5]
    pe = PE(exe)
    wvt, tds = pe.vtables()
    win = {}
    for name, offs, start, slots in wvt:
        n = demangle_msvc_type(name)
        if n:
            win.setdefault(n, {})[offs] = (start, slots)

    fn_rows = read_csv(os.path.join(adir, 'functions.csv'))
    names = {int(r['addr'], 16): r['name'] for r in fn_rows}
    sources = {int(r['addr'], 16): r['source'] for r in fn_rows}
    funcs = sorted((int(r['addr'], 16), int(r['size'])) for r in fn_rows if r['size'])
    calls = android_calls(so, funcs)
    opdel = operator_delete(so)
    avt = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in read_csv(os.path.join(adir, 'vtables.csv')):
        avt[r['class']][-int(r['offset_to_top'])][int(r['slot'])] = int(r['target'], 16)

    stats = collections.Counter()
    hits = collections.defaultdict(set)                        # windows fn -> {(android fn, class)}
    for cls, subs in avt.items():
        if cls not in win:
            stats['class only on Android'] += 1
            continue
        for aoff, woff in zip(sorted(subs), sorted(win[cls])):
            aslots = [subs[aoff][i] for i in sorted(subs[aoff])]
            wslots = win[cls][woff][1]
            an = [names.get(a, '') for a in aslots]

            def collapse(pairs):
                c, i = [], 0
                while i < len(aslots):
                    if i in pairs:
                        c.append(aslots[i + 1]); i += 2         # D0 (deleting) <-> MSVC scalar deleting dtor
                    else:
                        c.append(aslots[i]); i += 1
                return c
            named = {i for i in range(len(aslots) - 1) if '~' in an[i]}
            coll = collapse(named)
            if len(coll) == len(wslots) + 1:
                cand = [i for i in range(len(aslots) - 1)
                        if not {i - 1, i, i + 1} & named
                        and opdel & calls.get(aslots[i + 1], set()) and not opdel & calls.get(aslots[i], set())]
                if len(cand) == 1:
                    coll = collapse(named | set(cand))
                    stats['destructor pair found in code'] += 1
            if len(coll) != len(wslots):
                stats['vtable skipped (slot counts differ)'] += 1
                continue
            stats['vtables matched'] += 1
            for a, w in zip(coll, wslots):
                hits[w].add(a)

    w2a = {}
    for w, s in hits.items():
        if len(s) == 1:
            w2a[w] = next(iter(s))
        else:
            stats['windows function shared by several Android functions (left unnamed)'] += 1
    a2w = collections.defaultdict(set)
    for w, a in w2a.items():
        a2w[a].add(w)

    os.makedirs(out, exist_ok=True)
    rel = lambda va: hex(va - pe.base)
    with open(os.path.join(out, 'functions.csv'), 'w', newline='') as f:
        wr = csv.writer(f)
        wr.writerow(['addr', 'size', 'name', 'source'])
        for w, a in sorted(w2a.items()):
            n = names.get(a, '')
            if n:
                # keep 'pretty_function' (full signatures are parsed differently on import)
                src = 'pretty_function' if sources.get(a) == 'pretty_function' else 'android-vtable'
                wr.writerow([rel(w), '', n, src])
                stats['functions named'] += 1
    with open(os.path.join(out, 'vtables.csv'), 'w', newline='') as f:
        wr = csv.writer(f)
        wr.writerow(['addr_point', 'offset_to_top', 'class', 'slot', 'target'])
        for name, offs, start, slots in wvt:
            n = demangle_msvc_type(name) or name
            for i, t in enumerate(slots):
                wr.writerow([rel(start), -offs, n, i, rel(t)])
    with open(os.path.join(out, 'typeinfo.csv'), 'w', newline='') as f:
        wr = csv.writer(f)
        wr.writerow(['addr', 'kind', 'name', 'bases'])
        for va, t in sorted(tds.items()):
            wr.writerow([rel(va), 'msvc', demangle_msvc_type(t) or t, ''])
    for extra in ('manual.csv', 'gameplay.csv'):
        sources = [os.path.join(adir, extra)]
        if extra == 'manual.csv':
            sources += sorted(glob.glob(os.path.join(adir, 'manual', '*.csv')))
        sources = [s for s in sources if os.path.exists(s)]
        if not sources:
            continue
        rows = [r for src in sources for r in read_csv(src)]
        with open(os.path.join(out, extra), 'w', newline='') as f:
            wr = csv.DictWriter(f, fieldnames=list(rows[0].keys()) if rows else ['addr', 'name', 'level'])
            wr.writeheader()
            for r in rows:
                for w in sorted(a2w.get(int(r['addr'], 16), ())):
                    r2 = dict(r); r2['addr'] = rel(w); wr.writerow(r2)
                    stats[extra + ' rows carried'] += 1
    with open(os.path.join(out, 'binary.sha256'), 'w') as f:
        f.write(hashlib.sha256(pe.d).hexdigest() + '\n')
    for k, v in stats.most_common():
        print(f'{v:6d}  {k}')


if __name__ == '__main__':
    main()
