// What a menu hands to the game screen. SGameScreenPacket is in the binary, member names are ours. src/boss/ has the whole class.
#pragma once
#include <boost/optional.hpp>
#include <string>
#include <vector>
#include "../hud/base_screen.h"

// What the other player brings into a co-op game.
struct SPartnerInfo {
  std::string name;
  float cash;                                      // +0x18, sent to this player
  int freeplayDecision;                            // +0x1c
  void *unknown20;
  std::vector<std::string> specialties;            // +0x28
  std::vector<unsigned> specialtyLevels;                // +0x40
  std::vector<std::string> premiumUpgrades;        // +0x58
  std::vector<std::string> labs;                   // +0x70
  std::vector<unsigned> labValues;                      // +0x88
  unsigned long unknowna0;                         // +0xa0
};
struct SGameScreenPacket : public IScreenData {
  struct Event {
    std::string id;
    int cycle;                                     // -1 = none
  };
  SGameScreenPacket();                             // 0x41dba4
  virtual ~SGameScreenPacket();                    // 0x41dec4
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
  int inviteService;                               // +0x1b0, EInviteService
  SPartnerInfo partner;                            // +0x1b8
  class CBaseTower *hero;                          // +0x260
  char pad268[0x18];
};
static_assert(sizeof(SGameScreenPacket) == 0x280, "layout");
