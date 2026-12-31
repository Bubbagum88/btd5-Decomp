#!/usr/bin/env python3
"""Per-function byte matcher (std only) for BTD5 Android 4.8 (default) and Bloons
Monkey City Android 1.13 (--game mc).

Each source in tools/match/src/*.cpp (mc/*.cpp for Monkey City) lists its targets in comment lines:
    // MATCH 0x745acc _ZN15AABoundingBox2DC2Ev
The script compiles the file with the flags in flags.txt, then compares every
listed symbol's bytes against the original binary at that image offset. Bits a
relocation fills in (adrp/add/ldr/bl immediates) are masked, so a function
matches when every other bit is identical. LLD 14 relaxes GOT loads
(adrp+ldr -> adrp+add); a GOT LO12 slot accepts either form.

The masked fields are then checked on their own: the address each relocation
resolves to in the original is read back. Constants and string literals must
hold the same bytes, and a named symbol must resolve to one single address
everywhere (and to its MATCH address, or a `// SYM 0xaddr name` line, if any).
A size that differs from symbols/*/functions.csv is reported too. `// NEAR 0xaddr
name` marks a function that computes the same thing but is not byte-equal yet; it
is listed and does not count.

Usage:  match.py [--game btd5|mc] [--so lib.so] [--cc clang++] [--diff] [--syms] [src.cpp ...]
Env:    BTD5_SO, BTD5_NDK (android-ndk-r25b), BTD5_UTF8 (utf8cpp 2.3), MATCH_CC; MC_SO, MC_NDK (android-ndk-r13b),
        MC_BOOST (unpacked boost_1_63_0), MC_JSON_SPIRIT (dir with
        json_spirit_value.h 4.06), MC_TICPP (dir with ticpp.h 2009, after
        ticpp_mc.py), MC_CC
"""
import argparse, os, re, subprocess, sys, tempfile, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from concurrent.futures import ThreadPoolExecutor
from elfmini import Elf

HERE = os.path.dirname(os.path.abspath(__file__))

# A `__FILE__` of the original names the developer's folder, which stays out of the sources.
# They write "$BUILD/JSON_Read.h" instead: only the part after $BUILD has to be the same.
BUILD = b'$BUILD/'
LEFT_OUT = b'<left out>\0'

# AArch64 relocation type -> instruction bits the linker fills in.
MASKS = {}
for t in (275, 276, 311):            # ADR_PREL_PG_HI21(_NC), ADR_GOT_PAGE
    MASKS[t] = 0x60FFFFE0
for t in (277, 278, 284, 285, 286, 299, 312):   # ADD/LDSTn_ABS_LO12_NC, LD64_GOT_LO12_NC
    MASKS[t] = 0x003FFC00
for t in (282, 283):                 # JUMP26, CALL26
    MASKS[t] = 0x03FFFFFF
MASKS[273] = 0x00FFFFE0             # LD_PREL_LO19
for t in (280,):                     # CONDBR19
    MASKS[t] = 0x00FFFFE0
for t in (279,):                     # TSTBR14
    MASKS[t] = 0x0007FFE0
GOT_LO12 = 312
MASKS[GOT_LO12] = 0xFFFFFC00        # LLD turns this ldr into an add if the symbol is in the library; resolve() checks that


TOOLS = '/home/claude/tools/'
GAMES = {
    'btd5': dict(src='src', flags='flags.txt', so=('BTD5_SO', '/home/claude/bin/libnative.so'),
                 cc=('MATCH_CC', '{R25}/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++'),
                 functions='../../btd5/symbols/android-4.8/functions.csv'),
    'mc': dict(src='mc', flags='flags-mc.txt', so=('MC_SO', '/home/claude/bin/bmc.so'),
               cc=('MC_CC', '{NDK}/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++'),
               functions='../../monkey-city/symbols/android-1.13/functions.csv'),
}
NDK = os.environ.get('MC_NDK', TOOLS + 'android-ndk-r13b')
R25 = os.environ.get('BTD5_NDK', TOOLS + 'android-ndk-r25b')
BOOST = os.environ.get('MC_BOOST', TOOLS + 'boost_1_63_0')
TICPP = os.environ.get('MC_TICPP', TOOLS + 'ticpp')
UTF8 = os.environ.get('BTD5_UTF8', TOOLS + 'utf8')
JSONCPP = os.environ.get('MC_JSONCPP', TOOLS + 'jsoncpp')
JPEG = os.environ.get('BTD5_JPEG', TOOLS + 'jpeg')
HASHLIB = os.environ.get('BTD5_HASHLIB', TOOLS + 'hashlib')
LUA = os.environ.get('BTD5_LUA', TOOLS + 'lua')
CURL = os.environ.get('BTD5_CURL', TOOLS + 'curl')
PNG = os.environ.get('BTD5_PNG', TOOLS + 'png')
JSON_SPIRIT = os.environ.get('MC_JSON_SPIRIT', TOOLS + 'json_spirit')


