// The short pictures of a pop and of a shot that is turned away.
// MATCH 0x75b804 _ZN13CBloonEffectsC2EP15CTextureManagerj
// MATCH 0x75bb6c _ZN13CBloonEffectsD2Ev
// MATCH 0x75bc90 _ZN13CBloonEffects6UpdateERKf
// MATCH 0x75bd28 _ZN13CBloonEffects4DrawEv
// MATCH 0x75bdc0 _ZN13CBloonEffects6AddPopERK5CVec2
// MATCH 0x75be7c _ZN13CBloonEffects8AddSparkERK5CVec2f
// MATCH 0x75bf38 _ZN13CBloonEffects5ClearEv
// MATCH 0x75bf40 _ZNSt6__ndk16vectorIN13CBloonEffects6EffectENS_9allocatorIS2_EEE8__appendEm
#include "bloon_manager.h"
#include "sprite.h"
#include <cstdlib>

CBloonEffects::CBloonEffects(CTextureManager *textures, unsigned most) : popCount(0), sparkCount(0) {
  pops.resize(most);
  sparks.resize(most);
  SSpriteInfo *pop = textures->GetSpriteInfoPtr("InGame", "pop");
  for (unsigned i = 0; i < pops.size(); ++i) pops[i].sprite = new CSprite(0, 0, pop, false);
  SSpriteInfo *spark = textures->GetSpriteInfoPtr("InGame", "lead_fx");
  for (unsigned i = 0; i < sparks.size(); ++i) sparks[i].sprite = new CSprite(0, 0, spark, false);
}

CBloonEffects::~CBloonEffects() {
  for (unsigned i = 0; i < pops.size(); ++i) {
    if (pops[i].sprite) {
      delete pops[i].sprite;
      pops[i].sprite = 0;
    }
  }
  for (unsigned i = 0; i < sparks.size(); ++i) {
    if (sparks[i].sprite) {
      delete sparks[i].sprite;
      sparks[i].sprite = 0;
    }
  }
}

void CBloonEffects::Update(const float &dt) {
  for (unsigned i = 0; i < sparkCount;) {
    sparks[i].left -= dt;
    if (sparks[i].left <= 0) {
      std::swap(sparks[i], sparks[sparkCount - 1]);
      --sparkCount;
    } else {
      ++i;
    }
  }
}

// Pops are shown for one frame, whatever time they have.
void CBloonEffects::Draw() {
  for (unsigned i = 0; i < popCount; ++i) pops[i].sprite->Draw(1);
  popCount = 0;
  for (unsigned i = 0; i < sparkCount; ++i) sparks[i].sprite->Draw(1);
}

void CBloonEffects::AddPop(const CVec2 &at) {
  unsigned long i = popCount;
  Effect *e = pops.data() + i;
  unsigned long n = pops.size();
  if (e && i < n) {
    e->sprite->MoveTo(at);
    e->left = 0.1f;
    e->sprite->SetAngle(rand() % 360);
    ++popCount;
  }
}

// The angle isn't used.
void CBloonEffects::AddSpark(const CVec2 &at, float angle) {
  unsigned long i = sparkCount;
  Effect *e = sparks.data() + i;
  unsigned long n = sparks.size();
  if (e && i < n) {
    e->sprite->MoveTo(at);
    e->left = 0.05f;
    e->sprite->SetAngle(rand() % 360);
    ++sparkCount;
  }
}

void CBloonEffects::Clear() {
  popCount = 0;
  sparkCount = 0;
}
