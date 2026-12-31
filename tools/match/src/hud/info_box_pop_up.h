// What the pop-up with a title, a text and up to two buttons shows. SInfoBoxPopUpData is in the binary, member names are ours.
#pragma once
#include "base_screen.h"
#include "colour.h"
#include "positionable.h"

class IButtonDelegate;

struct SInfoBoxPopUpData : public IScreenData {
  SInfoBoxPopUpData();                             // 0x674788
  virtual ~SInfoBoxPopUpData() {}                  // 0x59a354
  int title;                                       // +0x8, number of a text
  CColour colour;
  std::string unknown10, closeButton;              // +0x28, the name of the button that closes it
  int text;                                        // +0x40, number of a text
  CColour textColour;
  bool hasButton;                                  // +0x48
  std::string buttonText;                          // +0x50
  IButtonDelegate *delegate;                       // +0x68, of the button
  std::string buttonName;                          // +0x70
  Vec2 buttonAt;                                   // +0x88
  CBasePositionableObject *icon;                   // +0x90, either this one or `icons`
  std::vector<CBasePositionableObject *> icons;    // +0x98
  unsigned textWidth;                              // +0xb0, 0 = the usual one, this and the next three are guesses
  float textScale;
  Vec2 textOffset;                                 // +0xb8
  int textAlign;                                   // +0xc0
  std::string titleText, bodyText;                 // +0xc8, instead of the numbers if not empty
  std::vector<std::string> textures;               // +0xf8, that it needs
};
// The pop-up that sells for real money. The class name is in the binary.
struct SShopPopUpData : public SInfoBoxPopUpData {
  int kind;                                        // +0x110, 0 = Monkey Money, 1 = tokens, 2 = cash and lives
  bool unknown114;
};
