"""Recover the CFlagStringConvertor name tables (flag/enum names <-> values) from a Ghidra dump.

The factories register each table with
    RegisterCategory(this, category, std::string names[], count, mode)     // image 0x37c92c
and look a name up with 0x379d78: mode 0 -> value = 1 << index, mode 1 -> value = index;
an unknown name gives 0 (silently ignored). The string arrays are libc++ short strings
(24 bytes each: size*2 in byte 0, text inline) that the compiler builds on the stack with
scattered immediate stores, so this script replays every constant store in the function
to rebuild the stack frame, then reads the arrays.

Usage: python3 -I tools/flag_tables.py <decompiled dir> [RegisterCategory function name]
       -> markdown tables on stdout (default function: BTD5's; Monkey City: FUN_00796140)
"""
import glob, os, re, sys

REG = 'FUN_0047c92c'   # BTD5 Android 4.8; Monkey City Android 1.13: FUN_00796140
ELEM = {}
SIZES = {'byte': 1, 'char': 1, 'bool': 1, 'undefined': 1, 'undefined1': 1, 'undefined2': 2,
         'undefined3': 3, 'undefined4': 4, 'undefined5': 5, 'undefined6': 6, 'undefined7': 7,
         'undefined8': 8, 'ulong': 8, 'long': 8, 'uint': 4, 'int': 4, 'ushort': 2}


def functions(text):
    for m in re.finditer(r'^/\* (\S+)\s+@ ([0-9a-f]+)\s+\(image offset (0x[0-9a-f]+)\) \*/\n(.*?)^}\n',
                         text, re.S | re.M):
        yield m.group(1), m.group(3), m.group(4)


def replay(body):
    decl, pointers = {}, set()
    for t, ptr, name, arr in re.findall(r'^\s+(\w+)\s+(\*?)(\w+)(?:\s*\[(\d+)\])?;', body, re.M):
        m = re.match(r'(?:local|[a-z]+Stack)_([0-9a-f]+)$', name)
        if m:
            decl[name] = (int(m.group(1), 16), int(arr) if arr else 8 if ptr else SIZES.get(t, 8))
            ELEM[name] = 8 if ptr else SIZES.get(t, 8)
            if ptr:
                pointers.add(name)
    mem = {}

    def put(off, data):
        for i, b in enumerate(data):
            mem[off - i] = b                      # local_N lives at frame - N: bytes go downward in N

    for name, val in re.findall(r'^\s+(\w+) = (0x[0-9a-f]+|\d+);', body, re.M):
        if name in decl:
            off, n = decl[name]
            put(off, (int(val, 0) & ((1 << 64) - 1)).to_bytes(8, 'little')[:n])
    for name, idx, val in re.findall(r'^\s+(\w+)\[(0x[0-9a-f]+|\d+)\] = (0x[0-9a-f]+|\d+);', body, re.M):
        if name in decl:
            off = decl[name][0]; e = ELEM[name]
            put(off - int(idx, 0) * e, (int(val, 0) & ((1 << 64) - 1)).to_bytes(8, 'little')[:e])
    # CONCATnm(high, low) stores into a variable that carries only the size byte (long-form writes)
    for name, low in re.findall(r'^\s+(\w+) = CONCAT\d+\(\w+\._\d+_\d+_,(0x[0-9a-f]+|\d+)\);', body, re.M):
        if name in decl:
            off, n = decl[name]
            v = int(low, 0)
            put(off, v.to_bytes((v.bit_length() + 7) // 8 or 1, 'little'))
    for name, s, n in re.findall(r'builtin_strncpy\((\w+),"([^"]*)",(0x[0-9a-f]+|\d+)\)', body):
        if name in decl and name not in pointers:    # a copy through a pointer lands on the heap
            put(decl[name][0], (s.encode() + b'\0' * 64)[:int(n, 0)])
    return decl, mem


def short_string(mem, off):
    b0 = mem.get(off)
    if b0 is None or b0 & 1 or (b0 >> 1) > 22:
        return None
    text = bytes(mem.get(off - 1 - i, 0x3F) for i in range(b0 >> 1)).decode('latin1')
    # stores that belong to a neighbouring long string can overlap; keep only clean identifiers
    return text if re.fullmatch(r'[A-Za-z0-9_]+', text) else None


def tables(dump_dir):
    out = []
    for f in sorted(glob.glob(os.path.join(dump_dir, '*.c'))):
        text = open(f, errors='replace').read()
        if REG + '(' not in text:
            continue
        for fname, image, body in functions(text):
            calls = [(a, c, r, k, n, m) for a, c, r, k, n, m in re.findall(REG + r'\((\w+),(\w+),&?(\w+)(?: \+ (\d+))?,(0x[0-9a-f]+|\d+),(\w+)\)', body)]
            if not calls:
                continue
            decl, mem = replay(body)
            for _, cat, arr, plus, cnt, mode in calls:
                if arr not in decl:
                    continue
                off = decl[arr][0] - int(plus or 0) * ELEM[arr]
                names = [short_string(mem, off - 0x18 * i) for i in range(int(cnt, 0))]
                out.append((fname, image, int(cat, 0), int(mode, 0), names))
    return out


def main():
    global REG
    if len(sys.argv) > 2:
        REG = sys.argv[2]
    for fname, image, cat, mode, names in tables(sys.argv[1]):
        print(f'### {fname} ({image}), category {cat}, mode {mode} '
              f'({"bit flags: 1 << index" if mode == 0 else "enum: index"})\n')
        print('| Index | Value | Name |\n|---|---|---|')
        for i, n in enumerate(names):
            print(f'| {i} | {hex(1 << i) if mode == 0 else i} | {n if n else "? (not recovered)"} |')
        print()


if __name__ == '__main__':
    main()
