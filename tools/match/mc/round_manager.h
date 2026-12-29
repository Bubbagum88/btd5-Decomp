// The battle's round counter. Event and bonus class names are in the binary, the rest is ours.
#pragma once
#include <string>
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
  void SetRounds(json_spirit::mObject r) { rounds = r; }
  std::string GetUnknown70() const { return unknown70; }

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
  int cratesUsed;           // +0x6c, from earlier tries at the tile
  std::string unknown70;
  int extraTowers, unknown8c;  // +0x88
  std::map<unsigned, CRoundBonus *> bonuses;  // +0x90, by how many rounds apart
};
