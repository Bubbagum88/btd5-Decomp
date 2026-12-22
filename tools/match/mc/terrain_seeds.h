// The seeds of the map steps, all drawn from the seed of the city. Names are ours.
#pragma once
#include "mc_min.h"

struct TerrainSeeds {
  TerrainSeeds(unsigned seed);
  int Next(unsigned long &state) {
    state = state * 16807 % 0x7fffffff;
    return state + 1;
  }
  int City() const { return city; }
  int Noise() const { return noise; }
  int River() const { return river; }
  int Forest() const { return forest; }
  int Snow() const { return snow; }
  int Jungle() const { return jungle; }
  int Lakes() const { return lakes; }
  int Desert() const { return desert; }
  int Beautify() const { return beautify; }
  int Treasure() const { return treasure; }
  int Specials() const { return specials; }
  int Corrections() const { return corrections; }
  int Difficulty() const { return difficulty; }
  int VariantHints() const { return variantHints; }
  int city;
  int noise;
  int unused2;
  int river;
  int forest;
  int unused5;
  int snow;
  int jungle;
  int lakes;
  int desert;
  int beautify;
  int treasure;
  int specials;
  int unused13;
  int corrections;
  int difficulty;
  int variantHints;
  int unused17;
};
