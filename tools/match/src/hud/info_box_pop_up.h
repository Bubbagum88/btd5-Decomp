// What the pop-up with a title, a text and up to two buttons shows. SInfoBoxPopUpData is in the binary, member names are ours.
#pragma once
#include "base_screen.h"
#include "colour.h"

class IButtonDelegate;

struct SInfoBoxPopUpData : public IScreenData {
  SInfoBoxPopUpData();                             // 0x674788
  virtual ~SInfoBoxPopUpData() {}                  // 0x59a354
  int title;                                       // +0x8, number of a text
  CColour colour;
  std::string unknown10, unknown28;
  int text;                                        // +0x40, number of a text
  CColour unknown44;
  bool unknown48;
  std::string unknown50;
  IButtonDelegate *delegate;                       // +0x68
  std::string unknown70;
  void *unknown88;
  void *unknown90;
  std::vector<int> unknown98;
  void *unknownb0[3];
  std::string unknownc8, unknowne0;
  std::vector<std::string> unknownf8;
};
// The pop-up that sells for real money. The class name is in the binary.
struct SShopPopUpData : public SInfoBoxPopUpData {
  int kind;                                        // +0x110, 0 = Monkey Money, 1 = tokens, 2 = cash and lives
  bool unknown114;
};
