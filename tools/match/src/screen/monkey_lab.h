// The Monkey Lab: the screen (0x6924f8-0x69619c) and its cards (0x4f82ac-0x4f98f4). The class names are in the binary.
#pragma once
#include "main_menu.h"

// The cards that lie in a CDeck. Only what the lab uses is known; the names of the methods are guesses.
class CCard : public CBaseScrollerItem {
public:
  virtual ~CCard();
  virtual void vf49();
  virtual void Turn(bool instantly);               // slot 50, back to its front
  virtual bool IsTurning();                        // slot 51
  virtual void vf52();
  virtual void vf53();
  virtual void vf54();
  char pade8[0x1c0 - 0xe8];
};
class CCardUpgrades : public CCard {
public:
  virtual ~CCardUpgrades();
  void SetDescription(std::string text, Vec2 by);  // 0x4d29e4
  void SetToggle(bool on);                         // 0x4d2a34
  void SetPriceIcon(SSpriteInfo *icon, Vec2 at);   // 0x4d2b08
  void Flip();                                     // 0x4d27e0
  char pad1c0[0x240 - 0x1c0];
  bool isBought;                                   // +0x240, shows the switch in place of the price; name is a guess
  char pad241[0x250 - 0x241];
};
class CMonkeyLabItem : public CCardUpgrades {
public:
  CMonkeyLabItem(CSprite *picture, const std::string &name, SLabInfo *info, boost::shared_ptr<CFont> font, CCompoundSprite *card,
                 CGameSystemPointers *systems, IButtonDelegate *delegate, int index, boost::shared_ptr<CFont> priceFont);  // 0x4f82ac
  virtual ~CMonkeyLabItem();
  void SetLevel(unsigned level);                   // 0x4f92a4
  void SetPrice(unsigned price);                   // 0x4f9664
  void PlayUnlock();                               // 0x4f986c

  // The level that so many points give, and how many are missing to the next one.
  unsigned GetLevel(unsigned points) const {
    if (!info) return 0;
    for (unsigned i = 0; i < info->levelGateway.size(); i++)
      if (info->levelGateway[i] > points) return i;
    return info->levelGateway.size();
  }
  unsigned GetPrice(unsigned points) const {
    if (!info) return 0;
    for (unsigned i = 0; i < info->levelGateway.size(); i++)
      if (info->levelGateway[i] > points) return info->levelGateway[i] - points;
    return 0;
  }

  std::string name;                                // +0x250, of the lab upgrade
  SLabInfo *info;                                  // +0x268
  void *unknown270, *unknown278, *unknown280, *unknown288;
};

// Cards next to each other.
class CDeck : public CDynamicScroller {
public:
  CDeck(CTextureManager **textures, Vec2 at, Vec2 size);  // 0x4e32c4
  virtual ~CDeck();
  void SetButtons(IButtonDelegate *delegate);      // 0x4e4850, the arrows; the names from here on are guesses
  void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4e3a60
  void Leave();                                    // 0x4e4c84
  void TurnBack(bool instantly);                   // 0x4e4668
  bool IsBusy();                                   // 0x4e3684
  char pad200[0x2d8 - 0x200];
};