def read_flags(name):
    out = []
    for line in open(os.path.join(HERE, name)):
        line = line.split('#', 1)[0].strip()
        if line:
            out += line.replace('{NDK}', NDK).replace('{R25}', R25).replace('{BOOST}', BOOST).replace('{JSON_SPIRIT}', JSON_SPIRIT).replace('{TICPP}', TICPP).replace('{UTF8}', UTF8).replace('{JSONCPP}', JSONCPP).replace('{JPEG}', JPEG).replace('{HASHLIB}', HASHLIB).replace('{LUA}', LUA).replace('{CURL}', CURL).replace('{PNG}', PNG).split()
    return out


def targets_of(src, tag='MATCH'):
    out = []
    for line in open(src):
        m = re.match(r'\s*//\s*' + tag + r'\s+(0x[0-9a-fA-F]+)\s+(\S+)', line)
        if m:
            out.append((int(m.group(1), 16), m.group(2)))
    return out


MAC_BUILT = True    # Monkey City was compiled on a Mac, BTD5 wasn't checked
_mac_env = None


def mac_env():
    """The environment for clang, with the Mac's qsort in place of the one of Linux (see macqsort.c)."""
    global _mac_env
    if _mac_env is None:
        _mac_env = dict(os.environ)
        if MAC_BUILT and sys.platform.startswith('linux'):
            here = os.path.dirname(os.path.abspath(__file__))
            src = os.path.join(here, 'macqsort.c')
            lib = os.path.join(tempfile.gettempdir(), 'libmacqsort-%d.so' % os.getuid())
            if not os.path.exists(lib) or os.path.getmtime(lib) < os.path.getmtime(src):
                tmp = '%s.%d' % (lib, os.getpid())
                subprocess.run(['cc', '-O2', '-shared', '-fPIC', '-o', tmp, src], check=True)
                os.replace(tmp, lib)
            _mac_env['LD_PRELOAD'] = lib
    return _mac_env


def binary_texts(src, img):
    """-D options for BINARY_TEXT(0x...): the text at an address of the original, for keys that must not be in git."""
    marks = sorted(set(re.findall(r'\bBINARY_TEXT\((0x[0-9a-f]+)\)', open(src).read())))
    if not marks:
        return []
    texts = {m: img.read(int(m, 16), 4096).split(b'\0')[0].decode('latin1') for m in marks}
    return ['-DBINARY_TEXT_%s="%s"' % (m, t.replace('\\', '\\\\').replace('"', '\\"')) for m, t in texts.items()]


def compile_src(cc, flags, src, obj, img=None):
    if src.endswith('.c'):  # Libraries written in C: calls then have no noundef marks, which allows more tail calls.
        flags = [f for f in flags if not f.startswith('-std=')] + ['-x', 'c']
    cmd = [cc] + flags + binary_texts(src, img) + ['-c', src, '-o', obj]
    r = subprocess.run(cmd, capture_output=True, text=True, env=mac_env())
    if r.returncode:
        sys.stderr.write(r.stderr)
        raise SystemExit('compile failed: ' + src)


