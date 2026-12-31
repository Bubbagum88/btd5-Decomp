// The short pictures of a pop and of shots that do nothing.
// MATCH 0x42ae74 _GLOBAL__sub_I_BloonEffects.cpp
// MATCH 0x42b9fc _ZN13CBloonEffectsC2EP15CTextureManagerj
// MATCH 0x42bd5c _ZN13CBloonEffectsD2Ev
// MATCH 0x42be9c _ZN13CBloonEffects6UpdateERKf
// MATCH 0x42bf3c _ZN13CBloonEffects4DrawEv
// MATCH 0x42c048 _ZN13CBloonEffects6AddPopERK4Vec2
// MATCH 0x42c0f0 _ZN13CBloonEffects8AddSparkERK4Vec2f
// MATCH 0x42c198 _ZN13CBloonEffects13AddOtherSparkERK4Vec2f
// MATCH 0x42c240 _ZN13CBloonEffects5ClearEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "bloon_manager.h"
#include "sprite.h"
#include <cstdlib>

CBloonEffects::CBloonEffects(CTextureManager *textures, unsigned m) : most(m) {
  pops = new Effect[most];
  sparks = new Effect[most];
  otherSparks = new Effect[most];
  SSpriteInfo *info = textures->GetSpriteInfoPtr("InGame", "pop");
  for (unsigned i = 0; i < most; ++i) {
    pops[i].sprite = new CSprite(0, 0, info, false);
    pops[i].shown = false;
  }
  info = textures->GetSpriteInfoPtr("InGame", "lead_fx");
  for (unsigned i = 0; i < most; ++i) {
    sparks[i].sprite = new CSprite(0, 0, info, false);
    sparks[i].shown = false;
  }
  info = textures->GetSpriteInfoPtr("InGame", "lead_fx");
  for (unsigned i = 0; i < most; ++i) {
    otherSparks[i].sprite = new CSprite(0, 0, info, false);
    otherSparks[i].shown = false;
  }
}

template <class T> inline void DeleteArray(T *&p) {
  if (p) {
    delete[] p;
    p = 0;
  }
}

CBloonEffects::~CBloonEffects() {
  for (unsigned i = 0; i < most; ++i) {
    if (pops[i].sprite) {
      delete pops[i].sprite;
      pops[i].sprite = 0;
    }
  }
  for (unsigned i = 0; i < most; ++i) {
    if (sparks[i].sprite) {
      delete sparks[i].sprite;
      sparks[i].sprite = 0;
    }
  }
  for (unsigned i = 0; i < most; ++i) {
    if (otherSparks[i].sprite) {
      delete otherSparks[i].sprite;
      otherSparks[i].sprite = 0;
    }
  }
  DeleteArray(pops);
  DeleteArray(sparks);
  DeleteArray(otherSparks);
}

void CBloonEffects::Update(const float &dt) {
  for (unsigned i = 0; i < most; ++i) {
    if (sparks[i].shown) {
      sparks[i].left -= dt;
      if (sparks[i].left <= 0) sparks[i].shown = false;
    }
    if (otherSparks[i].shown) {
      otherSparks[i].left -= dt;
      if (otherSparks[i].left <= 0) otherSparks[i].shown = false;
    }
  }
}

// Pops are shown for one frame, whatever time they have.
void CBloonEffects::Draw() {
  for (unsigned i = 0; i < most; ++i) {
    if (pops[i].shown) {
      pops[i].sprite->Draw(1);
      pops[i].shown = false;
    }
  }
  for (unsigned i = 0; i < most; ++i)
    if (sparks[i].shown) sparks[i].sprite->Draw(1);
  for (unsigned i = 0; i < most; ++i)
    if (otherSparks[i].shown) otherSparks[i].sprite->Draw(1);
}

void CBloonEffects::AddPop(const Vec2 &at) {
  for (unsigned i = 0; i < most; ++i) {
    Effect &e = pops[i];
    if (!e.shown) {
      e.sprite->MoveTo(at);
      e.left = 0.1f;
      e.shown = true;
      e.sprite->SetAngle(rand() % 360);
      return;
    }
  }
}

// The angle isn't used.
void CBloonEffects::AddSpark(const Vec2 &at, float angle) {
  for (unsigned i = 0; i < most; ++i) {
    Effect &e = sparks[i];
    if (!e.shown) {
      e.sprite->MoveTo(at);
      e.left = 0.05f;
      e.shown = true;
      e.sprite->SetAngle(rand() % 360);
      return;
    }
  }
}

void CBloonEffects::AddOtherSpark(const Vec2 &at, float angle) {
  for (unsigned i = 0; i < most; ++i) {
    Effect &e = otherSparks[i];
    if (!e.shown) {
      e.sprite->MoveTo(at);
      e.left = 0.05f;
      e.shown = true;
      e.sprite->SetAngle(rand() % 360);
      return;
    }
  }
}

// The sparks stay.
void CBloonEffects::Clear() {
  for (unsigned i = 0; i < most; ++i) pops[i].shown = false;
}
