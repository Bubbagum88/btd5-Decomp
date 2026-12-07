"""Exception tables (.eh_frame + .gcc_except_table) -> <symbols dir>/eh_callsites.csv.

Each row is one call site of a C++ function that has an LSDA:
    func,func_size,cs_start,cs_len,landing_pad,action
(image offsets; landing_pad empty when the call site has no handler, i.e. just unwinds).

Why: Ghidra's GccExceptionAnalyzer mis-decodes call-site tables in the DW_EH_PE_udata4 encoding (0x03)
and computes landing pads that point into the exception tables themselves. Monkey City 1.13 uses that
encoding for all 7,728 LSDAs (BTD5 4.8: 173 of 5,107), so Ghidra finds none of its catch handlers.
ghidra_scripts/ApplyExceptionTables.java applies this file instead.

The parser checks itself: every landing pad must lie inside its function's FDE range.

Usage: python3 -I tools/eh_tables.py libnative.so <game>/symbols/<build>
"""
import csv, os, re, struct, subprocess, sys


def sections(path):
    out = subprocess.run(['readelf', '-SW', path], capture_output=True, text=True, check=True).stdout
    sec = {}
    for m in re.finditer(r'\]\s+(\S+)\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', out):
        sec[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16))
    return sec


def uleb(b, i):
    r = s = 0
    while True:
        x = b[i]; i += 1; r |= (x & 0x7F) << s; s += 7
        if not x & 0x80:
            return r, i


def sleb(b, i):
    r = s = 0
    while True:
        x = b[i]; i += 1; r |= (x & 0x7F) << s; s += 7
        if not x & 0x80:
            return (r - (1 << s) if x & 0x40 else r), i


def read_enc(b, i, enc, base_va):
    """DW_EH_PE value at b[i]; base_va = virtual address of b[0] (for pcrel)."""
    if enc == 0xFF:
        return None, i
    start, fmt, app = i, enc & 0x0F, enc & 0x70
    if fmt == 0x00 or fmt == 0x04:
        v = struct.unpack_from('<Q', b, i)[0]; i += 8
    elif fmt == 0x0C:
        v = struct.unpack_from('<q', b, i)[0]; i += 8
    elif fmt == 0x03:
        v = struct.unpack_from('<I', b, i)[0]; i += 4
    elif fmt == 0x0B:
        v = struct.unpack_from('<i', b, i)[0]; i += 4
    elif fmt == 0x02:
        v = struct.unpack_from('<H', b, i)[0]; i += 2
    elif fmt == 0x0A:
        v = struct.unpack_from('<h', b, i)[0]; i += 2
    elif fmt == 0x01:
        v, i = uleb(b, i)
    elif fmt == 0x09:
        v, i = sleb(b, i)
    else:
        raise ValueError(f'unsupported pointer encoding {enc:#x}')
    if app == 0x10:
        v += base_va + start
    elif app not in (0x00,):
        raise ValueError(f'unsupported pointer application {enc:#x}')
    return v, i


def fdes_with_lsda(d, sec):
    va, off, size = sec['.eh_frame']
    b = d[off:off + size]
    i, cies, out = 0, {}, []
    while i < len(b):
        ln = struct.unpack_from('<I', b, i)[0]
        if ln == 0:
            break
        cid = struct.unpack_from('<I', b, i + 4)[0]
        body = i + 8
        if cid == 0:
            j = body + 1
            z = b.index(0, j); aug = b[j:z].decode(); j = z + 1
            _, j = uleb(b, j); _, j = sleb(b, j); _, j = uleb(b, j)
            info = {'aug': aug, 'R': 0, 'L': 0xFF}
            if aug.startswith('z'):
                _, j = uleb(b, j)
                for c in aug[1:]:
                    if c == 'R':
                        info['R'] = b[j]; j += 1
                    elif c == 'L':
                        info['L'] = b[j]; j += 1
                    elif c == 'P':
                        pe = b[j]; j += 1; _, j = read_enc(b, j, pe, va)
            cies[i] = info
        else:
            cie = cies[(i + 4) - cid]
            j = body
            pc, j = read_enc(b, j, cie['R'], va)
            rng, j = read_enc(b, j, cie['R'] & 0x0F, 0)
            if 'z' in cie['aug']:
                alen, j = uleb(b, j)
                if cie['L'] != 0xFF and alen:
                    lsda, _ = read_enc(b, j, cie['L'], va)
                    if lsda:
                        out.append((pc, rng, lsda))
        i += 4 + ln
    return out


def call_sites(d, sec, pc, rng, lsda):
    va, off, size = sec['.gcc_except_table']
    g = d[off:off + size]
    j = lsda - va
    lpe = g[j]; j += 1
    lp_start = pc
    if lpe != 0xFF:
        lp_start, j = read_enc(g, j, lpe, va)
    tte = g[j]; j += 1
    if tte != 0xFF:
        _, j = uleb(g, j)
    cse = g[j]; j += 1
    cslen, j = uleb(g, j)
    end = j + cslen
    while j < end:
        s, j = read_enc(g, j, cse, 0)
        n, j = read_enc(g, j, cse, 0)
        lp, j = read_enc(g, j, cse, 0)
        act, j = uleb(g, j)
        yield pc + s, n, (lp_start + lp if lp else None), act


def main():
    so, outdir = sys.argv[1], sys.argv[2]
    d = open(so, 'rb').read()
    sec = sections(so)
    rows, outside, funcs = [], 0, 0
    for pc, rng, lsda in fdes_with_lsda(d, sec):
        funcs += 1
        for s, n, lp, act in call_sites(d, sec, pc, rng, lsda):
            if lp is not None and not pc <= lp < pc + rng:
                outside += 1
            rows.append((pc, rng, s, n, lp, act))
    if outside:
        sys.exit(f'{outside} landing pads fall outside their function: parser or binary problem, not writing')
    with open(os.path.join(outdir, 'eh_callsites.csv'), 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['func', 'func_size', 'cs_start', 'cs_len', 'landing_pad', 'action'])
        for pc, rng, s, n, lp, act in rows:
            w.writerow([hex(pc), rng, hex(s), n, hex(lp) if lp else '', act])
    pads = len({r[4] for r in rows if r[4]})
    print(f'{funcs} functions with exception tables, {len(rows)} call sites, {pads} distinct landing pads, '
          f'all inside their functions -> {outdir}/eh_callsites.csv')


if __name__ == '__main__':
    main()
