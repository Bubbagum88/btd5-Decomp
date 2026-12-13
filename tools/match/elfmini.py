"""Minimal ELF64 little-endian reader (std only): sections, symbols, RELA."""
import struct


class Elf:
    def __init__(self, path):
        self.data = d = open(path, 'rb').read()
        assert d[:4] == b'\x7fELF' and d[4] == 2 and d[5] == 1, 'need ELF64 LE'
        (self.e_type, self.e_machine, _, _, self.e_phoff, self.e_shoff, _, _, _, _,
         shentsize, shnum, shstrndx) = struct.unpack_from('<HHIQQQIHHHHHH', d, 16)
        self.sections = []
        for i in range(shnum):
            f = struct.unpack_from('<IIQQQQIIQQ', d, self.e_shoff + i * shentsize)
            self.sections.append(dict(name_off=f[0], type=f[1], flags=f[2], addr=f[3],
                                      offset=f[4], size=f[5], link=f[6], info=f[7],
                                      entsize=f[9]))
        strtab = self.sections[shstrndx]
        for s in self.sections:
            s['name'] = self._str(strtab, s['name_off'])

    def _str(self, sec, off):
        o = sec['offset'] + off
        return self.data[o:self.data.index(b'\0', o)].decode()

    def bytes_of(self, sec):
        return self.data[sec['offset']:sec['offset'] + sec['size']]

    def symbols(self, kind=2):  # 2 = SHT_SYMTAB, 11 = SHT_DYNSYM
        out = []
        for s in self.sections:
            if s['type'] != kind:
                continue
            strs = self.sections[s['link']]
            for i in range(s['size'] // 24):
                name, info, other, shndx, value, size = struct.unpack_from(
                    '<IBBHQQ', self.data, s['offset'] + i * 24)
                out.append(dict(idx=i, name=self._str(strs, name), type=info & 0xf,
                                bind=info >> 4, shndx=shndx, value=value, size=size))
        return out

    def relas_for(self, sec_index):
        """RELA entries that apply to section sec_index: (offset, type, symidx, addend)."""
        out = []
        for s in self.sections:
            if s['type'] == 4 and s['info'] == sec_index:
                for i in range(s['size'] // 24):
                    off, info, add = struct.unpack_from('<QQq', self.data, s['offset'] + i * 24)
                    out.append((off, info & 0xffffffff, info >> 32, add))
        return out

    def vaddr_to_off(self, va):
        for s in self.sections:
            if s['type'] != 8 and s['addr'] and s['addr'] <= va < s['addr'] + s['size']:
                return va - s['addr'] + s['offset']
        raise ValueError(hex(va))
