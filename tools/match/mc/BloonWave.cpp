// A wave of bloons. The class name is in the binary, member names are ours.
// NEAR  0x8e6540 _ZN10CBloonWave5ResetEv
// MATCH 0x8e655c _ZN10CBloonWave6UpdateERKf
#include "mc_min.h"

struct WaveTiming {
  int count;
  float start;
};

class CBloonWave {
public:
  void Reset();
  void Update(const float &dt);
  // By value: the original loads both fields as one word.
  void Restart(WaveTiming t) {
    left = t.count;
    timer = -t.start;
  }
  void SpawnBloon();           // 0x8e65a4

  char pad0[0x10];
  WaveTiming timing;           // +0x10
  char pad18[8];
  int left;                    // +0x20
  float interval;              // +0x24
  float timer;                 // +0x28
};

void CBloonWave::Reset() {
  Restart(timing);
}

void CBloonWave::Update(const float &dt) {
  timer += dt;
  if (timer >= interval) {
    SpawnBloon();
    timer -= interval;
  }
}
