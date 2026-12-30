// Puts a sprite on the tower.
// MATCH 0xa2ca80 _ZN15CAddChildSpriteC2Ev
// MATCH 0xa2cab4 _ZN15CAddChildSpriteD2Ev
// MATCH 0xa2cab8 _ZN15CAddChildSpriteD0Ev
// MATCH 0xa2cadc _ZNK15CAddChildSprite5CloneEv
// MATCH 0xa2cb8c _ZN15CAddChildSprite9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa2cc08 _ZN15CAddChildSprite4FireEP6CBloon4Vec2S2_
// MATCH 0xa2cc04 _ZN15CAddChildSprite4vf55Ev
// MATCH 0xa2cc44 _ZN15CAddChildSprite6UpdateERKf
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
void CAddChildSprite::vf55() {}

void CAddChildSprite::SetSprite(SCompoundSpriteDef *def) {
  if (!sprite) {
    sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
    sprite->visible = true;
  }
}

void CAddChildSprite::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (tower && sprite) tower->AddChild(sprite);
  Finish();
}
