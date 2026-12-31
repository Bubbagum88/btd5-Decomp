// Names of the grounds, terrains, special terrains and special items. Names are ours.
// SYM 0x15bc120 g_terrainStatics
// SYM 0x15bc0e0 g_neighbours
// MATCH 0x862028 _Z11DirectionOfRK10TileOffset
// MATCH 0x862128 _ZN10TileOffsetC1Eii
// MATCH 0x8615c8 _Z14GroundFromNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x861ac4 _Z22SpecialTerrainFromNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x861cd4 _Z19SpecialItemFromNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x8619b4 _Z11TerrainNameRKi
// MATCH 0x861bcc _Z18SpecialTerrainNameRKi
#include "terrain_definitions.h"

// The statics of the original's file, which the compiler merged into one block. See BattleLookup.cpp.
struct TerrainStatics {
  char pad0[0x20];
  std::string grounds[4];                             // +0x20
  char pad80[0xc0];
  std::string terrains[13];                           // +0x140
  std::string specials[15];                           // +0x278
  std::string items[27];                              // +0x3e0
};
extern TerrainStatics g_terrainStatics;

int GroundFromName(const std::string &name) {
  for (int i = 0; i < 4; ++i)
    if (g_terrainStatics.grounds[i] == name) return i;
  return -1;
}

std::string TerrainName(const int &terrain) {
  if ((unsigned)terrain >= 13) return "UnknownTile";
  return g_terrainStatics.terrains[terrain];
}

int SpecialTerrainFromName(const std::string &name) {
  for (int i = 0; i < 15; ++i)
    if (g_terrainStatics.specials[i] == name) return i;
  return -1;
}

std::string SpecialTerrainName(const int &special) {
  if ((unsigned)special >= 15) return "UnknownSpecial";
  return g_terrainStatics.specials[special];
}

unsigned SpecialItemFromName(const std::string &name) {
  for (unsigned i = 1; i < 27; ++i)
    if (g_terrainStatics.items[i] == name) return 1 << (i - 1);
  return 0;
}

// The way to a tile next to this one.
struct TileOffset {
  TileOffset(int x, int y);
  bool operator==(const TileOffset &o) const { return x == o.x && y == o.y; }
  int x, y;
};
extern TileOffset g_neighbours[8];  // clockwise from the one above

int DirectionOf(const TileOffset &offset) {
  for (int i = 0; i < 8; ++i)
    if (offset == g_neighbours[i]) return i;
  return 0;
}

TileOffset::TileOffset(int x, int y) : x(x), y(y) {}
