// The screen and the scale of the game on it. Class name is in the binary, member names are ours.
#pragma once
#include <string>
#include "vec2.h"

class CScreen {
public:
  CScreen()
      : width(480), height(320), unknown8(480), unknownc(320), unknown14(16.0f / 9), unknown18(4.0f / 3), unknown1c(1.43f),
        unknown20(4.0f / 3), unknown24(7), unknown28(0), unknown2c(1), scale(1), unknown34(1), unknown38(1), unknown3c(0),
        unknown4c(512), unknown50(0), unknown54(0), unknown58(0), unknown5c(0), unknown60(false) {}
  static CScreen *Instance();   // 0x7a4e2c

  int width, height;             // of the screen in game units, 480 x 320 at first
  int unknown8, unknownc;
  int unknown10;
  float unknown14, unknown18, unknown1c, unknown20;
  float unknown24;
  float unknown28;
  float unknown2c;
  float scale;                  // +0x30, pixels of the screen per pixel of the game
  float unknown34, unknown38;
  int unknown3c;
  int device;                   // +0x40, 0 = phone, 1 = tablet, by the names of the screens
  int unknown44[2];
  int unknown4c;
  int unknown50, unknown54;
  int unknown58, unknown5c;
  bool unknown60;
};

// Phones that are wide enough have the tower shop beside the map. A macro: with a function the code around it comes out different.
#define HAS_SIDE_BAR() \
  (CScreen::Instance()->device == 0 && \
   CScreen::Instance()->width / CScreen::Instance()->unknown2c >= CScreen::Instance()->unknown4c)
