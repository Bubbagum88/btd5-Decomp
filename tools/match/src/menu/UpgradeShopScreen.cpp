// CUpgradeShopScreen: the shop that sells tower upgrades for real money. The class name is in the binary, member names
// are ours. Init (0x6f8af8), CreateItems (0x6f95f0), OnButton (0x6fdba0) and ProductPurchased
// (0x6ff324) aren't written. ShowFeatured (0x6fed68) is NEAR: the registers that hold the deck and the found flag differ.
// OnTap (0x70008c, one extra epilogue) and the ctor (a stack slot 8 bytes lower) are NEAR.
// MATCH 0x6f7818 _GLOBAL__sub_I_UpgradeShopScreen.cpp
// NEAR  0x6f83a0 _ZN18CUpgradeShopScreenC2EP19CGameSystemPointers
// MATCH 0x6f85b0 _ZN18CUpgradeShopScreenD2Ev
// MATCH 0x6f8814 _ZThn32_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f881c _ZThn424_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f8824 _ZThn1064_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f882c _ZThn1072_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f8834 _ZThn1080_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f883c _ZThn1096_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f8844 _ZThn1112_N18CUpgradeShopScreenD1Ev
// MATCH 0x6f884c _ZN18CUpgradeShopScreenD0Ev
// MATCH 0x6f8864 _ZThn32_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f8880 _ZThn424_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f889c _ZThn1064_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f88b8 _ZThn1072_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f88d4 _ZThn1080_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f88f0 _ZThn1096_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f890c _ZThn1112_N18CUpgradeShopScreenD0Ev
// MATCH 0x6f8928 _ZN18CUpgradeShopScreen10LoadAssetsEv
// MATCH 0x6f8af0 _ZThn32_N18CUpgradeShopScreen10LoadAssetsEv
// MATCH 0x6fd83c _ZN18CUpgradeShopScreen6UninitEv
// MATCH 0x6fd938 _ZThn32_N18CUpgradeShopScreen6UninitEv
// MATCH 0x6fd940 _ZN18CUpgradeShopScreen4DrawEv
// MATCH 0x6fd9dc _ZThn32_N18CUpgradeShopScreen4DrawEv
// NEAR  0x6fed68 _ZN18CUpgradeShopScreen12ShowFeaturedEv
// MATCH 0x6fe4d4 _ZN18CUpgradeShopScreen8ShowHelpEi
// MATCH 0x6fe740 _ZN18CUpgradeShopScreen11UpdateInputERKf
// MATCH 0x6fe7b4 _ZThn32_N18CUpgradeShopScreen11UpdateInputERKf
// MATCH 0x6fe824 _ZN18CUpgradeShopScreen6UpdateERKf
// MATCH 0x6ff20c _ZThn32_N18CUpgradeShopScreen6UpdateERKf
// MATCH 0x6ff214 _ZN18CUpgradeShopScreen15PurchaseStartedEv
// MATCH 0x6ff2e4 _ZThn1072_N18CUpgradeShopScreen15PurchaseStartedEv
// MATCH 0x6ff2ec _ZN18CUpgradeShopScreen13PurchaseEndedEv
// MATCH 0x6ff2fc _ZThn1072_N18CUpgradeShopScreen13PurchaseEndedEv
// MATCH 0x6ff308 _ZN18CUpgradeShopScreen14PurchaseFailedERK12SProductInfo
// MATCH 0x6ff318 _ZThn1072_N18CUpgradeShopScreen14PurchaseFailedERK12SProductInfo
// MATCH 0x6ffcfc _ZN18CUpgradeShopScreen12RestoreEndedEv
// MATCH 0x6ffd0c _ZThn1072_N18CUpgradeShopScreen12RestoreEndedEv
// MATCH 0x6ffd18 _ZN18CUpgradeShopScreen13RestoreFailedEv
// MATCH 0x6ffd24 _ZThn1072_N18CUpgradeShopScreen13RestoreFailedEv
// MATCH 0x6ffd30 _ZN18CUpgradeShopScreen17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6ffd40 _ZThn1072_N18CUpgradeShopScreen17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6ffd4c _ZN18CUpgradeShopScreen6OnBackEv
// MATCH 0x6ffe24 _ZThn32_N18CUpgradeShopScreen6OnBackEv
// MATCH 0x6fffb4 _ZN18CUpgradeShopScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x700020 _ZThn1056_N18CUpgradeShopScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x7000dc _ZN18CUpgradeShopScreen10TurnMiddleEv
// MATCH 0x700260 _ZN18CUpgradeShopScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x700274 _ZThn1056_N18CUpgradeShopScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x700288 _ZN18CUpgradeShopScreen7IsReadyEv
// MATCH 0x700290 _ZThn1064_N18CUpgradeShopScreen7IsReadyEv
// MATCH 0x700298 _ZN18CUpgradeShopScreen3vf6Ev
// MATCH 0x70029c _ZThn1064_N18CUpgradeShopScreen3vf6Ev
// MATCH 0x7002a0 _ZN18CUpgradeShopScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x7002e4 _ZThn1080_N18CUpgradeShopScreen2OnEP19CTowerUnlockedEventPb
// MATCH 0x70032c _ZN18CUpgradeShopScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x70055c _ZThn1096_N18CUpgradeShopScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x700564 _ZN18CUpgradeShopScreen2OnEP22CFakeSubPurchasedEventPb
// MATCH 0x700628 _ZThn1112_N18CUpgradeShopScreen2OnEP22CFakeSubPurchasedEventPb
// MATCH 0x700630 _ZN18CUpgradeShopScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x700640 _ZThn32_N18CUpgradeShopScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x70064c _ZN18CUpgradeShopScreen9OnRefreshEv
// MATCH 0x700674 _ZThn32_N18CUpgradeShopScreen9OnRefreshEv
// MATCH 0x70069c _ZN9CObserverI22CFakeSubPurchasedEventE7ReceiveEP6IEventPb
// MATCH 0x7006dc _ZN9CObserverI22CFakeSubPurchasedEventE11ManagerGoneEv
// MATCH 0x7006e4 _ZN9CObserverI22CFakeSubPurchasedEventE2OnEPS0_
// MATCH 0x7006e8 _ZN9CObserverI22CFakeSubPurchasedEventED2Ev
// MATCH 0x700724 _ZN9CObserverI22CFakeSubPurchasedEventED0Ev
// MATCH 0x700760 _ZN9CObserverI22CFakeSubPurchasedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include <functional>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../coop/popup.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/sprite.h"
#include "../hud/sprite_button.h"
#include "../event/analytics.h"
#include "../bloon/flag_string_convertor.h"
#include "../hud/card.h"
#include "../hud/currency_button.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/events.h"
#include <boost/thread/mutex.hpp>
#include "../hud/store.h"
#include "menu_systems.h"
struct SStoreItem;
const SStoreItem *FindStoreItem(const std::string &id);  // 0x4766ec, by name or by the id of a store

