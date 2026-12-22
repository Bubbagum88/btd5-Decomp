// The spawner of the round in play. Names are ours.
#pragma once
#include <vector>
#include "mc_min.h"

struct SpawnGroup {
  char pad0[0x14];
  float start, length;      // +0x14
};

class CRoundSpawner {
public:
  float GetDuration() const;
  void Update();              // 0x84395c
  std::vector<SpawnGroup *> groups;
  int spawnCount;           // +0x18
};
