// The screen and the scale of the game on it. Class name is in the binary, member names are ours.
#pragma once

class CScreen {
public:
  static CScreen *Instance();   // 0x7a4e2c
  char pad0[0x30];
  float scale;                  // +0x30, pixels of the screen per pixel of the game
};
