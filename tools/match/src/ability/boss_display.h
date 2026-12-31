// What the player sees of a boss: health bar, abilities and their cooldowns. Class names are in the binary, member names
// are ours.
#pragma once
#include "../transition/transitions.h"
#include "bloon.h"
#include "positionable.h"
#include "sprite.h"

// Object that only cuts off what is outside its size.
namespace BTD5 {
class CScissorObject : public CBasePositionableObject {
public:
  CScissorObject();                            // 0x5110f0
  bool on;                                     // +0xc8
};
}  // namespace BTD5

typedef size_t ShaderId;                       // hash of its name
size_t HashName(const char *name, unsigned basis = 0x811c9dc5, unsigned prime = 0x1000193);  // 0x83d424, FNV-1a
void LoadShader(const std::string &name, const std::string &unknown1 = "", const std::string &unknown2 = "");  // 0x829ba0
void SetUniform(ShaderId shader, const std::string &name, void *value, int size, int kind);  // 0x829d18, takes over `value`

// Icon of an ability, grey from the top down to how much of the cooldown is left.
class CBossAbilityCooldown : public CBasePositionableObject {
public:
  CBossAbilityCooldown(CGameSystemPointers *s, SSpriteInfo *icon, int reward, bool small);
  virtual ~CBossAbilityCooldown();
  virtual void Draw(bool pass);
  virtual void Update(const float &dt);
  float GetHalfHeight() const { return height * 0.5f; }
  void SetProgress(float progress);            // 0x4ca70c
  void ShowCurrency(bool show);                // 0x4ca770

  CGameSystemPointers *systems;                // +0xc8
  CSprite *icon;                               // +0xd0
  CSprite *currency;                           // +0xd8
  BTD5::CScissorObject *clip;                           // +0xe0
  TRANS_ID transition;                         // +0xe8
  float height;                                // +0xec
};
