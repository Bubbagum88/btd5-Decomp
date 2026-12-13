#!/usr/bin/env python3
"""Per-function byte matcher for BTD5 Android 4.8 libnative.so (std only).

Each source in tools/match/src/*.cpp lists its targets in comment lines:
    // MATCH 0x745acc _ZN15AABoundingBox2DC2Ev
The script compiles the file with the flags in flags.txt, then compares every
listed symbol's bytes against the original binary at that image offset. Bits a
relocation fills in (adrp/add/ldr/bl immediates) are masked, so a function
matches when every other bit is identical. LLD 14 relaxes GOT loads
(adrp+ldr -> adrp+add); a GOT LO12 slot accepts either form.

Usage:  match.py [--so libnative.so] [--cc clang++] [--diff] [src.cpp ...]
Env:    BTD5_SO (path to libnative.so), MATCH_CC (clang++ 14.0.6)
"""
import argparse, os, re, subprocess, sys, tempfile, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfmini import Elf

HERE = os.path.dirname(os.path.abspath(__file__))

# AArch64 relocation type -> instruction bits the linker fills in.
MASKS = {}
for t in (275, 276, 311):            # ADR_PREL_PG_HI21(_NC), ADR_GOT_PAGE
    MASKS[t] = 0x60FFFFE0
for t in (277, 278, 284, 285, 286, 299, 312):   # ADD/LDSTn_ABS_LO12_NC, LD64_GOT_LO12_NC
    MASKS[t] = 0x003FFC00
for t in (282, 283):                 # JUMP26, CALL26
    MASKS[t] = 0x03FFFFFF
for t in (280,):                     # CONDBR19
    MASKS[t] = 0x00FFFFE0
for t in (279,):                     # TSTBR14
    MASKS[t] = 0x0007FFE0
GOT_LO12 = 312


def read_flags():
    out = []
    for line in open(os.path.join(HERE, 'flags.txt')):
        line = line.split('#', 1)[0].strip()
        if line:
            out += line.split()
    return out


def targets_of(src):
    out = []
    for line in open(src):
        m = re.match(r'\s*//\s*MATCH\s+(0x[0-9a-fA-F]+)\s+(\S+)', line)
        if m:
            out.append((int(m.group(1), 16), m.group(2)))
    return out


def compile_src(cc, src, obj):
    cmd = [cc] + read_flags() + ['-c', src, '-o', obj]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stderr)
        raise SystemExit('compile failed: ' + src)


def compare(obj, so, addr, sym):
    syms = [s for s in obj.symbols() if s['name'] == sym and s['type'] == 2 and s['shndx']]
    if not syms:
        return None, 'symbol not in object'
    s = syms[0]
    sec = obj.sections[s['shndx']]
    code = obj.bytes_of(sec)[s['value']:s['value'] + s['size']]
    relocs = {r[0] - s['value']: r[1] for r in obj.relas_for(s['shndx'])
              if s['value'] <= r[0] < s['value'] + s['size']}
    off = so.vaddr_to_off(addr)
    orig = so.data[off:off + len(code)]
    bad = []
    for i in range(0, len(code), 4):
        a, = struct.unpack_from('<I', code, i)
        b, = struct.unpack_from('<I', orig, i)
        t = relocs.get(i)
        m = MASKS.get(t, 0)
        if (a & ~m) == (b & ~m):
            continue
        # LLD GOT relaxation: ldr xN,[xM,:got_lo12:] -> add xN,xM,:lo12:
        if t == GOT_LO12 and (b & 0xFFC00000) == 0x91000000 and (a & 0x3FF) == (b & 0x3FF):
            continue
        bad.append(i)
    return bad, len(code)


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
    ap.add_argument('--so', default=os.environ.get('BTD5_SO', '/home/claude/bin/libnative.so'))
    ap.add_argument('--cc', default=os.environ.get('MATCH_CC', '/home/claude/tools/llvm14/bin/clang++'))
    ap.add_argument('--diff', action='store_true', help='print side-by-side asm for mismatches')
    a = ap.parse_args()
    srcs = a.srcs or sorted(os.path.join(HERE, 'src', f) for f in os.listdir(os.path.join(HERE, 'src'))
                            if f.endswith(('.cpp', '.c')))
    so = Elf(a.so)
    total = ok = 0
    with tempfile.TemporaryDirectory() as td:
        for src in srcs:
            objp = os.path.join(td, os.path.basename(src) + '.o')
            compile_src(a.cc, src, objp)
            obj = Elf(objp)
            for addr, sym in targets_of(src):
                total += 1
                bad, n = compare(obj, so, addr, sym)
                if bad is None:
                    print('MISSING %#x %s (%s)' % (addr, sym, n))
                    continue
                if not bad:
                    ok += 1
                    print('MATCH   %#x %-50s %4d bytes' % (addr, sym, n))
                    continue
                print('DIFF    %#x %-50s %4d bytes, %d words differ' % (addr, sym, n, len(bad)))
                if a.diff:
                    mine = objdump_sym(objp, sym)
                    theirs = objdump(a.so, addr, n)
                    for i in range(max(len(mine), len(theirs))):
                        l = mine[i] if i < len(mine) else ''
                        r = theirs[i] if i < len(theirs) else ''
                        mark = '!' if i * 4 in bad else ' '
                        print('  %s %-40s | %s' % (mark, l, r))
    print('%d/%d functions match' % (ok, total))
    return 0 if ok == total else 1


if __name__ == '__main__':
    sys.exit(main())
