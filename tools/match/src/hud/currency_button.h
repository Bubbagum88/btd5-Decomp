// The button in a corner that shows the player's Monkey Money or tokens. The class name is in the binary.
#pragma once
#include "sprite_button_extra.h"

class CPlayerCurrencyButton : public CSpriteButtonExtra {
public:
  CPlayerCurrencyButton(float x, float y, void *unknown, CInput *input, const std::string &name, SSpriteInfo *info, bool scales)
      : CSpriteButtonExtra(x, y, unknown, input, name, info, scales), plus(0) {}
  void ShowPlus(bool on);                          // 0x5988ec, name is a guess
  void Show(std::string s) { SetText(s); }         // name is a guess

  CBasePositionableObject *plus;                   // +0x278
};
