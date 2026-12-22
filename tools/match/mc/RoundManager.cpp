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
#include <stdlib.h>
#include <map>
#include <vector>
#include <boost/unordered_map.hpp>
#include "game_event.h"
#include "json_reader.h"
#include "rndm.h"
#include "round_spawner.h"

struct BattleState {
  char pad0[0x178];
  bool paused;              // +0x178
};

struct RoundDefinition;

// Makes the spawner of a round from a rounds file or from rounds in memory.
class CRoundLoaderFactory {
public:
  virtual ~CRoundLoaderFactory();
  virtual RoundDefinition *Parse(json_spirit::mObject rounds, std::string file);
  virtual RoundDefinition *Load(std::string file);
  virtual void v4();
  virtual void v5();
  virtual CRoundSpawner *Build(RoundDefinition *definition);
  CRoundSpawner *Create(json_spirit::mObject rounds, std::string file);
  CRoundSpawner *Create(std::string file);

  char pad8[0x50];
  boost::unordered_map<std::string, void *> cache;  // +0x58
  char pad88[0x38];
  int round;                // +0xc0, the round to make
};

// Something that happens every so many rounds.
class CRoundBonus {
public:
  virtual ~CRoundBonus() {}
  virtual void Apply() = 0;
  void *a;                  // +0x8
};
#pragma GCC visibility push(default)
class CInventoryTowerRoundBonus : public CRoundBonus {
public:
  virtual ~CInventoryTowerRoundBonus();
  virtual void Apply();
  void *b;                  // +0x10
  int c;
};
#pragma GCC visibility pop

class CRoundListener {
public:
  virtual ~CRoundListener();
  virtual void Start();
};
struct RoundRules {
  char pad0[0x110];
  std::vector<CRoundListener *> listeners;                // +0x110
  std::map<unsigned, CInventoryTowerRoundBonus *> bonuses;  // +0x128
};

struct BattleSystems {
  char pad0[0xc8];
  EventBus *bus;            // +0xc8
  char padd0[0xa0];
  CRoundLoaderFactory *loader;  // +0x170
  char pad178[0x38];
  BattleState *state;       // +0x1b0
  RoundRules *rules;        // +0x1b8
};

class RoundManager {
public:
  RoundManager();
  ~RoundManager();
  void Clear();
  bool IsDone() const;
  void SetRound(int round);
  void AddName(const std::string &name);
  void Update(const float &dt);
  void Begin(bool startListeners);
  void SetBonuses(bool startListeners);
  void NextRound();
  void StartRound(const int &round);
  bool HasBloon(int bloon) const;
  bool HasRegen() const;
  bool HasCamo() const;

  BattleSystems *systems;
  CRoundSpawner *spawner;   // +0x8, null between battles
  std::vector<std::string> names;  // +0x10
  long unknown28;
  CRndm *random;            // +0x30
  json_spirit::mObject rounds;  // +0x38, made by the round generator
  ObfuscatedInt round;      // +0x50
  int spawnCount;           // +0x60
  float duration;           // +0x64
  bool running, unknown69;  // +0x68
  int unknown6c;
  std::string unknown70;
  long unknown88;
  std::map<unsigned, CRoundBonus *> bonuses;  // +0x90, by how many rounds apart
};

RoundManager::RoundManager()
    : spawner(0), unknown28(0), random(0), round(0), spawnCount(0), duration(0), running(false),
      unknown69(false), unknown6c(0), unknown70(""), unknown88(1) {
  srand(g_clock.seed);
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
  unknown6c = 0;
}

bool RoundManager::IsDone() const { return spawner ? spawner->IsDone() : true; }

void RoundManager::SetRound(int r) {
  round.Set(r);
  CRoundSetEvent *e = new CRoundSetEvent(r);
  systems->bus->Post(e);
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
  CRoundSpawner *next = loader->Create(rounds, "Generator.rounds");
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
  systems->bus->Post(e);
}

CRoundSpawner *CRoundLoaderFactory::Create(json_spirit::mObject rounds, std::string file) {
  RoundDefinition *definition = Parse(rounds, file);
  return definition ? Build(definition) : 0;
}

CRoundSpawner *CRoundLoaderFactory::Create(std::string file) {
  RoundDefinition *definition = Load(file);
  return definition ? Build(definition) : 0;
}

bool RoundManager::HasBloon(int bloon) const { return spawner ? spawner->HasBloon(bloon) : false; }
bool RoundManager::HasRegen() const { return spawner ? spawner->HasRegen() : false; }
bool RoundManager::HasCamo() const { return spawner ? spawner->HasCamo() : false; }
