// What the pop-ups that ask something show. The class names are in the binary, member names are ours.
#pragma once
#include <string>
#include "base_screen.h"
#include "colour.h"

class IButtonDelegate;
struct SConfirmationScreenData : public IScreenData {
  SConfirmationScreenData() : delegate(0), unknown40(0), offset(0, 0), unknown4c(0, 0) {}
  SConfirmationScreenData(IButtonDelegate *d, const std::string &text, const std::string &title)
      : delegate(d), title(title), text(text), unknown40(0), offset(0, 0), unknown4c(0, 0) {}
  virtual ~SConfirmationScreenData() {}            // 0x59a314
  IButtonDelegate *delegate;
  std::string title, text;                         // +0x10
  int unknown40;                                   // 0 = yes and no, 1 = OK
  Vec2 offset;                                     // +0x44, moves the buttons
  Vec2 unknown4c;                                  // added to +0x34c of the pop-up
};
// What the pop-up asks before something is bought for Monkey Money.
struct SBuyPopupData : public IScreenData {
  SBuyPopupData(IButtonDelegate *d, bool u10, int u14, int u30, const std::string &p, void *u38, const std::string &t, bool u40)
      : delegate(d), unknown10(u10), unknown14(u14), price(p), unknown30(u30), unknown38(u38), unknown40(u40), text(t),
        unknown60(0) {}                            // 0x59a76c
  SBuyPopupData(IButtonDelegate *d, bool u10, int u14, int u30, const std::string &p, void *u38, void *u60, const std::string &s68,
                const CColour &c, const std::string &s88, bool u40)
      : delegate(d), unknown10(u10), unknown14(u14), price(p), unknown30(u30), unknown38(u38), unknown40(u40), unknown60(u60),
        unknown68(s68), colour(c), unknown88(s88) {}  // 0x6bf274
  virtual ~SBuyPopupData() {}                      // 0x59a860
  IButtonDelegate *delegate;
  bool unknown10;
  int unknown14;
  std::string price;                               // +0x18
  int unknown30;
  void *unknown38;
  unsigned char unknown40;                         // compared with 1 in CBuyPopup::Init, so not a bool there
  std::string text;                                // +0x48
  void *unknown60;
  std::string unknown68;
  CColour colour;                                  // +0x80
  std::string unknown88;
};
