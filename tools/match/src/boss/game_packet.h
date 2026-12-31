// What a menu hands to the game screen and the way there. SGameScreenPacket, STransitionScreenData, ITransitionLoader and
// CTransitionScreen are in the binary, the member names are ours.
#pragma once
#include <boost/optional.hpp>
#include <string>
#include <vector>
#include "../spawner/base_screen.h"
#include "special_events.h"

struct SGameScreenPacket : public IScreenData {
  SGameScreenPacket();                             // 0x41dba4
  virtual ~SGameScreenPacket();                    // 0x41dec4
  int difficulty;                                  // +0x8
  int kind;                                        // +0xc, 3 = no real game
  int mode;                                        // +0x10, 5 = boss
  char pad14[0x5c];
  std::vector<std::string> modes;                  // +0x70, files in GameModeDefinitions
  std::string track;                               // +0x88
  bool unknowna0, unknowna1, unknowna2, unknowna3, unknowna4;
  int unknowna8;
  int boss;                                        // +0xac
  char padb0[0x268 - 0xb0];
  json_spirit::mObject extraRules;                 // +0x268
};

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