class Image:
    """The original library: bytes at an address, PLT names, GOT contents."""

    def __init__(self, path):
        self.elf = e = Elf(path)
        self.dyn = {s['idx']: s for s in e.symbols(11)}
        self.exports = {s['name']: s['value'] for s in self.dyn.values() if s['shndx']}
        sec = {s['name']: s for s in e.sections}
        self.plt, self.got = {}, {}
        for i, (_, _, sym, _) in enumerate(self._relas(sec['.rela.plt'])):
            self.plt[sec['.plt']['addr'] + 32 + 16 * i] = self.dyn[sym]['name']
        for off, typ, sym, add in self._relas(sec['.rela.dyn']):
            self.got[off] = add if typ == 1027 else self.dyn[sym]['name']
        self.patched = self._undo_erratum_843419(sec['.text'])

    def _undo_erratum_843419(self, text):
        """LLD (--fix-cortex-a53-843419) moves a load that follows an adrp at the end of a page into a block of its own
        and leaves a branch there. Put the load back, as the compiler wrote it. Returns the addresses."""
        d = self.elf.data = bytearray(self.elf.data)
        base = text['offset'] - text['addr']
        word = lambda a: struct.unpack_from('<I', d, a + base)[0] if text['addr'] <= a < text['addr'] + text['size'] else 0
        to = lambda a: a + 4 * sext(word(a) & 0x3FFFFFF, 26) if word(a) >> 26 == 5 else None
        out = []
        for page in range(text['addr'] & ~0xFFF, text['addr'] + text['size'], 0x1000):
            for adrp in (page + 0xFF8, page + 0xFFC):
                if word(adrp) & 0x9F000000 != 0x90000000:
                    continue
                for a in (adrp + 8, adrp + 12):
                    t = to(a)
                    if t is not None and to(t + 4) == a + 4:
                        struct.pack_into('<I', d, a + base, word(t))
                        out.append(a)
        return out

    def _relas(self, s):
        for i in range(s['size'] // 24):
            off, info, add = struct.unpack_from('<QQq', self.elf.data, s['offset'] + i * 24)
            yield off, info & 0xffffffff, info >> 32, add

    def read(self, addr, n):
        try:
            o = self.elf.vaddr_to_off(addr)
        except ValueError:      # .bss or outside the image
            return None
        return self.elf.data[o:o + n]


ACCESS = {278: 1, 284: 2, 285: 4, 286: 8, 299: 16}   # LDSTn_ABS_LO12_NC -> n bytes
SHF_WRITE, SHF_STRINGS = 1, 0x20


def sext(v, bits):
    return v - (1 << bits) if v >> (bits - 1) else v


def got_slot(relocs, sym, add, orig, page, img):
    """The addresses that the loads from a symbol's GOT slot and the adds that replace some of them agree on"""
    ws = [struct.unpack_from('<I', orig, i)[0] for i, r in relocs.items() if r == (GOT_LO12, sym, add)]
    loads = [{img.got.get(p + (w >> 10 & 0xFFF) * 8) for p in page} for w in ws if w >> 22 == 0x3E5]
    adds = [{p + (w >> 10 & 0xFFF) for p in page} for w in ws if w >> 22 == 0x244]
    return set.intersection(*loads, *adds) - {None} if loads and adds else set()


def resolve(relocs, orig, addr, img):
    """Yield (offset, type, symidx, addend, target) as linked in the original.
    target is an address, or a name for PLT calls and imported GOT slots."""
    pages = {}
    word = lambda i: struct.unpack_from('<I', orig, i)[0]
    for i, (t, sym, add) in sorted(relocs.items()):
        if t in (275, 276, 311):
            w = word(i)
            imm = sext((w >> 5 & 0x7FFFF) << 2 | w >> 29 & 3, 21)
            pages.setdefault((sym, add), []).append((i, w & 31, ((addr + i) & ~0xFFF) + (imm << 12)))
    for i, (t, sym, add) in sorted(relocs.items()):
        w = word(i)
        if t == 273:
            yield i, t, sym, add, addr + i + sext((word(i) >> 5 & 0x7FFFF) << 2, 21)
        elif t in (282, 283):
            tgt = addr + i + 4 * sext(w & 0x3FFFFFF, 26)
            yield i, t, sym, add, img.plt.get(tgt, tgt)
        elif t in (277, 278, 284, 285, 286, 299, GOT_LO12):
            page = {p for _, _, p in pages.get((sym, add), ())}
            if t == GOT_LO12 and len(page) == 2 and w >> 22 in (0x3E5, 0x244):
                # LLD turned only some loads of this symbol's GOT slot into adds: both kinds must give the same address
                both = got_slot(relocs, sym, add, orig, page, img)
                if len(both) == 1:
                    yield i, t, sym, add, both.pop()
                    continue
            if len(page) > 1:    # else take the last adrp into this register before the use
                page = {p for _, p in [(j, p) for j, rd, p in pages[sym, add] if j < i and rd == w >> 5 & 31][-1:]}
            if len(page) != 1:
                yield i, t, sym, add, None
                continue
            imm = w >> 10 & 0xFFF
            is_load = (w >> 24 & 0x3B) == 0x39
            if t == GOT_LO12 and w >> 22 not in (0x3E5, 0x244):      # ldr x, add x
                yield i, t, sym, add, None
                continue
            tgt = next(iter(page)) + imm * ((ACCESS.get(t, 8) if t != 277 else 1) if is_load else 1)
            if t == GOT_LO12 and is_load:
                tgt = img.got.get(tgt)
            yield i, t, sym, add, tgt


def check_refs(obj, allsyms, relocs, orig, addr, img):
    """([(symbol, address or import name)], [errors]) for a function whose bytes match."""
    refs, errs = [], []
    for i, t, si, add, tgt in resolve(relocs, orig, addr, img):
        r = allsyms[si]
        if tgt is None:
            errs.append('+%#x: cannot resolve %s' % (i, r['name']))
            continue
        sec = obj.sections[r['shndx']] if 0 < r['shndx'] < len(obj.sections) else None
        const = sec and not sec['flags'] & SHF_WRITE and sec['name'].startswith('.rodata')
        name = r['name'] or (sec['name'] if sec else '?')
        if const and isinstance(tgt, int):
            data = obj.bytes_of(sec)
            at = r['value'] + add
            if t not in ACCESS and any(x['type'] == 4 and x['info'] == r['shndx'] for x in obj.sections):
                continue             # holds pointers (jump table)
            if t in ACCESS:
                n = ACCESS[t]
            elif sec['flags'] & SHF_STRINGS:
                n = data.index(b'\0', at) + 1 - at
            else:
                n = (r['size'] or len(data)) - add
            want = data[at:at + n]
            if want.startswith(BUILD):       # path on the build machine: compare its end only
                path = img.read(tgt, 512).split(b'\0')[0] + b'\0'
                ok = path.startswith(b'/') and path.endswith(want[len(BUILD) - 1:])
            elif want == LEFT_OUT:           # a password: only that there is a text
                ok = img.read(tgt, 1).isalnum()
            else:
                ok = img.read(tgt, n) == want
            if not ok:
                errs.append('+%#x: constant %s+%#x differs from %#x' % (i, name, at, tgt))
        if not const or r['type'] != 3 and not name.startswith('.L'):
            if r['bind'] == 0 and r['name'].startswith(('__cxx_global_', '_MergedGlobals')):
                name = '.' + name        # every file has its own
            refs.append((name, tgt if isinstance(tgt, str) else tgt - add))
    return refs, errs


def compare(obj, img, addr, sym):
    """(offsets of differing words, size, [(symbol, address or name)], [relocation errors])"""
    allsyms = obj.symbols()
    syms = [s for s in allsyms if s['name'] == sym and s['type'] == 2 and s['shndx']]
    if not syms:
        return None, 'symbol not in object', [], []
    s = syms[0]
    code = obj.bytes_of(obj.sections[s['shndx']])[s['value']:s['value'] + s['size']]
    relocs = {r[0] - s['value']: r[1:] for r in obj.relas_for(s['shndx'])
              if s['value'] <= r[0] < s['value'] + s['size']}
    orig = img.read(addr, len(code))
    bad = []
    for i in range(0, len(code), 4):
        a, = struct.unpack_from('<I', code, i)
        b, = struct.unpack_from('<I', orig, i)
        t = relocs.get(i, (None,))[0]
        m = MASKS.get(t, 0)
        if (a & ~m) == (b & ~m):
            continue
        # LLD GOT relaxation: ldr xN,[xM,:got_lo12:] -> add xN,xM,:lo12:
        if t == GOT_LO12 and (b & 0xFFC00000) == 0x91000000 and (a & 0x3FF) == (b & 0x3FF):
            continue
        bad.append(i)
    if bad:
        return bad, len(code), [], []
    refs, errs = check_refs(obj, allsyms, relocs, orig, addr, img)
    return bad, len(code), refs, errs


def startup_parts(obj, addr, sym):
    """The other functions of the file's start-up code: (address, symbol), when `sym` is at addr.
    The linker keeps the section whole, so their places are known."""
    syms = [s for s in obj.symbols() if s['type'] == 2 and s['shndx']]
    main = [s for s in syms if s['name'] == sym]
    if not main:
        return []
    m = main[0]
    return [(addr - m['value'] + s['value'], s['name']) for s in sorted(syms, key=lambda s: s['value'])
            if s['shndx'] == m['shndx'] and s is not m]


def read_startup(path):
    """startup.txt: a line of header names, then the indented addresses of the files that have just those."""
    groups = []
    for line in open(path):
        line = line.split('#', 1)[0]
        if not line.strip():
            continue
        if line[0].isspace():
            groups[-1][1].extend(int(x, 16) for x in line.split())
        else:
            groups.append((line.split(), []))
    return groups


def check_startup(cc, flags, img, sizes, path, srcdir, td, verbose):
    """Files with no source here yet: only the start-up code that their headers give them."""
    groups = read_startup(path)
    done = set()                     # files that have a source by now
    for d, _, fs in os.walk(srcdir):
        for f in fs:
            if f.endswith('.cpp'):
                done |= {a for a, s in targets_of(os.path.join(d, f)) if s.startswith('_GLOBAL__sub_I_')}

    def build(k):
        src = os.path.join(td, 'startup%d.cpp' % k)
        with open(src, 'w') as f:
            names = groups[k][0]
            for h in names if 'error_code' in names else ['error_code'] + names:
                f.write('#include %s\n' % ('<boost/system/error_code.hpp>' if h == 'error_code' else
                                           '"constants/%s.h"' % h))
        compile_src(cc, flags + ['-iquote', srcdir], src, src + '.o')
        return Elf(src + '.o')

    mac_env()
    n = good = size = 0
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for k, obj in enumerate(ex.map(build, range(len(groups)))):
            sym = '_GLOBAL__sub_I_startup%d.cpp' % k
            for addr in [x for x in groups[k][1] if x not in done]:
                places = {}
                for at, name in startup_parts(obj, addr, sym) + [(addr, sym)]:
                    n += 1
                    bad, sz, refs, errs = compare(obj, img, at, name)
                    for r, tgt in refs:
                        if r.startswith('.') and places.setdefault(r, tgt) != tgt:
                            errs.append('%s is %#x and %#x' % (r, places[r], tgt))
                    if sizes.get(at, sz) != sz:
                        errs.append('size is %d in functions.csv' % sizes[at])
                    if bad or errs:
                        print('DIFF    %#x %s %s %s' % (at, name, groups[k][0], errs or '%d words differ' % len(bad)))
                        continue
                    good += 1
                    size += sz
                    if verbose:
                        print('START   %#x %d' % (at, sz))
    print('%d/%d start-up functions of files without a source match, %d bytes' % (good, n, size))
    return good == n


def objdump(path, start, size, reloc=False):
    cmd = ['llvm-objdump', '-d', '--no-show-raw-insn', '--start-address=%#x' % start,
           '--stop-address=%#x' % (start + size), path]
    if reloc:
        cmd.insert(2, '-r')
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    lines = [l for l in out.splitlines() if re.match(r'\s+[0-9a-f]+:', l)]
    return [re.sub(r'\s*<.*>$', '', l.split(':', 1)[1]).strip() for l in lines]


def objdump_sym(path, sym):
    out = subprocess.run(['llvm-objdump', '-d', '--no-show-raw-insn', '--disassemble-symbols=' + sym,
                          path], capture_output=True, text=True).stdout
    lines = [l for l in out.splitlines() if re.match(r'\s+[0-9a-f]+:', l)]
    return [re.sub(r'\s*<.*>$', '', l.split(':', 1)[1]).strip() for l in lines]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('srcs', nargs='*')
    ap.add_argument('--game', choices=sorted(GAMES), default='btd5')
    ap.add_argument('--so')
    ap.add_argument('--cc')
    ap.add_argument('--diff', action='store_true', help='print side-by-side asm for mismatches')
    ap.add_argument('--startup', action='store_true', help='check startup.txt, and only the sources named')
    ap.add_argument('--list', action='store_true', help='with startup.txt: print every function')
    ap.add_argument('--syms', action='store_true', help='print every address the relocations give')
    a = ap.parse_args()
    global MAC_BUILT
    MAC_BUILT = a.game == 'mc'
    g = GAMES[a.game]
    so = a.so or os.environ.get(*g['so'])
    cc = a.cc or os.environ.get(*g['cc']).replace('{NDK}', NDK).replace('{R25}', R25)
    flags = read_flags(g['flags'])
    srcdir = os.path.join(HERE, g['src'])
    srcs = a.srcs or sorted(os.path.join(d, f) for d, _, fs in os.walk(srcdir) for f in fs
                            if f.endswith(('.cpp', '.c')) and os.path.basename(d) != 'lib')
    startup = os.path.join(srcdir, 'startup.txt')
    with_startup = a.startup or not a.srcs and os.path.exists(startup)
    if a.startup:
        srcs = a.srcs
    sizes = {}
    csvp = os.path.join(HERE, g['functions'])
    if os.path.exists(csvp):
        for line in open(csvp):
            f = line.split(',')
            if f[0].startswith('0x') and f[1].isdigit():
                sizes[int(f[0], 16)] = int(f[1])
    img = Image(so)
    total = ok = size_ok = 0
    known = {}                       # symbol -> (address or import name, where)
    pairs = [(src, t) for src in srcs for t in targets_of(src) + targets_of(src, 'SYM')]
    for src, (addr, sym) in pairs:
        known[sym] = (addr, 'declared in ' + os.path.basename(src))

    def check(sym, tgt, where):
        if isinstance(tgt, str):
            return None if tgt == sym else '%s is import %s in the original' % (sym, tgt)
        if sym in img.exports and img.exports[sym] == tgt:
            return None
        old = known.setdefault(sym, (tgt, where))
        if old[0] != tgt:
            return '%s is %#x here but %#x (%s)' % (sym, tgt, old[0], old[1])
        return None

    with tempfile.TemporaryDirectory() as td:
        objs = {src: os.path.join(td, '%d_%s.o' % (k, os.path.basename(src))) for k, src in enumerate(srcs)}
        mac_env()
        with ThreadPoolExecutor(os.cpu_count()) as ex:
            list(ex.map(lambda src: compile_src(cc, flags, src, objs[src], img), srcs))
        for src in srcs:
            objp = objs[src]
            obj = Elf(objp)
            for addr, sym in targets_of(src, 'NEAR'):
                bad, n = compare(obj, img, addr, sym)[:2]
                print('NEAR    %#x %-50s %s' % (addr, sym, n if bad is None else
                                                '%4d bytes, %d words differ' % (n, len(bad))))
            targets = targets_of(src)
            for addr, sym in [t for t in targets if t[1].startswith('_GLOBAL__sub_I_')]:
                targets += startup_parts(obj, addr, sym)
            for addr, sym in targets:
                total += 1
                bad, n, refs, errs = compare(obj, img, addr, sym)
                if bad is None:
                    print('MISSING %#x %s (%s)' % (addr, sym, n))
                    continue
                if bad:
                    print('DIFF    %#x %-50s %4d bytes, %d words differ' % (addr, sym, n, len(bad)))
                    if a.diff:
                        mine = objdump_sym(objp, sym)
                        theirs = objdump(so, addr, sizes.get(addr, n))
                        for i in range(max(len(mine), len(theirs))):
                            l = mine[i] if i < len(mine) else ''
                            r = theirs[i] if i < len(theirs) else ''
                            mark = '!' if i * 4 in bad else ' '
                            print('  %s %-40s | %s' % (mark, l, r))
                    continue
                for name, tgt in refs:
                    e = check(name if not name.startswith('.') else os.path.basename(src) + name, tgt, sym)
                    if e and e not in errs:
                        errs.append(e)
                if sizes.get(addr, n) != n:
                    errs.append('size is %d in functions.csv' % sizes[addr])
                if errs:
                    print('RELOC   %#x %-50s %4d bytes' % (addr, sym, n))
                    for e in errs:
                        print('          ' + e)
                    continue
                ok += 1
                size_ok += n
                print('MATCH   %#x %-50s %4d bytes' % (addr, sym, n))
        fine = not with_startup or check_startup(cc, flags, img, sizes, startup, srcdir, td, a.list)
    if a.syms:
        for sym, (tgt, where) in sorted(known.items(), key=lambda k: k[1][0]):
            print('%#x,%s,%s' % (tgt, sym, where))
    print('%d/%d functions match, %d bytes' % (ok, total, size_ok))
    return 0 if ok == total and fine else 1


if __name__ == '__main__':
    sys.exit(main())
