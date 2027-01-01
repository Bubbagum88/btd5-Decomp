// What a tile battle is started with. SGameScreenPacket, SMonkeyCityRoundsData and SRoundMods
// are in the binary, the rest is ours.
#pragma once
#include <stdint.h>
#include <string>
#include <vector>
#include "attack_context.h"
#include "buildings.h"
#include "json_reader.h"
#include "round_generator.h"
#include "tile_grid.h"
#include "special_missions.h"


// The screen with the city map.
struct CityScreen {
  CVec2i TappedTile() const { return CVec2i(tapX / (float)grid->tileSize, tapY / (float)grid->tileSize); }

  char pad0[0xc8];
  CEventManager *bus;                    // +0xc8
  char padd0[0x88];
  GameSystems *systems;             // +0x158
  char pad160[0xd0];
  union {
    MonkeyCityWorld *city;                // +0x230
    CTileGrid *grid;                // the same object
  };
  char pad238[0x5b8];
  int tapX, tapY;                   // +0x7f0, pixels
  char pad7f8[0x30];
  boost::shared_ptr<SAttackResults> results;  // +0x828
  char pad838[0xf0];
  bool unknown928;
};

// Not traced. Only its size, and that it starts as zeros, are known.
struct PacketExtra {
  PacketExtra() { memset(this, 0, sizeof *this); }
  ~PacketExtra();                   // 0x7e9048
  void *data[13];
};

struct SGameScreenPacket {
  SGameScreenPacket() {
    unknowna0 = true;
    unknown10 = 0;
    unknowna1 = false;
    unknowna2 = false;
    side = 0;
    unknowna8 = false;
    theme = 0;
    contested = false;
    contestedRounds = 0;
    endless = false;
    boss = false;
    unknownb0 = 0;
  }
  virtual ~SGameScreenPacket();
  int captureTier;                  // +8
  int gameMode;                     // +0xc, 1 = Apopalypse
  int unknown10;
  std::string unknown18, unknown30, unknown48;
  int theme;                        // +0x60
  bool contested;                   // +0x64
  int contestedRounds;              // +0x68
  bool endless, boss;               // +0x6c
  std::vector<std::string> modeFiles;  // +0x70
  std::string track;                // +0x88
  bool unknowna0, unknowna1, unknowna2;  // +0xa0
  int side;                         // +0xa4, that this player has
  bool unknowna8;
  void *unknownb0;
  PacketExtra extra;                // +0xb8
  json_spirit::mObject rules;       // +0x120
};

// A battle that is not on the map.
struct CustomBattle {
  int special;                      // -1 = none
  std::string track;                // +8
  int theme;                        // +0x20, 16 = pick one
  float difficulty;                 // +0x24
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
// What beating a round of a contested territory pays, once.
struct ContestedMilestone {
  int round, cash, bloonstones, bonusSpins, redHotSpikes, towerBoosts, crates;
  int packs, ancientPacks, wildCardPacks;  // +0x1c, Monkey Knowledge packs, from city level 12
};
struct NKError;
struct NKMatch {  // only the first member is used here
  std::string id;
  NKMatch(const NKMatch &);
};
struct NKResponsePubsubUserReadChannelMessage {
  uint64_t time;             // +0, milliseconds
  char pad8[0x18];
  std::string name;          // +0x20, names guessed
  std::string text;          // +0x38
  char pad50[0x18];
  uint64_t type;             // +0x68
};
class CContestedTerritoriesManager {
public:
  int GetRoundsToBeat() const;                        // 0x732bc0
  json_spirit::mObject GetRounds();                   // 0x734ca8
  void SetRounds(const json_spirit::mObject &rounds); // 0x735078
  const ContestedAttack *BestAttack() const { return bestAttack >= 0 ? &attacks[bestAttack] : 0; }
  bool Load();                                        // 0x734dd0
  void Save();                                        // 0x7350b4
  template <class A> void Serialize(A &a, A &);
  void CreateMatchCallback(const NKError *error, NKMatch match);  // 0x731bc8
  void ProcessPubSubMessage(const NKResponsePubsubUserReadChannelMessage &message, const bool unknown);  // 0x733654
  void ReadHelloMessage(std::string name, std::string text, const bool unknown);   // 0x731fb8
  void ReadScoreMessage(std::string name, int score, uint64_t time, const bool unknown);  // 0x732600
  void JoinMatch();                                   // 0x731d1c, name guessed
  std::string GetTrack() const { return track; }
  std::string GetEventName() const { return eventName; }

  GameSystems *systems;
  char pad8;
  bool creatingMatch;               // +0x9
  char pada[0xe];
  int level;                        // +0x18
  char pad1c[0x1c];
  std::string matchId;              // +0x38
  std::string track;                // +0x50
  unsigned seed;                    // +0x68
  char pad6c[0x3c];
  std::vector<ContestedAttack> attacks;  // +0xa8
  int bestAttack;                   // +0xc0, -1 = none
  char padc4[0x1c];
  std::vector<ContestedMilestone> milestones;  // +0xe0
  char padf8[8];
  std::string eventName;            // +0x100
  json_spirit::mObject rounds;      // +0x118
};
