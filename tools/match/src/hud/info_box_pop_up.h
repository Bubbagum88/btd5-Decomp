// What the pop-up with a title, a text and up to two buttons shows. SInfoBoxPopUpData is in the binary, member names are ours.
#pragma once
#include "base_screen.h"
#include "colour.h"

struct SInfoBoxPopUpData : public IScreenData {
  SInfoBoxPopUpData();                             // 0x674788
  virtual ~SInfoBoxPopUpData();                    // 0x59a354
  int title;                                       // +0x8, number of a text
  CColour colour;
  void *unknown10[6];
  int text;                                        // +0x40, number of a text
  void *unknown48[9];
  void *unknown90;
  void *unknown98[15];
};