class CMonkeyMoneyUpdated : public IEvent {
public:
  unsigned long money;
};
class CFakeSubPurchasedEvent : public IEvent {};
class ITransitionLoader {
public:
  virtual ~ITransitionLoader() {}
  virtual bool IsReady() = 0;                      // name is a guess, the transition waits for it
  virtual bool vf3() { return true; }              // 0x5b7418
  virtual void vf4() {}                            // 0x5b7420
  virtual void vf5() {}                            // 0x5b7424
  virtual void vf6() = 0;
};
struct STransitionScreenData : public IScreenData {
  STransitionScreenData() : screen(0), data(0), time(6.0f), loader(0), unknown2c(false), unknown30(-1.0f), unknown34(true), unknown38(0) {}
  CBaseScreen *screen;                             // +0x8
  IScreenData *data;                               // +0x10
  float time;                                      // +0x18
  ITransitionLoader *loader;                       // +0x20
  int unknown28;
  bool unknown2c;
  float unknown30;
  bool unknown34;
  int unknown38;
};
struct SUpgradeShopScreenPacket : public IScreenData {
  std::string product;                             // +0x8, name is a guess
};
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148
std::string Replace(const std::string &text, const std::string &from, const std::string &to);  // 0x83c254

// A product of the store, as far as the list of the bought ones needs it.
struct SProductDefinition {
  std::string id, unknown18, unknown30, price, unknown60, unknown78, fullPrice;
  int kind;                                        // +0xa8
  std::string sku;                                 // +0xb0
  bool consumable, subscription, unknownca;        // +0xc8
};
struct SBoughtProducts {                           // in CStoreInterface
  char pad0[0x78];
  std::vector<SProductDefinition> waiting;         // +0x78, bought and not shown yet
};
struct SStoreItem {
  unsigned type;
  const char *name;                                // +0x8
};
// What a card of the shop knows of its product; names are ours.
struct SShopCard {
  char pad0[0xd4];
  int index;                                       // +0xd4
  char padd8[0x243 - 0xd8];
  bool unknown243;
  char pad244[0x2e0 - 0x244];
  std::string product, sku;                        // +0x2e0
};

