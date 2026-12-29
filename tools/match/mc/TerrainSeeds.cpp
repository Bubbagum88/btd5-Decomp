// The seeds of the map steps. Names are ours.
// MATCH 0x875690 _ZN12TerrainSeedsC2Ej
#include "terrain_seeds.h"

TerrainSeeds::TerrainSeeds(unsigned seed) {
  if (seed) {
    city = seed;
  } else {
    do city = rand() % 0xffffffffu;
    while (city == 0);
  }
  unsigned long state = (unsigned)city;
  noise = Next(state);
  unused2 = Next(state);
  river = Next(state);
  forest = Next(state);
  unused5 = Next(state);
  snow = Next(state);
  jungle = Next(state);
  lakes = Next(state);
  desert = Next(state);
  beautify = Next(state);
  treasure = Next(state);
  specials = Next(state);
  unused13 = Next(state);
  corrections = Next(state);
  difficulty = Next(state);
  variantHints = Next(state);
  unused17 = Next(state);
}
