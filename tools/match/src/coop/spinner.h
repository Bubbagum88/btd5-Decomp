// A picture that turns. CSpinner is in the binary, member names are ours.
#pragma once
#include "../hud/sprite.h"

class CSpinner : public CSprite {
public:
  CSpinner(SSpriteInfo *picture, float step, float degrees);
  char pad138[0x10];
};
static_assert(sizeof(CSpinner) == 0x148, "layout");
