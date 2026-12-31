// CShopItemCard: what the shop sells. The skin of a tower that the player doesn't have yet is locked.
// MATCH 0x511700 _GLOBAL__sub_I_ShopItemCard.cpp
// MATCH 0x511f34 _ZN13CShopItemCardC2EP7CSpriteRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEjPvSA_SA_SA_SA_bbRKN5boost10shared_ptrI5CFontEEP15CCompoundSpriteP19CGameSystemPointersP15IButtonDelegate
// MATCH 0x512f14 _ZN13CShopItemCardD2Ev
// MATCH 0x512fec _ZThn296_N13CShopItemCardD1Ev
// MATCH 0x512ff4 _ZN13CShopItemCardD0Ev
// MATCH 0x51300c _ZThn296_N13CShopItemCardD0Ev
// MATCH 0x513028 _ZN13CShopItemCard4DrawEb
// MATCH 0x513030 _ZN13CShopItemCard6UpdateERKf
// MATCH 0x513284 _ZN13CShopItemCard8SetOwnedERKbb
// MATCH 0x51337c _ZN13CShopItemCard9AddToIconEP23CBasePositionableObject
// MATCH 0x5133f4 _ZN13CShopItemCard7SetSaleERKbRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE
// MATCH 0x51344c _ZN13CShopItemCard13SetMoneyPriceEi
// MATCH 0x5134a8 _ZN13CShopItemCard8SetPriceERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x5134b8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEElEENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../bloon/string_helper.h"
#include "../hud/animation_system.h"
#include "../hud/font.h"
#include "../hud/math_helper.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "../profile/store_items.h"
#include "ninja_kiwi.h"
#include "shop_item_card.h"