class CUpgradeShopScreen : public CFlagStringConvertor,
                           public CPopupScreenBase,
                           public CDynamicScrollerDelegate,
                           public ITransitionLoader,
                           public CStoreInterfaceDelegate,
                           public CObserver<CTowerUnlockedEvent>,
                           public CObserver<CMonkeyMoneyUpdated>,
                           public CObserver<CFakeSubPurchasedEvent> {
public:
  CUpgradeShopScreen(CGameSystemPointers *systems);  // 0x6f83a0
  virtual ~CUpgradeShopScreen();                   // 0x6f85b0
  virtual void LoadAssets();                       // 0x6f8928
  virtual void Draw();                             // 0x6fd940
  virtual void Init(IScreenData *data);            // 0x6f8af8
  virtual void Uninit();                           // 0x6fd83c
  virtual void UpdateInput(const float &dt);       // 0x6fe740
  virtual void Update(const float &dt);            // 0x6fe824
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6fdba0
  virtual void OnRefresh();                        // 0x70064c
  virtual void PurchaseStarted();                  // 0x6ff214
  virtual void PurchaseEnded();                    // 0x6ff2ec
  virtual void PurchaseFailed(const SProductInfo &product);  // 0x6ff308
  virtual void PurchaseCancelled(std::string id);  // 0x6ffd30
  virtual void RestoreEnded();                     // 0x6ffcfc
  virtual void RestoreFailed();                    // 0x6ffd18
  virtual void ProductPurchased(std::string id);   // 0x6ff324
  virtual void OnBack();                           // 0x6ffd4c
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6fffb4
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x70008c
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x700260
  virtual void On(CTowerUnlockedEvent *event, bool *stop);      // 0x7002a0
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x70032c
  virtual void On(CFakeSubPurchasedEvent *event, bool *stop);   // 0x700564
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x700630
  virtual bool IsReady() { return storeIdle; }     // 0x700288
  virtual void vf6() {}                            // 0x700298

  void BuyCard(SShopCard *card);                   // 0x6fda64, name is a guess
  void ShowHelp(int unused);                       // 0x6fe4d4, name is a guess
  void ShowFeatured();                             // 0x6fed68, name is a guess
  void CreateItems();                              // 0x6f95f0, in the binary
  void TurnMiddle();                               // 0x7000dc, name is a guess

  SUpgradeShopScreenPacket packet;                 // +0x468
  CDeck *deck;                                     // +0x488
  boost::shared_ptr<void> unknown490, unknown4a0;  // +0x490
  CBasePositionableObject *unknown4b0, *unknown4b8;  // +0x4b0
  int unknown4c0, unknown4c4;
  CSpriteButton *button;                           // +0x4c8
  CPlayerCurrencyButton *otherMoney;               // +0x4d0, name is a guess
  CPlayerCurrencyButton *money;                    // +0x4d8
  int unknown4e0;
  void *unknown4e8;
  bool unknown4f0;                                 // +0x4f0
  bool storeIdle;                                  // +0x4f1, no purchase is running
  bool unknown4f2;
  bool noTaps;                                     // +0x4f3, name is a guess
  bool ignoreTap;                                  // +0x4f4
  boost::mutex lock;                               // +0x4f8, what it guards isn't traced
};

CUpgradeShopScreen::CUpgradeShopScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("UpgradeShop", systems), deck(0), unknown4b0(0), unknown4c4(0), button(0), otherMoney(0),
      money(0), unknown4f0(false), storeIdle(true), unknown4f2(false), noTaps(false),
      ignoreTap(false) {
  flags |= STOPS_INPUT;
}

void CUpgradeShopScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "premium_store_building");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
}

