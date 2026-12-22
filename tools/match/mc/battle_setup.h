// What a tile battle is started with. SGameScreenPacket, SMonkeyCityRoundsData and SRoundMods
// are in the binary, the rest is ours.
#pragma once
#include <string>
#include <vector>
#include "buildings.h"
#include "json_reader.h"
#include "round_generator.h"
#include "tile_grid.h"

enum BattleSource { kTileBattle = 1, kBeaconBattle = 2, kCustomBattle = 3 };

// The screen with the city map.
struct CityScreen {
  GridPoint TappedTile() const { return GridPoint(tapX / (float)grid->tileSize, tapY / (float)grid->tileSize); }

  char pad0[0x158];
  GameSystems *systems;             // +0x158
  char pad160[0xd0];
  union {
    CityState *city;                // +0x230
    CTileGrid *grid;                // the same object
  };
  char pad238[0x5b8];
  int tapX, tapY;                   // +0x7f0, pixels
};

struct SGameScreenPacket {
  char pad0[8];
  int captureTier;                  // +8
  int gameMode;                     // +0xc, 1 = Apopalypse
  char pad10[0x50];
  int theme;                        // +0x60
  bool contested;                   // +0x64
  int contestedRounds;              // +0x68
  bool endless, boss;               // +0x6c
  std::vector<std::string> modeFiles;  // +0x70
  std::string track;                // +0x88
  char pada0;
  bool unknowna1;                   // +0xa1
  char pada2[0x7e];
  json_spirit::mObject rules;       // +0x120
};

// A battle that is not on the map.
struct CustomBattle {
  int special;                      // -1 = none
  std::string track;                // +8
  int theme;                        // +0x20, 16 = pick one
  float difficulty;                 // +0x24
};

struct SpecialMission {
  int id;
  int difficulty;
  int maxBloon;
  int theme;
  ObfuscatedInt cash;               // +0x10, negative = as usual
  ObfuscatedInt extraCash;          // +0x20
  std::string rules;                // +0x30, JSON members for Rules
  SRoundMods mods;                  // +0x48
};

struct TowerCostModifier {
  std::string tower;
  float factor;
};
struct BattleTerrain {
  char pad0[0xd8];
  std::vector<TowerCostModifier> costModifiers;  // +0xd8
  std::vector<std::string> lockedTowers;         // +0xf0
};
struct BattleTerrains {
  const BattleTerrain *Get(int i) const { return i == -1 ? 0 : list[i]; }
  void *unknown0;
  const BattleTerrain *list[31];    // +0x8
  int beacon;                       // +0x100, the terrain of the Bloon Beacon
};
int TerrainTypeFromString(const std::string &name);  // 0x8618ac

#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct ContestedAttack {
  char pad0[0x38];
  int rounds;                       // +0x38
  char pad3c[0x14];
};
// The tile of a contested territory.
class ContestedManager {
public:
  int GetRoundsToBeat() const;                        // 0x732bc0
  json_spirit::mObject GetRounds();                   // 0x734ca8
  void SetRounds(const json_spirit::mObject &rounds); // 0x735078
  const ContestedAttack *BestAttack() const { return bestAttack >= 0 ? &attacks[bestAttack] : 0; }
  void Load();                                        // 0x734dd0
  void Save();                                        // 0x7350b4
  std::string GetTrack() const { return track; }

  GameSystems *systems;
  char pad8[0x10];
  int level;                        // +0x18
  char pad1c[0x34];
  std::string track;                // +0x50
  unsigned seed;                    // +0x68
  char pad6c[0x3c];
  ContestedAttack *attacks;         // +0xa8
  char padb0[0x10];
  int bestAttack;                   // +0xc0, -1 = none
  char padc4[0x54];
  json_spirit::mObject rounds;      // +0x118
};
