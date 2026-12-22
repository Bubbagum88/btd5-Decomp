// The spawner of the round in play. Names are ours.
// MATCH 0x8437a8 _ZN13CRoundSpawnerC2Ev
// MATCH 0x8437c0 _ZN13CRoundSpawnerD2Ev
// MATCH 0x84386c _ZNK13CRoundSpawner11GetDurationEv
// MATCH 0x8438b0 _ZNK13CRoundSpawner6IsDoneEv
// MATCH 0x8438f4 _ZN13CRoundSpawner3AddEP10CBloonWavei
// MATCH 0x84395c _ZN13CRoundSpawner6UpdateERKf
// MATCH 0x8439b4 _ZN13CRoundSpawner5ResetEv
// MATCH 0x8439fc _ZNK13CRoundSpawner8HasBloonEi
// MATCH 0x843a44 _ZNK13CRoundSpawner8HasRegenEv
// MATCH 0x843a88 _ZNK13CRoundSpawner7HasCamoEv
// MATCH 0x843acc _ZNSt6__ndk16vectorIP10CBloonWaveNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
#include "round_spawner.h"

CRoundSpawner::CRoundSpawner() : spawnCount(0) {}

CRoundSpawner::~CRoundSpawner() {
  for (size_t i = 0; i < waves.size(); ++i) delete waves[i];
}

// Time at which the last wave ends.
float CRoundSpawner::GetDuration() const {
  if (waves.size() == 0) return 0;
  float end = 0;
  for (size_t i = 0; i < waves.size(); ++i) {
    float e = waves[i]->info.start + waves[i]->info.duration;
    end = end > e ? end : e;
  }
  return end;
}

bool CRoundSpawner::IsDone() const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->left != 0) return false;
  return true;
}

void CRoundSpawner::Add(CBloonWave *wave, int bloons) {
  if (!wave) return;
  waves.push_back(wave);
  spawnCount += bloons;
}

void CRoundSpawner::Update(const float &dt) {
  for (size_t i = 0; i < waves.size(); ++i) waves[i]->Update(dt);
}

void CRoundSpawner::Reset() {
  for (size_t i = 0; i < waves.size(); ++i) waves[i]->Reset();
}

bool CRoundSpawner::HasBloon(int bloon) const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.bloon == bloon) return true;
  return false;
}

bool CRoundSpawner::HasRegen() const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.regen) return true;
  return false;
}

bool CRoundSpawner::HasCamo() const {
  for (size_t i = 0; i < waves.size(); ++i)
    if (waves[i]->info.camo) return true;
  return false;
}
