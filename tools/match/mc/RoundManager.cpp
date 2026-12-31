// The battle's round counter. Event and bonus class names are in the binary, the rest is ours.
// MATCH 0x7676e8 _ZN12RoundManagerC2Ev
// MATCH 0x767918 _ZN12RoundManagerD2Ev
// MATCH 0x7679b4 _ZN12RoundManager5ClearEv
// MATCH 0x767aac _ZNK12RoundManager6IsDoneEv
// MATCH 0x767ac0 _ZN12RoundManager8SetRoundEi
// MATCH 0x767c14 _ZN12RoundManager7AddNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x767e1c _ZN12RoundManager6UpdateERKf
// MATCH 0x767e3c _ZN12RoundManager5BeginEb
// MATCH 0x767edc _ZN12RoundManager10SetBonusesEb
// MATCH 0x7681a8 _ZN12RoundManager9NextRoundEv
// MATCH 0x7681e8 _ZN12RoundManager10StartRoundERKi
// MATCH 0x7685bc _ZN19CRoundLoaderFactory6CreateENSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEES7_
// MATCH 0x7687f0 _ZN19CRoundLoaderFactory6CreateENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x76891c _ZNK12RoundManager8HasBloonEi
// MATCH 0x768930 _ZNK12RoundManager8HasRegenEv
// MATCH 0x768944 _ZNK12RoundManager7HasCamoEv
// MATCH 0x7689a4 _ZN14CRoundSetEventD0Ev
// MATCH 0x7689a8 _ZN11CRoundBonusD2Ev
// MATCH 0x7689ac _ZN11CRoundBonusD0Ev
// MATCH 0x7689b0 _ZN18CRoundStartedEventD0Ev
#include <stdlib.h>
#include "round_manager.h"

RoundManager::RoundManager()
    : spawner(0), unknown28(0), random(0), round(0), spawnCount(0), duration(0), running(false),
      unknown69(false), cratesUsed(0), unknown70(""), extraTowers(1), unknown8c(0) {
  srand(g_clock.now);
  random = new CRndm(rand());
}

RoundManager::~RoundManager() { Clear(); }

void RoundManager::Clear() {
  if (spawner) {
    delete spawner;
    spawner = 0;
  }
  names.clear();
  running = false;
  for (std::map<unsigned, CRoundBonus *>::iterator it = bonuses.begin(); it != bonuses.end(); ++it) {
    if (it->second) {
      delete it->second;
      it->second = 0;
    }
  }
  bonuses.clear();
  unknown69 = false;
  cratesUsed = 0;
}

bool RoundManager::IsDone() const { return spawner ? spawner->IsDone() : true; }

void RoundManager::SetRound(int r) {
  round.Set(r);
  CRoundSetEvent *e = new CRoundSetEvent(r);
  systems->bus->Send(e);
  spawnCount = spawner ? spawner->spawnCount : 0;
  duration = spawner ? spawner->GetDuration() : 0;
}

void RoundManager::AddName(const std::string &name) {
  for (size_t i = 0; i < names.size(); ++i)
    if (names[i] == name) return;
  names.push_back(name);
}

void RoundManager::Update(const float &dt) {
  if (!systems->state->paused && spawner) spawner->Update(dt);
}

void RoundManager::Begin(bool startListeners) {
  systems->loader->cache.clear();
  SetBonuses(startListeners);
}

void RoundManager::SetBonuses(bool startListeners) {
  if (startListeners) {
    std::vector<CRoundListener *> listeners = systems->rules->listeners;
    for (unsigned i = 0; i < listeners.size(); ++i) listeners[i]->Start();
  }
  const std::map<unsigned, CInventoryTowerRoundBonus *> &from = systems->rules->bonuses;
  for (std::map<unsigned, CInventoryTowerRoundBonus *>::const_iterator it = from.begin(); it != from.end(); ++it)
    bonuses[it->first] = new CInventoryTowerRoundBonus(*it->second);
}

void RoundManager::NextRound() { StartRound(round.Get() + 1); }

void RoundManager::StartRound(const int &r) {
  if (r < 0) return;
  CRoundLoaderFactory *loader = systems->loader;
  loader->round = r;
  const int now = r;
  std::map<unsigned, CRoundBonus *>::iterator it = bonuses.begin(), end = bonuses.end();
  for (; it != end; ++it)
    if (now % it->first == 0) it->second->Apply();
  CRound *next = loader->Create(rounds, "Generator.rounds");
  if (!next) next = loader->Create("Generator.rounds");
  if (next) {
    delete spawner;
    spawner = next;
    round.Set(r);
  } else {
    loader->round = round.Get();
  }
  duration = spawner ? spawner->GetDuration() : 0;
  spawnCount = spawner ? spawner->spawnCount : 0;
  running = true;
  CRoundStartedEvent *e = new CRoundStartedEvent(round.Get(), duration);
  systems->bus->Send(e);
}

CRound *CRoundLoaderFactory::Create(json_spirit::mObject rounds, std::string file) {
  RoundDefinition *definition = Parse(rounds, file);
  return definition ? Build(definition) : 0;
}

CRound *CRoundLoaderFactory::Create(std::string file) {
  RoundDefinition *definition = Load(file);
  return definition ? Build(definition) : 0;
}

bool RoundManager::HasBloon(int bloon) const { return spawner ? spawner->HasBloon(bloon) : false; }
bool RoundManager::HasRegen() const { return spawner ? spawner->HasRegen() : false; }
bool RoundManager::HasCamo() const { return spawner ? spawner->HasCamo() : false; }
