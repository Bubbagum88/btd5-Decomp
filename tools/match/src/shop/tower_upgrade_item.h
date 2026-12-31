// The card of one tier of upgrades in the tower almanac, both paths on one card. The class name is in the binary.
#pragma once
#include "../hud/card.h"

struct STowerInfo;

class CTowerUpgradeItem : public CCard {
public:
  CTowerUpgradeItem(CBasePositionableObject *background, CGameSystemPointers *systems, boost::shared_ptr<CFont> titleFont,
                    boost::shared_ptr<CFont> textFont, IButtonDelegate *delegate);  // 0x528330
  virtual ~CTowerUpgradeItem() {}                  // 0x5288b0
  void SetUpgrades(unsigned long type, STowerInfo *info, int tier);  // 0x528998, name is a guess
  virtual void Draw(bool withChildren);            // 0x52937c
  virtual void Update(const float &dt);            // 0x5294d4

  STowerInfo *info;                                // +0x128
  boost::shared_ptr<CFont> titleFont, textFont;    // +0x130
  void *unknown150;
  CTextObject *leftTitle, *leftText;               // +0x158
  CSprite *leftIcon;                               // +0x168
  CTextObject *rightTitle, *rightText;             // +0x170
  CSprite *rightIcon;                              // +0x180
  CSpriteButton *infoButton;                       // +0x188
  CBasePositionableObject *leftCorner, *rightCorner;  // +0x190
  CSprite *leftPadlock, *rightPadlock;             // +0x1a0
  IButtonDelegate *delegate;                       // +0x1b0
};
