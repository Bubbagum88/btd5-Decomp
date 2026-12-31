// One wave of a round: some bloons of one kind at even intervals. The class names
// are in the binary, member names are ours.
#pragma once
#include "mc_min.h"

struct CGameSystemPointers;

struct SWaveInfo {
  SWaveInfo() {}
  SWaveInfo(unsigned b, bool c, bool r, unsigned n, float s, float d) {
    bloon = b;
    count = n;
    start = s;
    camo = c;
    regen = r;
    duration = d;
  }
  unsigned bloon;
  bool camo, regen;
  unsigned count;
  float start, duration;
};

class CBloonWave {
public:
  CBloonWave(const SWaveInfo &info, CGameSystemPointers *const systems);
  ~CBloonWave();
  void Update(const float &dt);
  void SpawnBloon();

  CGameSystemPointers *systems;
  SWaveInfo info;              // +0x8, count goes down
  float interval;              // +0x1c
  float timer;                 // +0x20
};
