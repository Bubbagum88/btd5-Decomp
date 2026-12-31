// A round: its waves of bloons. The class name is in the binary, method names are ours.
// MATCH 0x4ab130 _GLOBAL__sub_I_Round.cpp
// MATCH 0x4ab26c _ZN6CRoundC2Ev
// MATCH 0x4ab284 _ZN6CRoundD2Ev
// MATCH 0x4ab30c _ZNK6CRound11GetDurationEv
// MATCH 0x4ab350 _ZNK6CRound6IsDoneEv
// MATCH 0x4ab3b0 _ZN6CRound3AddEP10CBloonWavei
// MATCH 0x4ab4c4 _ZN6CRound6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "round.h"

CRound::CRound() : spawnCount(0) {}

CRound::~CRound() {
  for (size_t i = 0; i < waves.size(); ++i) delete waves[i];
}

// Time at which the last wave ends.
float CRound::GetDuration() const {
  if (waves.size() == 0) return 0;
  float end = 0;
  for (size_t i = 0; i < waves.size(); ++i) {
    float e = waves[i]->info.start + waves[i]->info.duration;
    end = end > e ? end : e;
  }
  return end;
}

bool CRound::IsDone() const {
  for (size_t i = 0; waves.size() > i; ++i)
    if (waves[i]->info.count > 0) return false;
  return true;
}

void CRound::Add(CBloonWave *wave, int bloons) {
  if (!wave) return;
  waves.push_back(wave);
  spawnCount += bloons;
}

void CRound::Update(const float &dt) {
  for (size_t i = 0; i < waves.size(); ++i) waves[i]->Update(dt);
}
