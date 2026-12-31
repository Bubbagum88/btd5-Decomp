// Puts a sprite on the tower.
// MATCH 0xa2ca80 _ZN15CAddChildSpriteC2Ev
// MATCH 0xa2cab4 _ZN15CAddChildSpriteD2Ev
// MATCH 0xa2cab8 _ZN15CAddChildSpriteD0Ev
// MATCH 0xa2cadc _ZNK15CAddChildSprite5CloneEv
// MATCH 0xa2cb8c _ZN15CAddChildSprite9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa2cc08 _ZN15CAddChildSprite4FireEP6CBloon5CVec2S2_
// MATCH 0xa2cc04 _ZN15CAddChildSprite4DrawEv
// MATCH 0xa2cc44 _ZN15CAddChildSprite6UpdateERKf
// MATCH 0x4e2bdc _GLOBAL__sub_I_AddChildSprite.cpp
// MATCH 0x65c5a8 _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEED2Ev
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "weapon_task.h"

CAddChildSprite::CAddChildSprite() : sprite(0) {}

CAddChildSprite::~CAddChildSprite() {}

CWeaponTask *CAddChildSprite::Clone() const {
  CAddChildSprite *t = new CAddChildSprite(*this);
  t->sprite = 0;
  if (sprite) t->SetSprite(sprite->def);
  return t;
}

void CAddChildSprite::Update(const float &dt) {}
void CAddChildSprite::Draw() {}

void CAddChildSprite::SetSprite(SCompoundSpriteDef *def) {
  if (!sprite) {
    sprite = new CCompoundSprite(CVec2(0, 0), def, 0);
    sprite->visible = true;
  }
}

void CAddChildSprite::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (tower && sprite) tower->AddChild(sprite);
  Finish();
}
