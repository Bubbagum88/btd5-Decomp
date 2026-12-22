// The random numbers of the terrain generator. The class name is in the binary.
#pragma once
#include <stdio.h>
#include "mc_min.h"

// Park and Miller's generator with multiplier 16807.
class CRndm {
public:
  CRndm(int s) : log(false) { Seed(s); }
  void Seed(int s) {
    seed = s;
    state = s;
    draws = 0;
  }
  int Next() {
    state = (unsigned long)state * 16807 % 0x7fffffff;
    ++draws;
    if (log) printf("Rnd Num: %u \n", state);
    return state;
  }
  int seed;
  unsigned state;
  int draws;
  bool log;
};
