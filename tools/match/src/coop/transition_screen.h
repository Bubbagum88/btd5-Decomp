// The way from one menu to another. STransitionScreenData, ITransitionLoader and CTransitionScreen are in the binary,
// the member names are ours.
#pragma once
#include "../hud/base_screen.h"

class CGameSystemPointers;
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