void CUpgradeShopScreen::Uninit() {
  if (deck) {
    RemoveObject(deck);
    for (unsigned i = 0; i < static_cast<unsigned>(deck->GetCount()); i++) deck->GetItem(i)->DeleteChildren();
    delete deck;
    deck = 0;
  }
  if (unknown4b0) {
    delete unknown4b0;
    unknown4b0 = 0;
  }
  if (unknown4b8) {
    delete unknown4b8;
    unknown4b8 = 0;
  }
  if (button) {
    delete button;
    button = 0;
  }
  if (otherMoney) {
    delete otherMoney;
    otherMoney = 0;
  }
  if (money) {
    delete money;
    money = 0;
  }
  CPopupScreenBase::Uninit();
}

struct SStoreVirtuals {                            // CStoreInterface by its virtual functions
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void EndRestore();                       // name is a guess
};
struct SGameTime {                                 // GameTime in the binary, 48 bytes
  float delta;
  float unknown4;
  double rest[5];
};

void CUpgradeShopScreen::Update(const float &dt) {
  if (unknown4f0) {
    boost::unique_lock<boost::mutex> guard(lock);
    unknown4f2 = false;
    unknown4f0 = false;
    storeIdle = true;
    reinterpret_cast<SStoreVirtuals *>(systems->store)->EndRestore();
    if (deck) {
      RemoveObject(deck);
      for (unsigned i = 0; i < static_cast<unsigned>(deck->GetCount()); i++) deck->GetItem(i)->DeleteChildren();
      delete deck;
      deck = 0;
    }
    CreateItems();
    ShowAllButtons();
  }
  SGameTime time = reinterpret_cast<const SGameTime &>(dt);
  if (time.delta > 0.5f) time.delta = 0;
  CPopupScreenBase::Update(reinterpret_cast<const float &>(time));
  if (popupState == 6 && !systems->profile->HasSeenHelp(name)) {
    systems->profile->SetSeenHelp(name, true);
    systems->profile->Save(files, true, true);
    ShowHelp(0);
  }
  if (money) money->Update(time.delta);
  if (otherMoney) otherMoney->Update(time.delta);
  if (button) static_cast<CSprite *>(button)->Update(time.delta);
  if (popupState == 2 && !deck->IsBusy() && !screens->Find("TransitionScreen") && !screens->Find("InfoBoxPopUp") &&
      !screens->Find("FakeSubscriptionAwardScreen") && !screens->Find(std::string("ShopPopUp")) &&
      !screens->Find(std::string("ConfirmationScreen")) && !screens->Find(std::string("TransitionScreen")))
    ShowFeatured();
}

static SShopCard *FindCard(CDeck *&deck, const SStoreItem *item) {
  for (unsigned i = 0; i < static_cast<unsigned>(deck->GetCount()); i++) {
    SShopCard *card = reinterpret_cast<SShopCard *>(deck->GetItem(i));
    if (card && (card->sku == item->name || card->product == item->name)) return card;
  }
  return 0;
}
static SShopCard *FindCard(CDeck *&deck, const std::string &name) {
  for (unsigned i = 0; i < static_cast<unsigned>(deck->GetCount()); i++) {
    SShopCard *card = reinterpret_cast<SShopCard *>(deck->GetItem(i));
    if (card && card->product == name) return card;
  }
  return 0;
}

// The card of a product that was bought is brought to the middle and shown as bought.
void CUpgradeShopScreen::ShowFeatured() {
  if (!reinterpret_cast<SBoughtProducts *>(store)->waiting.empty()) {
    std::string id = SProductDefinition(reinterpret_cast<SBoughtProducts *>(store)->waiting.front()).id;
    const SStoreItem *item = FindStoreItem(id);
    SShopCard *card = FindCard(deck, item);
    bool asked = true;
    if (!card) {
      std::string name = Replace(item->name, "_sale", "");
      card = FindCard(deck, name);
      asked = false;
    }
    if (card) {
      bool owned = systems->profile->HasPremiumUpgrade(card->sku);
      bool buys = (asked && !owned) & !card->unknown243;
      if (deck->middle == card->index) {
        if (buys) BuyCard(card);
      } else {
        deck->GoTo(card->index);
        if (buys) return;
      }
    }
    reinterpret_cast<SBoughtProducts *>(store)->waiting.clear();
  }
}