extern const CColour kColourMoney;                 // 0xb851f0
extern const CColour kColourButton;                // 0xb8521c
const SStoreItem *FindStoreItem(const std::string &id) noexcept;  // 0x4766ec
inline Vec2 RoundToInteger(const Vec2 &v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

CShopItemCard::CShopItemCard(CSprite *icon_, const std::string &kind_, unsigned title_, void *unknown, const std::string &text_,
                             const std::string &sku_, const std::string &product_, const std::string &buttonText_, bool canToggle_,
                             bool hasTower, const boost::shared_ptr<CFont> &font, CCompoundSprite *background_,
                             CGameSystemPointers *systems_, IButtonDelegate *delegate_)
    : CCardUpgrades(icon_, font, background_, systems_, delegate_, "", buttonText_, 0, boost::shared_ptr<CFont>(), Vec2(0, -40)),
      systems3(systems_), unknown258(unknown), canToggle(canToggle_), owned(false), subscribed(false), titleText(title_), kind(kind_),
      text(text_), sku(sku_), product(product_), buttonLabel(buttonText_), moneyPrice(-1) {
  boost::shared_ptr<CFont> stroke = systems3->fonts->GetFont("oetztype_24_black_stroke");
  std::string name = systems_->loc->GetText(title_, 0);
  SetTitle(name, false);
  SetBackText(text_, Vec2(0, 0));
  flare = new CCompoundSprite(icon->GetPosition(), systems3->textures->GetCompoundSprite("Assets/JSON/UILayout/", "padlock_unlock_flare.json", true), 0);
  flare->SetParent(frontTop);
  flare->visible = false;
  saleBanner = new CCompoundSprite(Vec2(0, 0), systems3->textures->GetCompoundSprite("Assets/JSON/UILayout/", "store_sale_banner.json", true), 0);
  saleBanner->SetParent(frontTop);
  saleBanner->visible = false;
  oldPrice = new CTextObject(Vec2(0, 60), stroke, "");
  oldPrice->SetWrapWidth(background->GetScaledWidth() - 20, true);
  oldPrice->SetParent(front);
  oldPrice->visible = false;
  oldPrice->AddChild(new CSprite(0, 0, systems3->textures->GetSpriteInfoPtr("premium_store_building", "price_stroke"), false));
  price = new CTextObject(Vec2(0, 35), font, "");
  price->SetWrapWidth(background->GetScaledWidth() - 20, true);
  price->SetParent(front);
  moneyIcon = new CSprite(0, 0, systems3->textures->GetSpriteInfoPtr("shared_sheet", "monkey_money_icon_shared"), false);
  moneyIcon->MoveTo(Vec2(cardButton->halfSize.x - moneyIcon->GetScaledWidth() + 43, 0));
  moneyIcon->SetScale(0.8f, 0.8f);
  moneyIcon->SetParent(cardButton);
  moneyIcon->visible = false;
  buttonText->SetParent(0);
  buttonText->SetParent(cardButton);
  if (kind == "Skin") {
    const SStoreItem *item = FindStoreItem(product);
    if (item) {
      std::string skinName = kStoreItemNames[(unsigned)item->index];
      if (systems3->skins->Has(skinName) && !systems3->profile->HasPremiumUpgrade(product)) {
        SProjectileSkinInfo *skin = systems3->skins->Get(skinName, true);
        if (skin) {
          unsigned long tower = systems3->towerFactory->Find(0, skin->tower);
          if (tower) {
            if (!(systems3->profile->IsTowerUnlocked(tower) || hasTower)) {
              locked = true;
              CSprite *padlock = new CSprite(0, -38, systems3->textures->GetSpriteInfoPtr("shared_sheet", "padlock_shared"), false);
              padlock->SetParent(front);
              DisableButtons(true);
              if (cardButton) cardButton->visible = false;
              oldPrice->visible = false;
              std::string format = systems3->loc->GetText(1405, 0);
              std::string towerName = systems3->towerFactory->GetFile(tower);
              std::string s = StringHelper::Format(format, towerName.c_str());
              CTextObject *label = new CTextObject(Vec2(0, 70), font, s);
              label->SetWrapWidth(background->GetScaledWidth() - 20, true);
              label->SetParent(front);
            }
          }
        }
      }
    }
  }
}

CShopItemCard::~CShopItemCard() { flare = 0; }

void CShopItemCard::Draw(bool withChildren) { CCardUpgrades::Draw(true); }

void CShopItemCard::Update(const float &dt) {
  CCardUpgrades::Update(dt);
  if (flare) flare->visible = flare->timeline->state != CAnimationSystem::STOPPED;
  long end = systems3->profile->GetSubscriptionEnd(sku);
  if (end > 0) {
    unsigned long now = CNinjaKiwi::Get()->HasTime() ? CNinjaKiwi::Get()->GetTime() : CNinjaKiwi::Get()->GetLocalTime();
  }
  bool has = end > 0;
  has |= systems3->profile->HasSubscription(sku);
  bool changed = subscribed != has;
  if (changed) {
    subscribed = has;
    if (has) {
      buttonText->visible = false;
      cardButton->SetDisabled(true);
    } else {
      buttonText->visible = true;
      cardButton->SetDisabled(false);
      showsMessage = false;
    }
  }
  if (subscribed) {
    cardButton->SetDisabled(true);
    std::string s = systems3->loc->GetText(233, 0);
    SetMessage(true, s);
  }
  if (changed) ShowControls();
}

void CShopItemCard::SetOwned(const bool &on, bool animates) {
  if (on) {
    if (canToggle) {
      usesToggle = true;
    } else if (kind == "") {
      SetMessage(true, systems3->loc->GetText(233, 0));
    }
    if (!owned && animates) flare->timeline->Play(true);
  }
  owned = on;
}

void CShopItemCard::AddToIcon(CBasePositionableObject *object) {
  if (object) {
    object->SetParent(icon);
    object->MoveTo(RoundToInteger(Vec2(-50, -35)));
  }
}

void CShopItemCard::SetSale(const bool &on, const std::string &s) {
  saleBanner->visible = onSale = on;
  oldPrice->SetText(s);
  CTextObject *t = oldPrice;
  t->visible = onSale && !locked;
}

void CShopItemCard::SetMoneyPrice(int p) {
  moneyPrice = p;
  if (buttonText) {
    if (p >= 0) {
      buttonText->SetColour(kColourMoney, 0);
      moneyIcon->visible = true;
    } else {
      buttonText->SetColour(kColourButton, 0);
      moneyIcon->visible = false;
    }
  }
}

void CShopItemCard::SetPrice(const std::string &s) { price->SetText(s); }
