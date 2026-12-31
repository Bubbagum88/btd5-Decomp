// A picture button with a second picture and a text on it. CSpriteButtonExtra is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "sprite_button.h"
#include "text_object.h"

class CSpriteButtonExtra : public CSpriteButton {
public:
  CSpriteButtonExtra(float x, float y, void *unknown, CInput *input, const std::string &name, SSpriteInfo *info, bool scales);  // 0x51a748
  virtual ~CSpriteButtonExtra();                   // 0x51a7b0
  virtual void UpdateArea();                       // 0x51abd0
  virtual void Draw(bool withChildren);            // 0x51aac8
  virtual void Update(const float &dt);            // 0x51aa98

  void SetIcon(Vec2 offset, SSpriteInfo *info, Vec2 scale);  // 0x51a8ac
  void AddText(boost::shared_ptr<CFont> font, std::string s, Vec2 at, CColour colour, int anchorX, int anchorY);                       // 0x51a958
  void SetText(const std::string &s);              // 0x51aa80
  void SetAllScale(Vec2 s, bool withIcon);         // 0x51abd4
  void SetIconScale(Vec2 s);                       // 0x51ac20
  void SetVisible(bool on);                        // 0x51ac38
  void PlaceInCorner(int corner, bool narrow);     // 0x51ac50, 0 = top left, else top right
  CTextObject *GetText() { return text; }
  void PlaceInCorner();                            // 0x51ac5c

private:
  CSprite *icon;                                   // +0x240
  boost::shared_ptr<CFont> font;                   // +0x248
  void *unknown258;
  CTextObject *text;                               // +0x260
  Vec2 iconOffset;                                 // +0x268
  int corner;                                      // +0x270
  bool narrow;                                     // +0x274, in the part of the screen that a narrow layout uses
};
