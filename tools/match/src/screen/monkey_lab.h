// The Monkey Lab: the screen (0x6924f8-0x69619c) and its cards (0x4f82ac-0x4f98f4). The class names are in the binary.
#pragma once
#include "main_menu.h"
#include "particles.h"

// The cards that lie in a CDeck. Only what the lab uses is known; the names of the methods are guesses.
class CCard : public CBaseScrollerItem {
public:
  virtual ~CCard();
  virtual void vf49();
  virtual void Turn(bool instantly);               // slot 50, back to its front
  virtual bool IsTurning();                        // slot 51
  virtual void vf52();
  virtual void vf53();
  char pade8[0xf0 - 0xe8];
  CGameSystemPointers *systems;                    // +0xf0
  char padf8[0x128 - 0xf8];
};
class CCardUpgrades : public CCard, public IButtonDelegate {
public:
  CCardUpgrades(CSprite *picture, Vec2 at, boost::shared_ptr<CFont> font, CCompoundSprite *card, CGameSystemPointers *systems,
                IButtonDelegate *delegate, std::string title, std::string description, SSpriteInfo *bar,
                boost::shared_ptr<CFont> smallFont);  // 0x4d1020
  virtual ~CCardUpgrades();
  virtual void Draw(int layer);                    // 0x4d25d8
  virtual void Update(const float &dt);            // 0x4d26d8
  virtual void vf46();                             // 0x4d25bc
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x4d2c8c
  void SetDescription(std::string text, Vec2 by);  // 0x4d29e4
  void SetToggle(bool on);                         // 0x4d2a34
  void SetPriceIcon(SSpriteInfo *icon, Vec2 at);   // 0x4d2b08
  void Flip();                                     // 0x4d27e0
  IButtonDelegate *delegate;                       // +0x198
  CGameSystemPointers *systems;                    // +0x1a0, once more
  void *unknown1a8;
  CSprite *picture;                                // +0x1b0
  char pad1b8[0x1e0 - 0x1b8];
  CBasePositionableObject *padlock;                // +0x1e0, what it is is a guess
  char pad1e8[0x218 - 0x1e8];
  CTextObject *priceText;                          // +0x218
  void *unknown220;
  CSprite *frame, *bar;                            // +0x228, how far the levels go
  CTextObject *levelText;                          // +0x238
  bool isBought;                                   // +0x240, shows the switch in place of the price; name is a guess
  char pad241[0x250 - 0x241];
};
class CMonkeyLabItem : public CCardUpgrades {
public:
  CMonkeyLabItem(CSprite *picture, const std::string &name, SLabInfo *info, boost::shared_ptr<CFont> font, CCompoundSprite *card,
                 CGameSystemPointers *systems, IButtonDelegate *delegate, int index, boost::shared_ptr<CFont> priceFont);  // 0x4f82ac
  virtual ~CMonkeyLabItem();
  virtual void Draw(int layer);                    // 0x4f97ec
  virtual void Update(const float &dt);            // 0x4f9814
  virtual void vf46();                             // 0x4f909c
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
  CParticleEmitter *sparkles;                      // +0x270
  PARTICLES::CParticleModifier *fade;                 // +0x278
  CCompoundSprite *flare;                          // +0x280, the padlock opens
  CBasePositionableObject *nextRank;               // +0x288, that the mastery rank gives more levels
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
