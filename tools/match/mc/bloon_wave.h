// One wave of a round: some bloons of one kind at even intervals. The class names
// are in the binary, member names are ours.
#pragma once
#include "mc_min.h"

struct CGameSystemPointers;

struct SWaveInfo {
  unsigned bloon;              // flag
  bool camo, regen;
  unsigned count;
  float start, duration;
  int unknown;                 // +0x14
};

class CBloonWave {
public:
  CBloonWave(const SWaveInfo &info, CGameSystemPointers *const systems);
  ~CBloonWave();
  void Reset();
  void Update(const float &dt);
  void SpawnBloon();

  CGameSystemPointers *systems;
  SWaveInfo info;              // +0x8
  unsigned left;               // +0x20
  float interval;              // +0x24
  float timer;                 // +0x28
};
