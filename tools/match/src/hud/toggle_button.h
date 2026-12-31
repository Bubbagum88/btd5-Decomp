// A button that stays on or off. CToggleButton is in the binary, the other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "sprite_button.h"

class CFont;

class CToggleButton : public CSpriteButton {
public:
  CToggleButton(CInput *input, IButtonDelegate *delegate, const std::string &name, SSpriteInfo *info, SSpriteInfo *icon,
                SSpriteInfo *onIcon, bool on, const Vec2 &at, const Vec2 &unknown);  // 0x51e5f8
  virtual ~CToggleButton();                        // 0x51e76c
  virtual void SetAnchor(int place);               // 0x51e9e4
  virtual void OnDeleteChildren();                 // 0x51e84c
  bool IsOn() const;                               // 0x51e974
  void SetOn(bool on);                             // 0x51e998
  void SetTexts(boost::shared_ptr<CFont> font, std::string onText, std::string offText, CColour colour);  // 0x51e868
  char pad240[0x290 - 0x240];
};
