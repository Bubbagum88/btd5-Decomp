// What a menu hands to the game screen and the way there. SGameScreenPacket, STransitionScreenData, ITransitionLoader and
// CTransitionScreen are in the binary, the member names are ours.
#pragma once
#include <boost/optional.hpp>
#include <string>
#include <vector>
#include "../spawner/base_screen.h"
#include "special_events.h"

// What the other player brings into a co-op game.
struct SPartnerInfo {
  SPartnerInfo() : name(""), cash(0), freeplayDecision(0), unknown20(0), unknowna0(0) {}
  std::string name;
  float cash;                                      // +0x18, sent to this player
  int freeplayDecision;                            // +0x1c
  void *unknown20;
  std::vector<std::string> unknown28;
  std::vector<unsigned> unknown40;
  std::vector<std::string> premiumUpgrades;        // +0x58
  std::vector<std::string> labs;                   // +0x70
  std::vector<unsigned> labValues;                 // +0x88
  unsigned long unknowna0;                         // +0xa0, bits
};
struct SGameScreenPacket : public IScreenData {
  struct Event {
    std::string id;
    int cycle;                                     // -1 = none
  };
  SGameScreenPacket() {                            // 0x41dba4
    unknowna0 = true;
    mode = 0;
    unknowna8 = 0;
    side = 0;
    coop = false;
    unknown1b0 = 0;
    unknowna1 = false;
    unknowna2 = false;
    unknowna3 = false;
    unknowna4 = false;
    unknown188 = "";
    unknown1a0 = 0;
    unknown1a4 = 0;
    boss = 1;
    hero = 0;
    unknownb0 = "";
    unknownc8 = "";
    unknowne0 = 0;
    unknowne4 = 1;
    unknowne8 = -1;
    unknownec = 0;
    unknownf0.first = 0;
    unknownf0.second = 0;
    unknownf8 = 0;
    unknown100 = 0;
    preferredMonkey.id = "";
    preferredMonkey.cycle = -1;
    crucible.id = "";
    crucible.cycle = -1;
    mixNMatch.id = "";
    mixNMatch.cycle = -1;
    monkeyTeam.id = "";
    monkeyTeam.cycle = -1;
  }
  virtual ~SGameScreenPacket() {}                  // 0x41dec4
  int difficulty;                                  // +0x8
  int kind;                                        // +0xc, 3 = no real game
  int mode;                                        // +0x10, 5 = boss, 8 = a seasonal event's map
  boost::optional<unsigned long> allowedTowers;    // +0x18, one bit per type
  std::string unknown28, unknown40, unknown58;
  std::vector<std::string> modes;                  // +0x70, files in GameModeDefinitions
  std::string track;                               // +0x88
  bool unknowna0, unknowna1, unknowna2, unknowna3, unknowna4;
  int unknowna8;
  int boss;                                        // +0xac
  std::string unknownb0, unknownc8;
  int unknowne0, unknowne4, unknowne8, unknownec;
  std::pair<float, float> unknownf0;
  void *unknownf8;
  int unknown100;
  Event preferredMonkey, crucible, mixNMatch, monkeyTeam;  // +0x108
  std::string unknown188;                          // +0x188
  int unknown1a0, unknown1a4;                      // +0x1a0
  int side;                                        // +0x1a8, 0 = host
  bool coop;                                       // +0x1ac
  int unknown1b0;                                  // +0x1b0
  SPartnerInfo partner;                            // +0x1b8
  class CBaseTower *hero;                          // +0x260
  json_spirit::mObject extraRules;                 // +0x268
};
static_assert(sizeof(SGameScreenPacket) == 0x280, "layout");

class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
};
struct STransitionScreenData : public IScreenData {
  STransitionScreenData() : screen(0), data(0), time(6.0f), loader(0), unknown2c(false), unknown30(-1.0f), unknown34(true), unknown38(0) {}
  CBaseScreen *screen;                             // +0x8, the one to show
  IScreenData *data;                               // +0x10, for it
  float time;                                      // +0x18
  ITransitionLoader *loader;                       // +0x20
  int unknown28;
  bool unknown2c;
  float unknown30;
  bool unknown34;
  int unknown38;
};
class CTransitionScreen : public CBaseScreen {
public:
  CTransitionScreen(CGameSystemPointers *systems);  // 0x6f65bc
  char pad158[0x1f0 - 0x158];
};
class CScreenManager {
public:
  void Add(CBaseScreen *screen, IScreenData *data, float unknown, const int &flags);  // 0x75dcf4
};
CBaseScreen *CreateScreen(const std::string &name, int device, CGameSystemPointers *systems);  // 0x59bfd8
