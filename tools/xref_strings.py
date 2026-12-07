"""Find which functions reference given strings (exact C strings in .rodata).

Usage: python3 -I tools/xref_strings.py libnative.so btd5/symbols/android-4.8/functions.csv STR [STR ...]
Prints: string, string address, then each referencing function (addr, size, name) and the
instruction address of the reference.
"""
import bisect, csv, re, subprocess, sys

def main():
    so, fcsv, wanted = sys.argv[1], sys.argv[2], sys.argv[3:]
    data = open(so, 'rb').read()
    # .rodata is mapped at the same address as its file offset in this library (checked with readelf)
    import struct
    shoff = struct.unpack_from('<Q', data, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x3A)
    secs = [struct.unpack_from('<IIQQQQIIQQ', data, shoff + i * shentsize) for i in range(shnum)]
    stro = secs[shstrndx][4]
    def nm(s): o = stro + s[0]; return data[o:data.index(b'\0', o)].decode()
    ro = next(s for s in secs if nm(s) == '.rodata')
    lo, hi, off = ro[3], ro[3] + ro[5], ro[4]
    targets = {}
    for w in wanted:
        needle = w.encode() + b'\0'
        i = data.find(needle, off, off + ro[5])
        while i != -1:
            # also accept tails of longer strings: linkers merge "Radius" into "...Radius"
            targets[i - off + lo] = w
            i = data.find(needle, i + 1, off + ro[5])
    rows = [(int(r['addr'], 16), int(r['size']), r['name']) for r in csv.DictReader(open(fcsv))]
    starts = [r[0] for r in rows]
    hits = {a: [] for a in targets}
    regs, cur = {}, -1
    od = subprocess.Popen(['llvm-objdump', '-d', '--no-show-raw-insn', '--section=.text', so],
                          stdout=subprocess.PIPE, text=True, bufsize=1 << 20)
    rx = re.compile(r'^\s*([0-9a-f]+):\s+(\w+)\s+(.*)$')
    for line in od.stdout:
        m = rx.match(line)
        if not m: continue
        addr, op, args = int(m.group(1), 16), m.group(2), m.group(3)
        fi = bisect.bisect_right(starts, addr) - 1
        if fi != cur: regs.clear(); cur = fi
        a = [x.strip() for x in args.split(',')]
        if op == 'adrp':
            try: regs[a[0]] = int(a[1].split()[0], 16)
            except (ValueError, IndexError): pass
        elif op == 'add' and len(a) >= 3 and a[1] in regs and a[2].startswith('#'):
            try: t = regs[a[1]] + int(a[2][1:].split()[0], 0)
            except ValueError: continue
            if t in hits: hits[t].append((addr, rows[fi]))
    od.wait()
    for t, w in sorted(targets.items(), key=lambda kv: kv[1]):
        print(f'"{w}" @ {t:#x}')
        for ia, (fa, fs, fn) in hits[t]:
            print(f'    {fa:#x} ({fs} bytes) {fn or "?"}  ref at {ia:#x}')

if __name__ == '__main__':
    main()
