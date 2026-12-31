// Health of a boss.
// NEAR  0x70f23c _Z10BossHealthij
#include "mc_min.h"

// Read from the values the library sets up at start-up (function at 0x23ac0c).
static ObfuscatedFloat kHealth[] = {
    2000.f,   4000.f,   6000.f,   8000.f,   10000.f,  14000.f,  18000.f, 22000.f,
    28000.f,  36000.f,  48000.f,  64000.f,  84000.f,  108000.f, 136000.f, 170000.f,
    210000.f, 256000.f, 308000.f, 366000.f, 432000.f, 506000.f};
static ObfuscatedFloat kPerLevel = 8000.f;
static ObfuscatedFloat kVortex = 0.45f;
static ObfuscatedFloat kDreadbloon = 0.25f;  // it has a shield as well

float BossHealth(int level, unsigned type) {
  float health;
  if (level < 1)
    health = 1;
  else if (level < 22)
    health = kHealth[level - 1].Get();
  else {
    int over = level - 22;
    float base = kHealth[21].Get(), step = kPerLevel.Get();
    health = base + over * step;
  }
  if (type == 0x40000)
    health *= kVortex.Get();
  else if (type == 0x80000)
    health *= kDreadbloon.Get();
  return health;
}
