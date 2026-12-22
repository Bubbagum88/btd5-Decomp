// The battle's round counter. Names are ours.
// MATCH 0x767ac0 _ZN12RoundManager8SetRoundEi
// MATCH 0x767c14 _ZN12RoundManager7AddNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x767e1c _ZN12RoundManager6UpdateEv
// MATCH 0x7681a8 _ZN12RoundManager9NextRoundEv
#include <vector>
#include "game_event.h"
#include "round_spawner.h"

struct BattleState {
  char pad0[0x178];
  bool paused;              // +0x178
};

struct BattleSystems {
  char pad0[0xc8];
  EventBus *bus;            // +0xc8
  char padd0[0xe0];
  BattleState *state;       // +0x1b0
};

class RoundManager {
public:
  void SetRound(int round);
  void AddName(const std::string &name);
  void Update();
  void NextRound();
  void StartRound(const int &round);  // 0x7681e8

  BattleSystems *systems;
  CRoundSpawner *spawner;   // +0x8, null between battles
  std::vector<std::string> names;  // +0x10
  char pad28[0x28];
  ObfuscatedInt round;      // +0x50
  int spawnCount;           // +0x60
  float duration;           // +0x64
};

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

void RoundManager::Update() {
  if (!systems->state->paused && spawner) spawner->Update();
}

void RoundManager::NextRound() { StartRound(round.Get() + 1); }
