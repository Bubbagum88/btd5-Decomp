// What the shop sells for real money: a card with a picture, a price and a "sale" banner. The class name is in the binary.
#pragma once
#include "../hud/card.h"

class CShopItemCard : public CCardUpgrades {
public:
  CShopItemCard(CSprite *icon, const std::string &kind, unsigned title, void *unknown258, const std::string &text, const std::string &sku,
                const std::string &product, const std::string &buttonText, bool canToggle, bool hasTower,
                const boost::shared_ptr<CFont> &font, CCompoundSprite *background, CGameSystemPointers *systems, IButtonDelegate *delegate);  // 0x511f34
  virtual ~CShopItemCard();                        // 0x512f14
  virtual void Draw(bool withChildren);            // 0x513028
  virtual void Update(const float &dt);            // 0x513030
  void SetOwned(const bool &on, bool animates);    // 0x513284, the names from here on are ours
  void AddToIcon(CBasePositionableObject *object);  // 0x51337c
  void SetSale(const bool &on, const std::string &oldPrice);  // 0x5133f4
  void SetMoneyPrice(int p);                       // 0x51344c, -1 = real money
  void SetPrice(const std::string &s);             // 0x5134a8

  CGameSystemPointers *systems3;                   // +0x250
  void *unknown258;
  CCompoundSprite *flare;                          // +0x260, plays when the player gets it
  CCompoundSprite *saleBanner;                     // +0x268
  void *unknown270, *unknown278;
  CTextObject *price, *oldPrice;                   // +0x280
  bool canToggle, owned, onSale, subscribed;       // +0x290
  unsigned titleText;                              // +0x294, number of a text
  std::string kind;                                // +0x298, "Skin" or empty
  std::string unknown2b0;
  std::string text;                                // +0x2c8
  std::string sku;                                 // +0x2e0, of a subscription
  std::string product;                             // +0x2f8
  std::string buttonLabel;                         // +0x310
  std::string unknown328;
  int moneyPrice;                                  // +0x340
  CSprite *moneyIcon;                              // +0x348
};
