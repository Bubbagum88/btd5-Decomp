// A round of a battle: its waves. CRound is in the binary, the other names are ours.
// MATCH 0x8437a8 _ZN6CRoundC2Ev
// MATCH 0x8437c0 _ZN6CRoundD2Ev
// MATCH 0x84386c _ZNK6CRound11GetDurationEv
// MATCH 0x8438b0 _ZNK6CRound6IsDoneEv
// MATCH 0x8438f4 _ZN6CRound3AddEP10CBloonWavei
// MATCH 0x84395c _ZN6CRound6UpdateERKf
// MATCH 0x8439b4 _ZN6CRound5ResetEv
// MATCH 0x8439fc _ZNK6CRound8HasBloonEi
// MATCH 0x843a44 _ZNK6CRound8HasRegenEv
// MATCH 0x843a88 _ZNK6CRound7HasCamoEv
// MATCH 0x843acc _ZNSt6__ndk16vectorIP10CBloonWaveNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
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
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->left != 0) return false;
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

void CRound::Reset() {
  for (size_t i = 0; i < waves.size(); ++i) waves[i]->Reset();
}

bool CRound::HasBloon(int bloon) const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.bloon == bloon) return true;
  return false;
}

bool CRound::HasRegen() const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.regen) return true;
  return false;
}

bool CRound::HasCamo() const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.camo) return true;
  return false;
}
