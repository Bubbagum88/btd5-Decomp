// What the battle hands to the screens after it. SWinScreenData is in the binary, member names are ours.
#pragma once
#include "../hud/base_screen.h"

struct SWinScreenData : public IScreenData {
  SWinScreenData()
      : unknown8(0), unknown10(0), unknown18(0), unknown20(0), unknown28(0), unknown2c(true), unknown2d(false), unknown2e(false),
        unknown30(0), unknown38(false), unknown40(0), unknown48(1), unknown4c(0), unknown50(1) {}
  virtual ~SWinScreenData() {}
  void *unknown8, *unknown10, *unknown18, *unknown20;
  int unknown28;
  bool unknown2c, unknown2d, unknown2e;
  void *unknown30;
  bool unknown38;
  void *unknown40;
  float unknown48;
  float unknown4c;
  float unknown50;
};
static_assert(sizeof(SWinScreenData) == 0x58, "layout");
