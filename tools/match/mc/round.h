// A round of a battle: all its waves. CRound is in the binary, the other names are ours.
#pragma once
#include <string>
#include <vector>
#include "bloon_wave.h"
#include "mc_min.h"

class CRound {
public:
  CRound();
  ~CRound();
  float GetDuration() const;
  bool IsDone() const;
  void Add(CBloonWave *wave, int bloons);
  void Update(const float &dt);
  void Reset();
  bool HasBloon(int bloon) const;
  bool HasRegen() const;
  bool HasCamo() const;

  std::vector<CBloonWave *> waves;
  int spawnCount;           // +0x18, bloons of all waves
  std::string hint;         // +0x20
};
