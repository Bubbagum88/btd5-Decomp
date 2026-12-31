// The size of the screen, and how it relates to the sizes in the game's files. Names are ours.
#pragma once

struct ScreenSize {
  int width, height;
  char pad8[0x24];
  float scale;                 // +0x2c, from the units of the game's files
  char pad30[0x10];
  int device;                  // +0x40, 0 = phone, 1 = iPad
  int unknown44;               // a width
  char pad48[4];
  int wideWidth;               // +0x4c, name guessed
  char pad50[0x10];
  bool unknown60;
};
ScreenSize &GetScreenSize();   // 0x7a4e2c
