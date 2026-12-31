// The kinds of buttons. Class names are in the binary, the rest is ours.
#pragma once
#include "button.h"
#include "coloured_object.h"
#include "sprite.h"

class CSpriteButton : public CBaseButton, public CSprite {
public:
  CSpriteButton(Vec2 at, CInput *input, const std::string &name, SSpriteInfo *info, bool scales);  // 0x8371f8
};

class CCompoundSpriteButton : public CBaseButton, public CCompoundSprite {
public:
  CCompoundSpriteButton(Vec2 at, CInput *input, const std::string &name, SCompoundSprite *def, bool scales);  // 0x7646f8
};

class CColouredButton : public CBaseButton, public CColouredQuad {
public:
  CColouredButton(Vec2 at, Vec2 size, CInput *input, const std::string &name, bool scales);  // 0x76160c
};
