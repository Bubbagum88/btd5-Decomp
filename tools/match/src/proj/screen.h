// The screen and the scale of the game on it. Class name is in the binary, member names are ours.
#pragma once
#include <string>
#include "vec2.h"

class CScreen {
public:
  CScreen()
      : unknown0(480), unknown4(320), unknown8(480), unknownc(320), unknown14(16.0f / 9), unknown18(4.0f / 3), unknown1c(1.43f),
        unknown20(4.0f / 3), unknown24(7), unknown28(0), unknown2c(1), scale(1), unknown34(1), unknown38(1), unknown3c(0),
        unknown4c(512), safeLeft(0), safeRight(0), safeTop(0), safeBottom(0), hasSafeArea(false) {}
  static CScreen *Instance();   // 0x7a4e2c

  int unknown0, unknown4, unknown8, unknownc;
  int largestTexture;           // +0x10
  float unknown14, unknown18, unknown1c, unknown20;
  float unknown24;
  float unknown28;
  float unknown2c;
  float scale;                  // +0x30, pixels of the screen per pixel of the game
  float unknown34, unknown38;
  int unknown3c;
  int unknown40;
  int width, height;            // +0x44
  int unknown4c;
  float safeLeft, safeRight;    // +0x50, parts of the screen that a cut-out or rounded corners take
  float safeTop, safeBottom;    // +0x58
  bool hasSafeArea;             // +0x60
};
