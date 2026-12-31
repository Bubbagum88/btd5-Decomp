// Cash, lives and rounds of a battle. The CGameHudScreen classes are in the binary, member names are ours.
#pragma once
#include "bloons_screen.h"
#include "vec2.h"

class CGameHudScreen_Base : public CBloonsBaseScreen {
public:
  CGameHudScreen_Base(const std::string &name, CGameSystemPointers *s);  // 0x5b030c
  virtual ~CGameHudScreen_Base();                  // 0x5b0348
  virtual Vec2 GetCashPosition();                  // 0x5b0470
};
