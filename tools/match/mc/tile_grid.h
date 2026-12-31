// CTileGrid. Offsets from the disassembly, names ours.
#pragma once
#include "terrain_grid.h"
#include <boost/unordered_map.hpp>
#include "mvm_tile.h"
#include "tile.h"

class CTileGrid {
public:
  CTile *GetTile(const GridPoint &p) const;          // 0x8f324c
  CTile *GetTile(int x, int y) const;                // 0x8f3294
  CTile *GetTile(int index) const;                   // 0x8f32d4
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
  GridPoint PointOf(int id) const { return GridPoint(id % width, id / width); }
  int IdOf(const GridPoint &p) const { return Width() * p.y + p.x; }
  CTile *At(const GridPoint &p) const { return Contains(p) ? tiles[Width() * p.y + p.x] : 0; }

  char pad0[0x10];
  std::vector<int> ownedTiles;                       // +0x10, ids
  boost::unordered_map<unsigned, CAttackData> attacks;   // +0x28, by tile id
  char pad58[0x18];
  std::vector<CTile *> tiles;                        // +0x70
  union {
    unsigned size;                                   // +0x88, height << 16 | width
    unsigned short width;
  };
  unsigned short tileSize;                           // +0x8c, pixels
};
