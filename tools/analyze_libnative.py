"""First-pass static analysis of BTD5's libnative.so (arm64, stripped).

Recovers, without Ghidra:
  * every function's start/size from .eh_frame FDEs
  * RTTI typeinfo objects (class names + base classes)
  * vtables (address point, owning class, virtual function slots)
  * function names from __PRETTY_FUNCTION__-style strings referenced in code

Outputs CSVs into symbols/ for tools/ghidra ImportLabels.

Usage: python3 -I tools/analyze_libnative.py path/to/libnative.so OUTDIR
Requires llvm-objdump (any recent LLVM) on PATH for the string-xref pass.
"""
import bisect, collections, csv, os, re, struct, subprocess, sys

R_AARCH64_ABS64, R_AARCH64_GLOB_DAT, R_AARCH64_JUMP_SLOT, R_AARCH64_RELATIVE = 257, 1025, 1026, 1027


class Elf:
    def __init__(self, path):
        self.b = open(path, 'rb').read()
        b = self.b
        assert b[:4] == b'\x7fELF' and b[4] == 2
        (self.e_shoff,) = struct.unpack_from('<Q', b, 0x28)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x3A)
        self.sections = []
        for i in range(shnum):
            nm, typ, flags, addr, off, size, link, info, align, ent = struct.unpack_from(
                '<IIQQQQIIQQ', b, self.e_shoff + i * shentsize)
            self.sections.append(dict(nm=nm, type=typ, flags=flags, addr=addr, off=off, size=size,
                                      link=link, info=info, ent=ent))
        shstr = self.sections[shstrndx]
        for s in self.sections:
            s['name'] = self.cstr_off(shstr['off'] + s['nm'])
        self.sec = {s['name']: s for s in self.sections}

    def cstr_off(self, off):
        e = self.b.index(b'\0', off)
        return self.b[off:e].decode('latin-1')

    def v2o(self, va):
        for s in self.sections:
            if s['type'] != 8 and s['addr'] and s['addr'] <= va < s['addr'] + s['size']:
                return va - s['addr'] + s['off']
        return None

    def sec_of(self, va):
        for s in self.sections:
            if s['addr'] and s['addr'] <= va < s['addr'] + s['size']:
                return s['name']
        return None

    def u64(self, va):
        o = self.v2o(va)
        return None if o is None else struct.unpack_from('<Q', self.b, o)[0]

    def cstr(self, va):
        o = self.v2o(va)
        return None if o is None else self.cstr_off(o)

    def dynsyms(self):
        ds, st = self.sec['.dynsym'], self.sec['.dynstr']
        out = []
        for i in range(ds['size'] // 24):
            nm, info, other, shndx, value, size = struct.unpack_from('<IBBHQQ', self.b, ds['off'] + i * 24)
            out.append((self.cstr_off(st['off'] + nm), value, size, shndx))
        return out

    def relocs(self):
        syms = self.dynsyms()
        out = {}  # slot va -> ('addr', value) | ('sym', name, addend)
        for name in ('.rela.dyn', '.rela.plt'):
            s = self.sec.get(name)
            if not s:
                continue
            for i in range(s['size'] // 24):
                off, info, addend = struct.unpack_from('<QQq', self.b, s['off'] + i * 24)
                typ, si = info & 0xffffffff, info >> 32
                if typ == R_AARCH64_RELATIVE:
                    out[off] = ('addr', addend)
                elif typ in (R_AARCH64_ABS64, R_AARCH64_GLOB_DAT, R_AARCH64_JUMP_SLOT):
                    n, val, size, shndx = syms[si]
                    if shndx != 0 and val:
                        out[off] = ('addr', val + addend)
                    else:
                        out[off] = ('sym', n, addend)
        return out

    def eh_frame_functions(self):
        s = self.sec['.eh_frame']
        b, base, pos, end = self.b, s['addr'], s['off'], s['off'] + s['size']
        cies, funcs = {}, []

        def uleb(p):
            r = sh = 0
            while True:
                x = b[p]; p += 1
                r |= (x & 0x7f) << sh; sh += 7
                if not x & 0x80:
                    return r, p

        def read_enc(p, enc):
            fmt = enc & 0x0f
            if fmt == 0x0b: v = struct.unpack_from('<i', b, p)[0]; n = 4      # sdata4
            elif fmt == 0x03: v = struct.unpack_from('<I', b, p)[0]; n = 4    # udata4
            elif fmt == 0x0c: v = struct.unpack_from('<q', b, p)[0]; n = 8    # sdata8
            elif fmt in (0x04, 0x00): v = struct.unpack_from('<Q', b, p)[0]; n = 8
            else: raise ValueError(hex(enc))
            if enc & 0x70 == 0x10:  # pcrel
                v += base + (p - s['off'])
            return v & 0xffffffffffffffff, p + n

        while pos < end:
            length = struct.unpack_from('<I', b, pos)[0]
            if length == 0:
                break
            hdr = pos + 4
            cie_id = struct.unpack_from('<I', b, hdr)[0]
            nxt = hdr + length
            if cie_id == 0:  # CIE
                p = hdr + 5
                aug_e = b.index(b'\0', p); aug = b[p:aug_e].decode(); p = aug_e + 1
                _, p = uleb(p); p2 = p
                while b[p2] & 0x80: p2 += 1
                p = p2 + 1; p += 1  # data align (sleb, 1 byte typical) + ra register
                enc = 0
                if aug.startswith('z'):
                    _, p = uleb(p)
                    for ch in aug[1:]:
                        if ch == 'R': enc = b[p]; p += 1
                        elif ch == 'P': penc = b[p]; p += 1; _, p = read_enc(p, penc & 0x0f)
                        elif ch == 'L': p += 1
                cies[pos] = enc
            else:
                cie_pos = hdr - cie_id
                enc = cies.get(cie_pos, 0x1b)
                start, p = read_enc(hdr + 4, enc)
                rng, p = read_enc(p, enc & 0x0f)
                funcs.append((start, rng))
            pos = nxt
        return sorted(set(funcs))


def demangle_type(name):
    """Itanium RTTI name ('14CBloonsTD5Game') -> readable, via c++filt when available."""
    try:
        r = subprocess.run(['c++filt', '-t', name], capture_output=True, text=True)
        out = r.stdout.strip()
        if out and out != name:
            return out
    except FileNotFoundError:
        pass
    m = re.match(r'^(\d+)(.*)$', name)
    return m.group(2) if m else name


def main():
    so, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    e = Elf(so)
    rel = e.relocs()
    funcs = e.eh_frame_functions()
    fstarts = [f[0] for f in funcs]
    print(f'{len(funcs)} functions from .eh_frame, {len(rel)} relocations')

    # --- RTTI typeinfo ------------------------------------------------------
    ti_kinds = {
        '_ZTVN10__cxxabiv117__class_type_infoE': 'class',
        '_ZTVN10__cxxabiv120__si_class_type_infoE': 'si',
        '_ZTVN10__cxxabiv121__vmi_class_type_infoE': 'vmi',
    }
    # libc++abi may be linked statically: then these vtables are local, and typeinfo
    # objects point at (vtable + 16) via RELATIVE/ABS64 relocations.
    local_ti = {}
    for n, val, size, shndx in e.dynsyms():
        if n in ti_kinds and shndx != 0 and val:
            local_ti[val + 16] = n
    typeinfo = {}  # addr -> dict(name, kind, bases)
    for slot, r in rel.items():
        if r[0] == 'addr' and r[1] in local_ti:
            r = ('sym', local_ti[r[1]], 16)
        if r[0] == 'sym' and r[1] in ti_kinds:
            nm_ptr = rel.get(slot + 8)
            if not nm_ptr or nm_ptr[0] != 'addr':
                continue
            raw = e.cstr(nm_ptr[1])
            if not raw:
                continue
            kind = ti_kinds[r[1]]
            bases, base_offs = [], []  # base_offs: (typeinfo addr, byte offset) of non-virtual bases
            if kind == 'si':
                bp = rel.get(slot + 16)
                if bp and bp[0] == 'addr': bases.append(bp[1]); base_offs.append((bp[1], 0))
            elif kind == 'vmi':
                cnt = struct.unpack_from('<I', e.b, e.v2o(slot + 20))[0]
                for i in range(min(cnt, 64)):
                    bp = rel.get(slot + 24 + 16 * i)
                    if bp and bp[0] == 'addr':
                        bases.append(bp[1])
                        of = struct.unpack_from('<q', e.b, e.v2o(slot + 32 + 16 * i))[0]
                        if not of & 1:  # __virtual_mask: virtual base offsets live in the vtable
                            base_offs.append((bp[1], of >> 8))
            typeinfo[slot] = dict(raw=raw, kind=kind, bases=bases, base_offs=base_offs)
    for ti in typeinfo.values():
        ti['name'] = demangle_type(ti['raw'])
    print(f'{len(typeinfo)} typeinfo objects')

    # --- vtables --------------------------------------------------------------
    text = e.sec['.text']; tlo, thi = text['addr'], text['addr'] + text['size']
    vtables = []
    for slot, r in sorted(rel.items()):
        if r[0] != 'addr' or r[1] not in typeinfo:
            continue
        if e.sec_of(slot) not in ('.data.rel.ro', '.data'):
            continue
        ott = e.u64(slot - 8)
        if (slot - 8) in rel or ott is None:
            continue
        ott = struct.unpack('<q', struct.pack('<Q', ott))[0]
        if not (-0x10000 < ott <= 0):
            continue
        entries, p = [], slot + 8
        while True:
            rr = rel.get(p)
            if rr and rr[0] == 'addr' and tlo <= rr[1] < thi:
                entries.append(rr[1])
            elif rr and rr[0] == 'sym' and rr[1] in ('__cxa_pure_virtual', '__cxa_deleted_virtual'):
                entries.append(rr[1])
            else:
                break
            p += 8
        if not entries:
            continue
        vtables.append(dict(cls=typeinfo[r[1]]['name'], addr_point=slot + 8, offset_to_top=ott,
                            entries=entries))
    print(f'{len(vtables)} vtables')

    # --- string xrefs via llvm-objdump ---------------------------------------
    names = {}  # func start -> (name, source)
    ro = e.sec['.rodata']; rlo, rhi = ro['addr'], ro['addr'] + ro['size']
    sig_re = re.compile(r'^[\w:<>,\*&\s\[\]=~]*\b[\w:<>~]+::[\w~<>]+(\(.*\)).*$')
    refs = collections.defaultdict(set)   # string addr -> set(func start)
    vrefs = collections.defaultdict(set)  # func start -> vtables stored into an object (ctor/dtor)
    stack_vt = collections.defaultdict(set)  # func start -> vtables stored onto the stack (inline objects)
    heap_vt = collections.defaultdict(set)   # func start -> vtables stored into objects it allocated
    vt_points = {vt['addr_point']: vt for vt in vtables}
    od = subprocess.Popen(['llvm-objdump', '-d', '--no-show-raw-insn', '--section=.text', so],
                          stdout=subprocess.PIPE, text=True, bufsize=1 << 20)
    regs, cur_fi = {}, -1          # register -> known absolute value (adrp / add chains)
    this_regs = {'x0'}             # set per function below; also valid for code before the first FDE
    line_re = re.compile(r'^\s*([0-9a-f]+):\s+(\w+)\s+(.*)$')
    for line in od.stdout:
        m = line_re.match(line)
        if not m:
            continue
        addr, op, args = int(m.group(1), 16), m.group(2), m.group(3)
        fi = bisect.bisect_right(fstarts, addr) - 1
        if fi != cur_fi:
            regs.clear(); cur_fi = fi
            this_regs = {'x0'}           # the object a ctor/dtor was called on
        infunc = fi >= 0 and addr < funcs[fi][0] + funcs[fi][1]
        a = [x.strip() for x in args.split(',')]
        if op == 'adrp':
            try: regs[a[0]] = int(a[1].split()[0], 16)
            except (ValueError, IndexError): regs.pop(a[0], None)
            continue
        if op == 'add' and len(a) >= 3 and a[2].startswith('#') and a[1] in regs:
            try: tgt = regs[a[1]] + int(a[2].lstrip('#').split()[0], 0)
            except ValueError:
                regs.pop(a[0], None); continue
            regs[a[0]] = tgt
            if infunc and rlo <= tgt < rhi:
                refs[tgt].add(funcs[fi][0])
            continue
        if op in ('str', 'stur', 'stp') and infunc and a:
            m2 = re.search(r'\[(\w+)', args)
            if m2:
                base_reg = m2.group(1)
                stored = a[:2] if op == 'stp' else a[:1]
                for r in stored:
                    v = regs.get(r)
                    if v in vt_points:
                        if base_reg == 'sp':
                            stack_vt[funcs[fi][0]].add(v)
                        elif base_reg in this_regs:
                            vrefs[funcs[fi][0]].add(v)
                        else:
                            heap_vt[funcs[fi][0]].add(v)   # object created inside this function
            continue
        if op in ('bl', 'blr'):
            this_regs -= {f'x{i}' for i in range(19)}
            continue
        if op == 'mov' and len(a) >= 2 and a[1] in this_regs:
            this_regs.add(a[0]); regs.pop(a[0], None); continue
        if a and a[0] in this_regs and op not in ('cmp', 'cbz', 'cbnz', 'tbz', 'tbnz', 'b', 'ret', 'ldr', 'ldp', 'ldur'):
            this_regs.discard(a[0])
        if a and op in ('ldr', 'ldp', 'ldur') and a[0] in this_regs:
            this_regs.discard(a[0])
        if a and a[0] in regs and op not in ('str', 'stp', 'stur', 'cmp', 'cbz', 'cbnz', 'tbz', 'tbnz', 'b', 'bl', 'ret'):
            regs.pop(a[0], None)    # destination overwritten
    od.wait()
    pretty = 0
    for saddr, fset in refs.items():
        st = e.cstr(saddr)
        if not st or len(st) > 400 or '::' not in st or '(' not in st:
            continue
        if not sig_re.match(st) or ' ' in st.split('(')[0].split('::')[-1]:
            continue
        if len(fset) == 1:
            f = next(iter(fset))
            if f not in names:
                names[f] = (st, 'pretty_function'); pretty += 1
    print(f'{pretty} functions named from __PRETTY_FUNCTION__ strings')

    # --- constructors / destructors from vtable stores ----------------------------
    by_name = {t['name']: a for a, t in typeinfo.items()}
    depth_cache = {}
    def depth(ti, seen=()):
        if ti in depth_cache: return depth_cache[ti]
        t = typeinfo.get(ti)
        d = 0 if not t or not t['bases'] or ti in seen else 1 + max(depth(b, seen + (ti,)) for b in t['bases'])
        depth_cache[ti] = d; return d
    in_vtable = collections.defaultdict(set)
    for vt in vtables:
        for f in vt['entries']:
            if isinstance(f, int): in_vtable[f].add(vt['cls'])
    def guess(f, points):
        classes = {vt_points[p]['cls'] for p in points}
        cls = max(classes, key=lambda c: (depth(by_name.get(c)), c))
        simple = re.sub(r'<.*>', '', cls.split('::')[-1])
        return f'{cls}::~{simple}' if cls in in_vtable.get(f, ()) else f'{cls}::{simple}'
    # validate the rule against ctors/dtors whose real names came from strings
    agree = total = 0
    for f, points in vrefs.items():
        if names.get(f, ('', ''))[1] != 'pretty_function':
            continue
        q = names[f][0].split('(')[0].split(' ')[-1]
        parts = q.split('::')
        if len(parts) >= 2 and parts[-1].lstrip('~') == re.sub(r'<.*>', '', parts[-2]):
            total += 1
            g = guess(f, points)
            agree += (g.split('::')[-1].startswith('~') == parts[-1].startswith('~')
                      and re.sub(r'<.*>', '', g.split('::')[-2]) == re.sub(r'<.*>', '', parts[-2]))
    print(f'ctor/dtor rule agrees with string names on {agree}/{total} known cases')
    cd = 0
    for f, points in vrefs.items():
        if f in names:
            continue
        names[f] = (guess(f, points), 'ctor_dtor'); cd += 1
    print(f'{cd} functions named as constructors/destructors from vtable stores')

    parents = collections.defaultdict(set)
    for t in typeinfo.values():
        parents[t['name']].update(typeinfo[x]['name'] for x in t['bases'] if x in typeinfo)

    def ancestors(c, seen=None):
        seen = set() if seen is None else seen
        for p in parents.get(c, ()):
            if p not in seen:
                seen.add(p); ancestors(p, seen)
        return seen

    # --- observer handlers --------------------------------------------------------
    # Event listeners derive from CObserver<E>. Slot 4 is Notify (the base just forwards to slot 5);
    # a class that overrides slot 4 or 5 in the vtable of its CObserver<E> subobject handles E there.
    ti_by_name = {t['name']: a for a, t in typeinfo.items()}
    vt_by = {(vt['cls'], -vt['offset_to_top']): vt for vt in vtables}

    def subobjects(ti, off=0, seen=()):
        yield off, ti
        for b, o in typeinfo.get(ti, {}).get('base_offs', ()):
            if b not in seen:
                yield from subobjects(b, off + o, seen + (ti,))
    obs_named = 0
    for vt in vtables:
        ti = ti_by_name.get(vt['cls'])
        if ti is None or vt['cls'].startswith('CObserver<'):
            continue
        here = -vt['offset_to_top']
        for off, b in subobjects(ti):
            bname = typeinfo[b]['name'] if b in typeinfo else ''
            m = re.match(r'CObserver<(.+?) ?>$', bname)
            if off != here or not m:
                continue
            base_vt = vt_by.get((bname, 0))
            if not base_vt:
                continue
            ev = m.group(1)
            # templated events, e.g. CGameNetworkEvent<(eNetworkEventType)14> -> GameNetworkEvent14
            ev = re.sub(r'<\((\w+)\)(\d+)>$', r'\2', ev)
            if not re.fullmatch(r'\w+', ev):
                continue
            ev = re.sub(r'^[CS](?=[A-Z])', '', ev)
            ev = re.sub(r'Event$', '', ev) or ev
            for slot_i, suffix in ((4, ''), (5, '_Handle')):
                if slot_i >= len(vt['entries']) or slot_i >= len(base_vt['entries']):
                    continue
                f = vt['entries'][slot_i]
                if not isinstance(f, int) or f == base_vt['entries'][slot_i]:
                    continue
                prev, src = names.get(f, ('', ''))
                if src == 'pretty_function':
                    continue
                # shared with a subclass: the base class that defines it wins
                if src == 'observer' and vt['cls'] not in ancestors(prev.split('::On')[0]):
                    continue
                obs_named += src != 'observer'
                names[f] = (f'{vt["cls"]}::On{ev}{suffix}', 'observer')
    print(f'{obs_named} event handlers named from CObserver<E> overrides')

    # --- vtable slot names (only where unnamed) -------------------------------
    owners = collections.defaultdict(list)
    for vt in vtables:
        for i, f in enumerate(vt['entries']):
            if isinstance(f, int):
                owners[f].append((vt['cls'], i, -vt['offset_to_top']))
    # A function in several vtables is either inherited (one owner is a base of all the others:
    # name it after that base) or identical code folded together by the linker across unrelated
    # classes (keep the _sharedN tag, the owner is ambiguous).
    vnamed = inherited = 0
    for f, own in owners.items():
        if f in names:
            continue
        classes = {o[0] for o in own}
        base = None
        if len(classes) > 1:
            roots = [c for c in classes if all(c == d or c in ancestors(d) for d in classes)]
            base = roots[0] if len(roots) == 1 else None
        def slot(cls, i, off):  # secondary vtables (base subobject at this+off) get an _offN suffix
            return f'{cls}::vf{i}' + (f'_off{off}' if off else '')
        if len(classes) == 1 or base:
            cls, i, off = min((o for o in own if o[0] == (base or o[0])), key=lambda x: (x[2], x[1], x[0]))
            tag = slot(cls, i, off)
            inherited += base is not None
        else:
            cls, i, off = min(own, key=lambda x: (x[2], x[1], x[0]))
            tag = slot(cls, i, off) + f'_shared{len(own)}'
        names[f] = (tag, 'vtable'); vnamed += 1
    print(f'{vnamed} functions named from vtable slots ({inherited} inherited, named after the base class)')

    # --- write ------------------------------------------------------------------
    def w(fn, header, rows):
        with open(os.path.join(outdir, fn), 'w', newline='') as fh:
            cw = csv.writer(fh); cw.writerow(header); cw.writerows(rows)
    w('functions.csv', ['addr', 'size', 'name', 'source'],
      [(hex(a), s, *names.get(a, ('', ''))) for a, s in funcs])
    w('typeinfo.csv', ['addr', 'kind', 'name', 'bases'],
      [(hex(a), t['kind'], t['name'], ' '.join(typeinfo[x]['name'] if x in typeinfo else hex(x) for x in t['bases']))
       for a, t in sorted(typeinfo.items())])
    w('creates_objects.csv', ['func', 'func_name', 'class', 'where'],
      sorted([(hex(f), names.get(f, ('', ''))[0], vt_points[p]['cls'], 'stack') for f, ps in stack_vt.items() for p in ps] +
             [(hex(f), names.get(f, ('', ''))[0], vt_points[p]['cls'], 'new') for f, ps in heap_vt.items() for p in ps]))
    w('vtables.csv', ['addr_point', 'offset_to_top', 'class', 'slot', 'target'],
      [(hex(vt['addr_point']), vt['offset_to_top'], vt['cls'], i, hex(f) if isinstance(f, int) else f)
       for vt in vtables for i, f in enumerate(vt['entries'])])


if __name__ == '__main__':
    main()
