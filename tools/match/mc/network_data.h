// What two games in a battle against another player send each other. Class names are in the binary,
// other names are ours.
#pragma once
#include "game_screen.h"

#pragma GCC visibility push(default)
struct SOpponentSyncRetrieved : SNetworkEventData { int health; };                    // +0xc
struct SHostStartingARound : SNetworkEventData {
  unsigned roundSeed;                 // +0xc
  unsigned towerSeed;                 // +0x10
  double time;                        // +0x18, of the sender's battle
};
struct SRequestFastForward : SNetworkEventData { bool on; };
struct SFastForward : SNetworkEventData {
  bool on;                            // +0xc
  bool sticks;                        // also for the next rounds
};
struct SOpponentRoundComplete : SNetworkEventData { unsigned round; };
struct SOpponentBuiltATower : SNetworkEventData {
  int id;                             // +0xc
  unsigned long type;                 // +0x10
  CVec2 at;                            // +0x18, from the middle of the map
  unsigned seed;                      // +0x20
  double time;                        // +0x28, when it is done
  std::vector<int> made;              // +0x30, ids of its aircraft
};
struct SOpponentConfirmBuiltATower : SNetworkEventData {
  int id;
  double time;
};
struct SOpponentSoldATower : SNetworkEventData { int id; };
struct SOpponentUpgradedATower : SNetworkEventData {
  int id;
  short upgrades[2];                  // +0x10
  unsigned seed;                      // +0x14
};
struct SOpponentTowerTargetModeChanged : SNetworkEventData { int id, mode; };
struct SOpponentFlightPathChanged : SNetworkEventData { int id, path; };
struct SOpponentUsedAbility : SNetworkEventData {
  int id;
  unsigned slot;                      // +0x10
  bool aircraft;                      // +0x14
};
struct SOpponentTargetPositionChanged : SNetworkEventData {
  int id;
  CVec2 at;                            // +0x10, from the tower
};
struct SOpponentMovementPositionChanged : SNetworkEventData {
  int id;
  CVec2 at;
};
struct SOpponentPatrolPositionChanged : SNetworkEventData {
  int id;
  CVec2 a, b;
};
struct SOpponentRedeploy : SNetworkEventData {
  int id, carried;
  CVec2 at;                            // +0x14
};
struct SOpponentOverclock : SNetworkEventData {
  int id;
  CVec2 at;
};
struct SOpponentCollectedCollectable : SNetworkEventData {
  int id;
  CVec2 at;
  bool aircraft;                      // +0x18
};
struct SAllyGaveMoney : SNetworkEventData { double money; };
struct SAllySentMoneyUpdate : SNetworkEventData {
  SAllySentMoneyUpdate() : SNetworkEventData(39) {}
  double money;
};
struct SAllyFreeplayDecision : SNetworkEventData { int decision; };
struct SGameNetTick : SNetworkEventData {
  SGameNetTick() : SNetworkEventData(42) {}
  struct Aim {
    int id;
    CVec2 offset;
  };
  double money;                       // +0x10
  std::vector<Aim> aims, homes;       // +0x18, of towers and aircraft
};
#pragma GCC visibility pop
