// What the boss bloons do as they lose health. The class names are in the binary.
#pragma once
#include "bloon.h"

class CBloonAbility {
public:
  CBloonAbility(BattleSystems *systems, CBloon *bloon, unsigned type);  // 0x8fb5cc
  virtual ~CBloonAbility();
  virtual void Update(const float &dt) = 0;
  virtual void vf3() = 0;
  virtual void vf4() {}

  CBloon *bloon;               // +0x8
  BattleSystems *systems;      // +0x10
  unsigned type;               // +0x18
};

class CSpawnBloonAbility : public CBloonAbility {
public:
  CSpawnBloonAbility(BattleSystems *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<int> types);  // 0x8ff538
  virtual ~CSpawnBloonAbility();
  virtual void Update(const float &dt);
  virtual void vf3() {}

  float health;                // +0x1c, when it was made
  float maxHealth;             // +0x20
  int count, left;             // +0x24
  std::vector<int> types;      // +0x30
};
class CStunTowersAbility : public CBloonAbility {
public:
  CStunTowersAbility(BattleSystems *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<float> radii);  // 0x8ff990
  virtual ~CStunTowersAbility();
  virtual void Update(const float &dt);
  virtual void vf3();
  char pad20[0x88];
};
class CSlowTowersAbility : public CBloonAbility {
public:
  CSlowTowersAbility(BattleSystems *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<float> radii, std::vector<float> times);  // 0x8fe3c0
  virtual ~CSlowTowersAbility();
  virtual void Update(const float &dt);
  virtual void vf3();
  char pad20[0x78];
};
class CShieldAbility : public CBloonAbility {
public:
  CShieldAbility(BattleSystems *systems, CBloon *bloon, unsigned type, int count,
                 std::vector<float> shields);  // 0x8fb5f4
  virtual ~CShieldAbility();
  virtual void Update(const float &dt);
  virtual void vf3();
  char pad20[0xe8];
};

float BossHealth(int round, unsigned type);  // 0x70f23c
