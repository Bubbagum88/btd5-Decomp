// A wave of bloons. The class names, SWaveInfo and the constructor's signature are
// in the binary, member names are ours.
// MATCH 0x8e64d4 _ZN10CBloonWaveC2ERK9SWaveInfoP19CGameSystemPointers
// MATCH 0x8e6540 _ZN10CBloonWave5ResetEv
// MATCH 0x8e655c _ZN10CBloonWave6UpdateERKf
// MATCH 0x8e65a4 _ZN10CBloonWave10SpawnBloonEv
#include <string>
#include "logger.h"
#include "mc_min.h"

class CStatusEffect {
public:
  virtual ~CStatusEffect();
};
class CCamoStatusEffect : public CStatusEffect {
public:
  CCamoStatusEffect();                       // 0x901178
  char pad8[0x30];
};
class CRegenStatusEffect : public CStatusEffect {
public:
  CRegenStatusEffect();                      // 0x905834
  char pad8[0x70];
};
class CModifySpeedStatusEffect : public CStatusEffect {
public:
  CModifySpeedStatusEffect(float factor, float time, unsigned flag, bool on);  // 0x903d44
  char pad8[0x38];
};
#pragma GCC visibility push(default)
class CContestedTerritoryStatusEffect : public CModifySpeedStatusEffect {
public:
  CContestedTerritoryStatusEffect(float health, float speed)
      : CModifySpeedStatusEffect(speed, -1, 0x10000000, true), health(health), speed(speed) {}
  ~CContestedTerritoryStatusEffect();
  float health, speed;                       // +0x40
};
#pragma GCC visibility pop

class CBloon {
public:
  unsigned GetTypeFlag() const;                                  // 0x779c60
  void AddStatusEffect(CStatusEffect *effect, const bool &quiet);  // 0x779d08
  char pad0[0x29c];
  float health;
};

class BloonNames {
public:
  std::string Name(int group, int bloon) const;  // 0x69d620
};
class CBloonFactory {
public:
  CBloon *Create(const std::string &file);       // 0x6c2bb0
  char pad0[0xa0];
  BloonNames names;
};
class CBloonManager {
public:
  virtual ~CBloonManager();
  virtual void Add(CBloon *bloon);
};
struct CRoundManager {
  char pad0[0x50];
  Obfuscated<int> round;
};
// The bloons of contested territory battles grow from startRound on.
struct ContestedRules {
  char pad0[0x298];
  int startRound;
  float healthPerRound, speedPerRound, ceramicHealth;
};
struct BattleSetup {
  char pad0[0x53c];
  bool contestedTerritory;
};
struct CGameSystemPointers {
  char pad0[0xe0];
  CBloonManager *bloons;       // +0xe0
  char pade8[0x10];
  CRoundManager *rounds;       // +0xf8
  char pad100[0x68];
  CBloonFactory *factory;      // +0x168
  char pad170[0x30];
  ContestedRules *contested;   // +0x1a0
  char pad1a8[0x28];
  BattleSetup *setup;          // +0x1d0
};

struct SWaveInfo {
  int bloon;
  bool camo, regen;
  unsigned count;
  float start, duration;
  int unknown;                 // +0x14
};

class CBloonWave {
public:
  CBloonWave(const SWaveInfo &info, CGameSystemPointers *const systems);
  void Reset();
  void Update(const float &dt);
  void SpawnBloon();

  CGameSystemPointers *systems;
  SWaveInfo info;              // +0x8
  unsigned left;               // +0x20
  float interval;              // +0x24
  float timer;                 // +0x28
};

CBloonWave::CBloonWave(const SWaveInfo &info, CGameSystemPointers *const systems)
    : systems(systems), info(info), interval(0) {
  Reset();
  if (this->info.count != 0)
    interval = this->info.duration / this->info.count;
  else
    Logger::Get().Log("Game/Objects/Waves/BloonWave.cpp", __PRETTY_FUNCTION__, 35,
                      "Wave has been told to spawn 0 bloons");
}

void CBloonWave::Reset() {
  left = info.count;
  timer = -info.start;
}

void CBloonWave::Update(const float &dt) {
  timer += dt;
  if (timer >= interval) {
    SpawnBloon();
    timer -= interval;
  }
}

void CBloonWave::SpawnBloon() {
  if (!systems || left == 0) return;
  --left;
  std::string name = systems->factory->names.Name(0, info.bloon);
  CBloon *bloon = systems->factory->Create(name + ".bloon");
  if (!bloon) return;
  if (info.camo) bloon->AddStatusEffect(new CCamoStatusEffect, false);
  if (info.regen) bloon->AddStatusEffect(new CRegenStatusEffect, false);
  if (systems->setup->contestedTerritory) {
    const ContestedRules *rules = systems->contested;
    if (systems->rounds->round.Get() >= rules->startRound) {
      int rounds = systems->rounds->round.Get() + 1 - rules->startRound;
      float health = 1, speed = 1;
      if (bloon->GetTypeFlag() == 0x800) {
        health = rules->ceramicHealth / bloon->health;
      } else if (bloon->GetTypeFlag() >= 0x1000) {
        health = rounds * rules->healthPerRound + 1;
        speed = rounds * rules->speedPerRound + 1;
      }
      bloon->AddStatusEffect(new CContestedTerritoryStatusEffect(health, speed), false);
    }
  }
  systems->bloons->Add(bloon);
}
