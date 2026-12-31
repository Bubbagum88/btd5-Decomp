// Cards that the player picks from a list. CCard, CCardUpgrades and CDeck are in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include "button.h"
#include "dynamic_scroller.h"
#include "font.h"
#include "sprite.h"
#include "sprite_button.h"

class CCard : public CBaseScrollerItem {
public:
  virtual ~CCard();
  virtual void Draw(bool withChildren);
  virtual void Update(const float &dt);            // 0x4d0604 and others aren't traced
  virtual void OnDeleteChildren();                 // 0x4cf9a0
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void vf52();
  virtual void vf53();
  char pade8[0x128 - 0xe8];
};

class CCardUpgrades : public CCard, public IButtonDelegate {
public:
  CCardUpgrades(CSprite *icon, boost::shared_ptr<CFont> font, CCompoundSprite *background, class CGameSystemPointers *systems,
                IButtonDelegate *delegate, std::string title, std::string text, CSprite *unknown,
                boost::shared_ptr<CFont> unknownFont, Vec2 unknownAt);  // 0x4d1020
  virtual ~CCardUpgrades();                        // 0x4d239c
  virtual void Draw(bool withChildren);            // 0x4d25d8
  virtual void Update(const float &dt);            // 0x4d26d8
  virtual void OnDeleteChildren();                 // 0x4d25bc
  virtual void vf50();                             // 0x4d2bc0
  virtual void vf53();                             // 0x4d2978
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4d2c6c, slot 54

  char pad1a0[0x1f8 - 0x198];
  CSpriteButton *button;                           // +0x1f8, "CardButton"
  char pad200[0x250 - 0x200];
};

// Cards side by side, with a button for the next and the previous one.
class CDeck : public CDynamicScroller {
public:
  CDeck(CScreenSystems *systems, Vec2 at, Vec2 size);  // 0x4e32c4
  virtual ~CDeck();                                // 0x4e35e8
  virtual void Draw(bool withChildren);            // 0x4e4030
  virtual void Update(const float &dt);            // 0x4e3e0c
  virtual void UpdateInput(const float &dt);       // 0x4e3834
  void AddArrows(IButtonDelegate *delegate);       // 0x4e4850, names are ours
  void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4e3a60
  void Refresh();                                  // 0x4e4c84
  char pad200[0x2d8 - 0x200];
};
