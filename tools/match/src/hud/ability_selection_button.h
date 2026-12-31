// The button of an activated ability. CAbilitySelectionButton is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <set>
#include "scroller_item.h"

class CDebugCircle;
class CFont;
class CSprite;
class CTextObject;
class CWeapon;
struct SSpriteInfo;

// One button stands for the same ability of all the towers that have it.
class CAbilitySelectionButton : public CBaseScrollerItem {
public:
  CAbilitySelectionButton(SSpriteInfo *icon, boost::shared_ptr<CFont> font, const std::set<CWeapon *> &abilities);  // 0x4bfca8
  virtual ~CAbilitySelectionButton();              // 0x4bfec0
  virtual void Draw(bool withChildren);            // 0x4bff70
  virtual void Update(const float &dt);            // 0x4c00e8

  void Use();                                      // 0x4bffc4
  unsigned GetReady() const { return ready; }
  void UseFirstReady();                            // 0x4bffc8
  void UpdateCooldown();                           // 0x4c0370

private:
  float GetCooledPart() const;

  CSprite *icon;                                   // +0xe8
  CDebugCircle *cooldown;                          // +0xf0, the dark part, while none is ready
  CTextObject *countText;                          // +0xf8
  unsigned ready;                                  // +0x100
  std::set<CWeapon *> abilities;                   // +0x108
};