void CUpgradeShopScreen::ShowHelp(int unused) {
  CSprite *sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("premium_store_building", "premium_everything_pack"), false);
  sprite->MoveTo(Vec2(0, 130));
  sprite->SetAnchors(0, 4);
  sprite->SetScale(Vec2(0.44f, 0.44f));
  SInfoBoxPopUpData data;
  data.title = 0x4d;
  data.text = 0x4e;
  data.icon = sprite;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, SAddFlags(0));
  input->Reset();
}

void CUpgradeShopScreen::Draw() {
  CPopupScreenBase::Draw();
  if (unknown4b0) unknown4b0->Draw(true);
  if (unknown4b8) unknown4b8->Draw(true);
  popup25();
  if (money) money->Draw(true);
  if (otherMoney) otherMoney->Draw(true);
}

void CUpgradeShopScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (money) money->Update(dt);
  if (otherMoney) otherMoney->Update(dt);
  if (button) button->UpdateTouches(dt);
}

void CUpgradeShopScreen::OnBack() {
  CBaseScreen::OnBack();
  if (!children.empty()) return;
  if (screens->FindAny("LoadingScreen")) return;
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CUpgradeShopScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item >= 0 && deck) {
    static_cast<CDeck *>(scroller)->DisableButtons(true);
    if (scroller->visible && !static_cast<CDeck *>(scroller)->IsBusy())
      static_cast<CCard *>(scroller->GetItem(item))->DisableButtons(false);
  }
}

void CUpgradeShopScreen::TurnMiddle() {
  CCard *card = static_cast<CCard *>(deck->GetItem(deck->middle));
  if (card && !card->IsBusy()) {
    static_cast<CCardUpgrades *>(card)->Turn();
    CTracking::Get()->Send(CTrackingEvent("shopCardInfo")
                               .Add("itemId", *reinterpret_cast<std::string *>(reinterpret_cast<char *>(card) + 0x2e0)),
                           true, 0, 2);
  }
}

void CUpgradeShopScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (item >= 0 && !deck->IsDragged() && deck->middle == item && !noTaps) {
    if (ignoreTap) {
      ignoreTap = false;
    } else {
      deck->StopAnimation();
      TurnMiddle();
    }
  }
}

void CUpgradeShopScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) ignoreTap = true;
}

void CUpgradeShopScreen::OnRefresh() {
  deck->Refresh();
  if (money) money->PlaceInCorner();
  CPopupScreenBase::OnRefresh();
}

void CUpgradeShopScreen::PurchaseStarted() {
  storeIdle = false;
  STransitionScreenData data;
  data.unknown2c = true;
  data.loader = this;
  data.unknown30 = 25.0f;
  Add(CreateScreen("TransitionScreen", CScreen::Instance()->device, systems), &data, -2, SAddFlags(0));
}

void CUpgradeShopScreen::PurchaseEnded() {
  storeIdle = true;
  unknown4f2 = false;
}
void CUpgradeShopScreen::PurchaseFailed(const SProductInfo &product) {
  storeIdle = true;
  unknown4f2 = false;
}
void CUpgradeShopScreen::PurchaseCancelled(std::string id) {
  storeIdle = true;
  unknown4f2 = false;
}
void CUpgradeShopScreen::RestoreEnded() {
  storeIdle = true;
  unknown4f2 = false;
}
void CUpgradeShopScreen::RestoreFailed() { unknown4f0 = true; }

void CUpgradeShopScreen::On(CTowerUnlockedEvent *event, bool *stop) {
  if (event->tier)
    systems->profile->UnlockLevel4(static_cast<unsigned long>(event->type));
  else
    systems->profile->UnlockTower(static_cast<unsigned long>(event->type));
}

void CUpgradeShopScreen::On(CMonkeyMoneyUpdated *event, bool *stop) {
  if (boost::shared_ptr<CFont>(font) && money)
    money->SetText("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
}

void CUpgradeShopScreen::On(CFakeSubPurchasedEvent *event, bool *stop) {
  ClosePopup();
  systems->screens->Add(CreateScreen("FakeSubscriptionAwardScreen", CScreen::Instance()->device, systems), 0, -1,
                        SAddFlags(0));
}

void CUpgradeShopScreen::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}

CUpgradeShopScreen::~CUpgradeShopScreen() { systems->store->RemoveDelegate(this); }
