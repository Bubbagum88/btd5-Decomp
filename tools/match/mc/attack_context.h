// The battle that is chosen on the city map, what it pays, and how it ended. CAttackContext and SAttackResults are in
// the binary, the other names are ours.
#pragma once
#include <map>
#include <string>
#include "mc_min.h"
#include "tile.h"

struct GameSystems;
struct SSpecialMissionDefinition;

enum BattleSource { kCityAttack = 0, kTileBattle = 1, kBeaconBattle = 2, kCustomBattle = 3 };

struct SAttackResults {
  SAttackResults()
      : skipped(false), won(false), roundsBeaten(0), unknown8(0), rounds(0), allRounds(0), unknown14(0) {
    memset(rest, 0, sizeof rest);
  }
  bool skipped, won;
  unsigned roundsBeaten;             // +0x4
  int unknown8;                     // +0x8, 0 = Bloonstones are paid too
  unsigned rounds, allRounds;       // +0xc
  int unknown14;
  std::map<int, int> unknown18;     // its types are not known
  char rest[0x54];                  // the first word is the source of the battle
};

// A battle against another player's city.
struct ContestedCity {
  char pad0[0x6c];
  int unknown6c;
};

class CTile;
struct RewardEvent;

// What a battle pays or costs (monkey-city/docs/rewards.md).
struct TileReward {
  TileReward()
      : cash(0), xp(0), bloonstones(0), bloontonium(0), honor(0), unknown50(0), unknown60(0), item(0), honorLoss(0), cashLoss(0),
        damage(0) {}                 // 0x67ecdc
  TileReward(const TileReward &o);   // 0x680970
  TileReward &operator+=(const TileReward &o);                         // 0x67ffec
  ObfuscatedUInt cash;             // +0x0
  ObfuscatedUInt xp;               // +0x10
  ObfuscatedUInt bloonstones;      // +0x20
  ObfuscatedUInt bloontonium;      // +0x30
  ObfuscatedUInt honor;            // +0x40
  ObfuscatedUInt unknown50, unknown60;
  unsigned item;                   // +0x70, one bit; 1 = a chest with city cash
  ObfuscatedUInt honorLoss;        // +0x74
  ObfuscatedUInt cashLoss;         // +0x84
  ObfuscatedUInt damage;           // +0x94, for buildings: the part of the cash loss that the city can't pay
};

class CAttackContext {
public:
  CAttackContext()
      : mission(0), source(0), position(-1, -1), track(""), trackDifficulty(0), captureTier(0), battlePick(3), unknown104(false),
        unknown108(0), beaconTheme(0), unknown110(true), endless(false), battleMode(1), played(true) { unknown148 = 0; }
  virtual ~CAttackContext() {}                         // 0x714af4
  void SetPosition(GridPoint p) {
    position.x = p.x;
    position.y = p.y;
  }
  void SetTrack(const std::string &t) { track = t; }
  void SetReward(TileReward r) { reward = r; }

  TileReward reward;                                   // +0x8
  const SSpecialMissionDefinition *mission;            // +0xb0, used once
  std::map<unsigned, int> unknownb8;
  int source;                                          // +0xd0, BattleSource
  GridPoint position;                                  // +0xd4
  std::string track;                                   // +0xe0
  float trackDifficulty;                               // +0xf8
  int captureTier;                                     // +0xfc
  int battlePick;                                      // +0x100
  bool unknown104;
  int unknown108;
  int beaconTheme;                                     // +0x10c
  bool unknown110;
  struct { std::map<int, int> a, b; } unknown118;
  union {
    int unknown148;
    struct { bool isSpecial, isEasiest, mvmExtraStrong, mvmRevenge; };  // of the tile, or of the attack by another player
  };
  bool endless, endless2;                              // +0x14c
  int battleMode;                                      // +0x150, 1 or a boss
  bool played;                                         // +0x154, false = no reward
};

TileReward RewardForTile(const GameSystems &systems, const CTile *tile);                             // 0x67e860
TileReward RewardForBattle(const GameSystems &systems, const CAttackContext &attack, const SAttackResults &results,
                           const ContestedCity &other, int cashPerRound);                              // 0x67f71c
TileReward operator+(TileReward &a, const TileReward &b);                                            // 0x67ffc0
