// Puts a sprite on the tower.
// MATCH 0x55fcb8 _GLOBAL__sub_I_AddChildSprite.cpp
// MATCH 0x55ff38 _ZN15CAddChildSpriteC2EP14CWeaponFactory
// MATCH 0x55ff5c _ZN15CAddChildSpriteD2Ev
// MATCH 0x55ff60 _ZN15CAddChildSpriteD0Ev
// MATCH 0x55ff78 _ZNK15CAddChildSprite5CloneEv
// MATCH 0x560018 _ZN15CAddChildSprite9SetSpriteEP18SCompoundSpriteDef
// MATCH 0x560094 _ZN15CAddChildSprite4DrawEv
// MATCH 0x560098 _ZN15CAddChildSprite4FireEP6CBloon4Vec2S2_
// MATCH 0x5600c8 _ZN15CAddChildSprite6UpdateERKf
// MATCH 0x5600cc _ZN11CWeaponTask12SetDirectionE4Vec2
// MATCH 0x5600d0 _ZNK11CWeaponTask12GetDirectionEv
// MATCH 0x5600dc _ZN11CWeaponTask7SetTimeEf
// MATCH 0x5600e0 _ZN11CWeaponTask6FinishEv
// MATCH 0x5600ec _ZN11CWeaponTask6ArriveEv
// MATCH 0x5600f0 _ZN11CWeaponTask9GetTargetEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "weapon_task.h"

CAddChildSprite::CAddChildSprite(CWeaponFactory *f) : CWeaponTask(f), sprite(0) {}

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
    sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
    sprite->visible = true;
  }
}

void CAddChildSprite::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (tower && sprite) tower->AddChild(sprite);
  Finish();
}
