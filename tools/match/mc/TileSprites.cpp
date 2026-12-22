// Which picture a city tile gets. Names are ours.
// MATCH 0x872dd0 _ZN12CTileSprites7OverlayEij
// MATCH 0x872e30 _ZN12CTileSprites6GroundEiRK9GridPoint
// MATCH 0x872f00 _ZN12CTileSprites7TerrainEij
// MATCH 0x872f74 _ZN12CTileSprites7SpecialEij
// MATCH 0x872df8 _ZN12CTileSprites8Overlay2Eij
// MATCH 0x872f90 _ZN12CTileSprites8Special2Eij
#include <stdlib.h>
#include "city_tiles.h"

// One number for a pair of coordinates: Szudzik's pairing function, after folding the sign in.
static unsigned Pair(int x, int y) {
  unsigned a = x < 0 ? -2 * x - 1 : 2 * x;
  unsigned b = y < 0 ? -2 * y - 1 : 2 * y;
  return a >= b ? a * a + a + b : b * b + a;
}

CTileSprite *CTileSprites::Overlay(int ground, unsigned corner) {
  if ((unsigned)ground < 4 && corner < 4) return overlays[ground][corner];
  return 0;
}

CTileSprite *CTileSprites::Overlay2(int ground, unsigned corner) {
  if ((unsigned)ground < 4 && corner < 4) {
    if (overlays2[ground][corner]) return overlays2[ground][corner];
    return overlays[ground][corner];
  }
  return 0;
}

CTileSprite *CTileSprites::Ground(int type, const GridPoint &position) {
  unsigned n = Pair(position.x, position.y);
  return ground[type][n % ground[type].size()];
}

CTileSprite *CTileSprites::Terrain(int type, unsigned picture) {
  if (terrain[type].empty()) return 0;
  size_t i = rand() % terrain[type][picture].size();
  return terrain[type][picture][i];
}

CTileSprite *CTileSprites::Special(int type, unsigned picture) { return special[type][picture]; }

CTileSprite *CTileSprites::Special2(int type, unsigned picture) {
  if (picture < special2[type].size()) return special2[type][picture];
  return special[type][picture];
}
