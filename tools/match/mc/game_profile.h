// The state of a battle: money, free towers, what is unlocked, how long it lasts. The class name and
// Load are in the binary, the other names are ours.
#pragma once
#include "bloon.h"
#include "tower_pool.h"
#include <map>
#include <string>
#include <vector>

// The version of the game, of a saved battle.
struct GameVersion {
  GameVersion(int v) {
    major = v / 10000;
    v -= major * 10000;
    minor = v / 100;
    patch = v - minor * 100;
  }
  int major, minor, patch;
};
class CGameProfile {
public:
  CGameProfile(BattleSystems *s);                  // 0x7eed8c
  ~CGameProfile();                                 // 0x7ef484
  int GetFreeTowers(unsigned long type) const;  // 0x7ef5a4
  void AddFreeTower(unsigned long type);    // 0x7ef60c
  void CountPlaced(unsigned long type);     // 0x7ef9e8
  void Count(unsigned what);                       // 0x7efdc0
  bool Load(bool unknown);                         // 0x7efdd4
  unsigned long GetAllowedType(const std::string &name) const;  // 0x7f3954, the Pro version only if it is researched
  void AddTime(const float &dt);                   // 0x7f3a34
  void AddMoney(double amount);                    // 0x7f4538
  void AddLives(int n);                            // 0xae32b0, below 0 = loses them
  void SpendMoney(double amount);                  // 0x7f45dc
  bool TakeFreeTower(unsigned long type);   // 0x7f469c
  bool TakeCrate();                                // 0x7f482c
  // Unless it was loaded, the numbers and towers come from `setup`.
  void Start(const std::string &a, const std::string &b, const std::string &c, int d, int e, int kind, const struct SGameSetup &setup,
             bool f);                              // 0x7f3c18

  void SetName(const std::string &n) { unknown1d8 = n; }
  bool IsInPool(unsigned long type) const { return pool.Contains(type); }
  int GetInPool(unsigned long type) const { return pool.GetAvailable(type); }

  BattleSystems *systems;
  bool loaded;                     // +0x8
  double time;                     // +0x10
  bool counts;                     // +0x18, the time
  GameVersion version;             // +0x1c
  std::string unknown28, unknown40, unknown58;
  int unknown70;
  int kind;                        // +0x74
  int unknown78;
  ObfuscatedInt health, livesLost;
  ObfuscatedDouble money;          // +0xa0
  ObfuscatedInt startRound;
  std::map<unsigned long, ObfuscatedUInt> freeTowers;  // +0xd0
  ObfuscatedInt crates;            // +0xe8
  std::map<unsigned long, ObfuscatedUInt> placedTowers;  // +0xf8, how many of each were ever placed
  int counts110[20];               // +0x110
  std::vector<std::string> unknown160;
  bool paused;                     // +0x178
  void SetTime(double t) { time = t; }
  void AddPlaced(CVec2 at) { placed.push_back(at); }
  std::vector<CVec2> placed;        // +0x180, where the player puts towers that a tower makes
  bool unknown198, unknown199;
  CTowerPool pool;                 // +0x1a0
  int side;                        // +0x1d0, of this player
  std::string unknown1d8;
  Opponent opponent;               // +0x1f0
};
