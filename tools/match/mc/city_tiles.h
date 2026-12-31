// The city's tile pictures and the definitions its tiles use. Names are ours.
#pragma once
#include <array>
#include "terrain_grid.h"
#include "tile_grid.h"

class CTileSprites {
public:
  CTileSprite *Overlay(int ground, unsigned corner);
  CTileSprite *Overlay2(int ground, unsigned corner);
  CTileSprite *Ground(int type, const CVec2i &position);
  CTileSprite *Ground(int terrain, int ground, const CVec2i &position);   // 0x872e90, the terrain's own ground if it has one
  CTileSprite *Terrain(int type, unsigned picture);
  CTileSprite *Special(int type, unsigned picture);
  CTileSprite *Special2(int type, unsigned picture);

  std::vector<CTileSprite *> ground[4];
  char pad60[0x68];
  CTileSprite *overlays[4][4];                       // +0xc8, ground and corner
  CTileSprite *overlays2[4][4];                      // +0x148, null where there is no second one
  char pad1c8[0x30];
  std::vector<std::array<CTileSprite *, 5> > terrain[13];                 // +0x1f8
  std::vector<std::vector<CTileSprite *> > special;  // +0x330
  std::vector<std::vector<CTileSprite *> > special2; // +0x348
  CTileSprite *chest;                                // +0x360
};

struct TileDefinitions {
  void *unknown0;
  TerrainDefinition *terrain[13];                    // +0x8
  SpecialDefinition *special[15];                    // +0x70
};
