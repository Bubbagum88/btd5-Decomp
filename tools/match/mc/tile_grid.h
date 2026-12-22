// CTileGrid. Offsets from the disassembly, names ours.
#pragma once
#include "tile.h"

class CTileGrid {
public:
  CTile *GetTile(const GridPoint &p) const;          // 0x8f324c
  bool HasOwnedNeighbour(const CTile &tile) const;   // 0x8f3638

  // The compares are unsigned for y and signed for x in both functions, so a
  // negative y is caught by the height check.
  int Width() const { return size & 0xffff; }
  unsigned Height() const { return size >> 16; }
  bool Contains(const GridPoint &p) const {
    bool in = p.x >= 0;
    if (in) in = Height() > (unsigned)p.y && Width() > p.x;
    return in;
  }
  CTile *At(const GridPoint &p) const { return Contains(p) ? tiles[Width() * p.y + p.x] : 0; }

  char pad0[0x70];
  CTile **tiles;                                     // +0x70
  char pad78[0x10];
  unsigned size;                                     // +0x88, height << 16 | width
};
