// CTowerInfoScreen: the tower almanac. One deck has a card for each tower, the other the four tiers of upgrades of the
// tower that the player tapped.
// MATCH 0x6d46a8 _GLOBAL__sub_I_TowerInfoScreen.cpp
// MATCH 0x6d5230 _ZN16CTowerInfoScreenC2EP19CGameSystemPointers
// MATCH 0x6d5334 _ZN16CTowerInfoScreenD2Ev
// MATCH 0x6d54f4 _ZThn392_N16CTowerInfoScreenD1Ev
// MATCH 0x6d54fc _ZThn1032_N16CTowerInfoScreenD1Ev
// MATCH 0x6d5504 _ZThn1040_N16CTowerInfoScreenD1Ev
// MATCH 0x6d550c _ZThn1048_N16CTowerInfoScreenD1Ev
// MATCH 0x6d5514 _ZN16CTowerInfoScreenD0Ev
// MATCH 0x6d552c _ZThn392_N16CTowerInfoScreenD0Ev
// MATCH 0x6d5548 _ZThn1032_N16CTowerInfoScreenD0Ev
// MATCH 0x6d5564 _ZThn1040_N16CTowerInfoScreenD0Ev
// MATCH 0x6d5580 _ZThn1048_N16CTowerInfoScreenD0Ev
// MATCH 0x6d559c _ZN16CTowerInfoScreen6OnBackEv
// MATCH 0x6d55f4 _ZN16CTowerInfoScreen4DrawEv
// MATCH 0x6d5618 _ZN16CTowerInfoScreen10LoadAssetsEv
// MATCH 0x6d5bf0 _ZN16CTowerInfoScreen4InitEP11IScreenData
// MATCH 0x6d60b0 _ZN16CTowerInfoScreen8AddDecksEv
// MATCH 0x6d6b38 _ZN16CTowerInfoScreen11UpdateInputERKf
// MATCH 0x6d6bc4 _ZN16CTowerInfoScreen6UpdateERKf
// MATCH 0x6d6c74 _ZN16CTowerInfoScreen8ShowHelpEi
// MATCH 0x6d6e80 _ZN16CTowerInfoScreen12ShowUnlockedEv
// MATCH 0x6d6fe0 _ZN16CTowerInfoScreen4ShowEv
// MATCH 0x6d707c _ZN16CTowerInfoScreen6UninitEv
// MATCH 0x6d7100 _ZN16CTowerInfoScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d74b8 _ZThn392_N16CTowerInfoScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d74c0 _ZN16CTowerInfoScreen2OnEP16CRoundEndedEventPb
// MATCH 0x6d7500 _ZThn1048_N16CTowerInfoScreen2OnEP16CRoundEndedEventPb
// MATCH 0x6d7548 _ZN16CTowerInfoScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6d75c8 _ZThn1024_N16CTowerInfoScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6d7648 _ZN16CTowerInfoScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6d7824 _ZThn1024_N16CTowerInfoScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6d782c _ZN16CTowerInfoScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6d7840 _ZThn1024_N16CTowerInfoScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6d7854 _ZN16CTowerInfoScreen15PurchaseStartedEv
// MATCH 0x6d7924 _ZThn1032_N16CTowerInfoScreen15PurchaseStartedEv
// MATCH 0x6d792c _ZN16CTowerInfoScreen13PurchaseEndedEv
// MATCH 0x6d7938 _ZThn1032_N16CTowerInfoScreen13PurchaseEndedEv
// MATCH 0x6d7944 _ZN16CTowerInfoScreen14PurchaseFailedERK12SProductInfo
// MATCH 0x6d7950 _ZThn1032_N16CTowerInfoScreen14PurchaseFailedERK12SProductInfo
// MATCH 0x6d795c _ZN16CTowerInfoScreen16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d79e4 _ZThn1032_N16CTowerInfoScreen16ProductPurchasedENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d79ec _ZN16CTowerInfoScreen12RestoreEndedEv
// MATCH 0x6d79f8 _ZThn1032_N16CTowerInfoScreen12RestoreEndedEv
// MATCH 0x6d7a04 _ZN16CTowerInfoScreen13RestoreFailedEv
// MATCH 0x6d7a10 _ZThn1032_N16CTowerInfoScreen13RestoreFailedEv
// MATCH 0x6d7a1c _ZN16CTowerInfoScreen17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d7a28 _ZThn1032_N16CTowerInfoScreen17PurchaseCancelledENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d7a34 _ZN16CTowerInfoScreen7IsReadyEv
// MATCH 0x6d7a3c _ZThn1040_N16CTowerInfoScreen7IsReadyEv
// MATCH 0x6d7a44 _ZN16CTowerInfoScreen3vf6Ev
// MATCH 0x6d7a48 _ZThn1040_N16CTowerInfoScreen3vf6Ev
// MATCH 0x6d7a4c _ZN16CTowerInfoScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6d7a50 _ZN16CTowerInfoScreen9OnRefreshEv
// MATCH 0x6d7a74 _ZN20STowerInfoScreenDataD0Ev
// MATCH 0x6d7a78 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv16CTowerInfoScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x6d7b28 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv16CTowerInfoScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../bloon/flag_string_convertor.h"
#include "../coop/popup.h"
#include "../coop/transition_screen.h"
#include "../hud/animation_system.h"
#include "../hud/events.h"
#include "../hud/font.h"
#include "../hud/info_box_pop_up.h"
#include "../hud/store.h"
#include "tower_info_item.h"
#include "tower_upgrade_item.h"

bool AreTexturesLoading(class CTextureLoader *loader);  // 0x8478b4
void UnloadTexture(const std::string &name);       // 0x8298d4, name is a guess
void PlayGameSound(int sound);                     // 0x433794
void ShowMessageBox(std::string title, std::string text);  // 0x77cea0, of the system

// Only what the almanac calls, the class is in src/screen/ on another branch.
class CMainMenuScreen : public CBloonsBaseScreen {
public:
  virtual void menu25();
  virtual void menu26();
  virtual void menu27();
  char pad188[0x7dc - 0x188];
  bool showsAlmanac;                               // +0x7dc, name is a guess
};

struct STowerInfoScreenData : public IScreenData {
  STowerInfoScreenData() : fromMenu(true), showsUpgrades(false), type(2), menu(0) {}
  bool fromMenu;                                   // +0x8, not from a battle
  bool showsUpgrades;                              // +0x9, of the tower at once
  unsigned long type;                              // +0x10, the first tower to show
  CMainMenuScreen *menu;                           // +0x18
};

class CTowerInfoScreen : public CPopupScreenBase,
                         public CDynamicScrollerDelegate,
                         public CStoreInterfaceDelegate,
                         public ITransitionLoader,
                         public CObserver<CRoundEndedEvent> {
public:
  CTowerInfoScreen(CGameSystemPointers *systems);
  virtual ~CTowerInfoScreen();
  virtual void OnBack();
  virtual void Draw();
  virtual void LoadAssets();
  virtual void Init(IScreenData *data);
  void AddDecks();                                 // names without `virtual` are guesses
  virtual void UpdateInput(const float &dt);
  virtual void Update(const float &dt);
  void ShowHelp(int);
  void ShowUnlocked();
  virtual void Show();
  virtual void Uninit();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);
  virtual void On(CRoundEndedEvent *event, bool *stop);
  virtual void OnTap(CDynamicScroller *scroller, int item);
  virtual void OnMiddle(CDynamicScroller *scroller, int item);
  virtual void OnTouch(CDynamicScroller *scroller, int item);
  virtual void PurchaseStarted();
  virtual void PurchaseEnded();
  virtual void PurchaseFailed(const SProductInfo &product);
  virtual void PurchaseCancelled(std::string id);
  virtual void RestoreEnded();
  virtual void RestoreFailed();
  virtual void ProductPurchased(std::string id);
  virtual bool IsReady();
  virtual void vf6();
  virtual void OnChildScreen(const std::string &name, bool opens);
  virtual void OnRefresh();

private:
  STowerInfoScreenData options;                    // +0x428
  CBasePositionableObject *middle;                 // +0x448
  int tiers;                                       // +0x450
  CBasePositionableObject *cards;                  // +0x458, the deck of upgrades is in it
  CSpriteButton *helpButton;                       // +0x460
  CDeck *towers, *upgrades;                        // +0x468
  boost::shared_ptr<CFont> nameFont, titleFont, textFont;  // +0x478
  bool isStoreReady;                               // +0x4a8
  bool hasShownUnlocked;                           // +0x4a9
  bool ignoresTap;                                 // +0x4aa
  bool unknown4ab;
  int unknown4ac, unknown4b0;
  bool isTowerDeck;                                // +0x4b4
};

CTowerInfoScreen::CTowerInfoScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("TowerInfoScreen", systems), tiers(4), cards(0), helpButton(0), towers(0), upgrades(0), hasShownUnlocked(false),
      ignoresTap(false), unknown4ab(false), unknown4ac(0), unknown4b0(0), isTowerDeck(true) {
  flags |= STOPS_INPUT;
}

CTowerInfoScreen::~CTowerInfoScreen() { systems->store->RemoveDelegate(this); }

void CTowerInfoScreen::OnBack() {
  CBaseScreen::OnBack();
  if (popupState == 2 && !closing && children.empty()) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CTowerInfoScreen::Draw() {
  isDirty = false;
  CPopupScreenBase::Draw();
  popup25();
}

void CTowerInfoScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "basic_avatars");
  StartUsingAsset(CAssetBag::TEXTURE, "towers_almanac_upgrades");
  StartUsingAsset(CAssetBag::TEXTURE, "towers_almanac_spritesheet");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "premium_store_building");
  textFont = fonts->GetFont("oetztype_20");
  titleFont = fonts->GetFont("oetztype_24");
  nameFont = fonts->GetFont("oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_20");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
}

void CTowerInfoScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  unknown1fc = true;
  unknown1fd = true;
  store->AddDelegate(this);
  if (data) options = *static_cast<STowerInfoScreenData *>(data);
  if (!options.fromMenu) Observe(systems->events);
  if (!systems->profile->HasSeenHelp(name)) waitsForHelp = true;
  middle = new CBasePositionableObject;
  middle->MoveTo(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2));
  AddCornerBehind("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCornerBehind("newshared", "newshared_vines", 1, 1, 1, 1);
  AddCornerBehind("towers_almanac_spritesheet", "towers_stones", 2, 1, 1, 0);
  AddCornerBehind("towers_almanac_spritesheet", "towers_stones", 3, 1, 1, 1);
  SetTitle(188);
  AddCloseButton(0, "");
  cards = new CBasePositionableObject;
  cards->MoveTo(Vec2(0, -38));
  AddOnTop(cards, 0, true, true);
  AddDecks();
  helpButton = AddHelpButton(this, "Help");
}

void CTowerInfoScreen::AddDecks() {
  static const unsigned long kTowers[] = {2,     0x800000, 0x400000, 0x200000, 4,      8,      0x10,   0x20,    0x40,   0x80,    0x100,
                                          0x200, 0x400,    0x800,    0x1000,   0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000};
  int height = CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch.json", true), 0)
                   .GetScaledHeight();
  towers = new CDeck(this, Vec2(0, 0), Vec2(CScreen::Instance()->unknown44[0], height));
  AddOnTop(towers, 0, true, true);
  towers->AddArrows(this);
  size_t i = 0;
  unsigned count = 0, wanted = 0;
  for (; i < sizeof(kTowers) / sizeof(*kTowers); i++) {
    unsigned long type = kTowers[i];
    std::string unused;                            // the original has a local like this too: its clean-up is there, empty
    STowerInfo *info = systems->towerFactory->GetInfoByType(type);
    if (info->needsUnlock && !systems->profile->IsTowerUnlocked(type)) continue;
    CCompoundSprite *background =
        new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch.json", true), 0);
    std::string sprite = systems->towerFactory->Name(0, type) + "_avatar";
    CSprite *avatar = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("basic_avatars", sprite), false);
    avatar->MoveTo(Vec2(0, -20 - avatar->halfSize.y));
    CCompoundSprite *glow = 0;
    if (info->isNew && systems->profile->GetTowerXP(type) < 20) {
      std::string folder = "Assets/JSON/ScreenDefinitions/MainMenu/";
      glow = new CCompoundSprite(Vec2(0, avatar->GetY()),
                                 textures->GetCompoundSprite(folder, "offer_rotating_glow_compoundsprite.json", true), 0);
      glow->timeline->Loop(false);
    }
    CTowerInfoItem *item = new CTowerInfoItem(avatar, glow, type, info, 0, nameFont, background, systems, this, transitions);
    towers->Add(item);
    if (type == options.type) {
      wanted = count;
    } else {
      count++;
    }
  }
  towers->AddDelegate(this);
  towers->ScrollTo(-(float)wanted);
  towers->GoTo(towers->GetMiddle());
  towers->before = towers->GetMiddle();
  OnMiddle(towers, towers->GetMiddle());

  upgrades = new CDeck(this, Vec2(0, 38), Vec2(CScreen::Instance()->unknown44[0], height));
  upgrades->SetParent(cards);
  upgrades->AddArrows(this);
  for (int i = 0; i < tiers; i++) {
    CCompoundSprite *background =
        new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch_x_2.json", true), 0);
    CTowerUpgradeItem *item = new CTowerUpgradeItem(background, systems, titleFont, textFont, this);
    upgrades->Add(item);
  }
  upgrades->AddDelegate(this);
  upgrades->ScrollTo(0);
  upgrades->GoTo(upgrades->GetMiddle());
  upgrades->before = upgrades->GetMiddle();
  upgrades->visible = false;
}

void CTowerInfoScreen::UpdateInput(const float &dt) {
  if (towers && towers->IsBusy()) return;
  if (upgrades && upgrades->IsBusy()) return;
  if (options.showsUpgrades) {
    OnTap(towers, towers->before);
    options.showsUpgrades = false;
  }
  CPopupScreenBase::UpdateInput(dt);
  if (helpButton) helpButton->UpdateTouches(dt);
}

void CTowerInfoScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 6) {
    if (!AreTexturesLoading((class CTextureLoader *)unknown10) && !systems->profile->HasSeenHelp(name)) {
      systems->profile->SetSeenHelp(name, true);
      systems->profile->Save(files, true, true);
      ShowHelp(0);
    }
  }
  if (popupState == 2 && !hasShownUnlocked) {
    ShowUnlocked();
    hasShownUnlocked = true;
  }
}

void CTowerInfoScreen::ShowHelp(int) {
  CCompoundSprite *icon = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "tower_lineup.json", true), 0);
  icon->MoveTo(Vec2(0, 130));
  icon->SetAnchors(0, 4);
  SInfoBoxPopUpData data;
  data.title = 87;
  data.text = 88;
  data.icon = icon;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  input->Reset();
}

void CTowerInfoScreen::ShowUnlocked() {
  int first = -1;
  for (unsigned i = 0; i < (unsigned)towers->GetItems().size(); i++) {
    CTowerInfoItem *item = static_cast<CTowerInfoItem *>(towers->GetItem(i));
    if (i > 0 && !item->padlock->visible) {
      std::string tower = systems->towerFactory->GetName(item->type);
      if (!systems->profile->HasSeenUnlock(tower)) {
        item->Unlock();
        if (first == -1 || i < (unsigned)first) first = i;
        systems->profile->SetSeenUnlock(tower, true);
      }
    }
    if (item->hasNew) {
      if (first == -1 || i < (unsigned)first) first = i;
    }
  }
  if (first == -1) return;
  towers->ScrollTo(-(float)first);
  towers->GoTo(towers->GetMiddle());
  towers->before = towers->GetMiddle();
  OnMiddle(towers, towers->GetMiddle());
}

void CTowerInfoScreen::Show() {
  CPopupScreenBase::Show();
  if (options.menu) options.menu->showsAlmanac = true;
  if (options.fromMenu) static_cast<CMainMenuScreen *>(screens->FindFromSelf("MainMenuScreen"))->menu26();
}

void CTowerInfoScreen::Uninit() {
  for (unsigned i = 0; i < (unsigned)towers->GetItems().size(); i++) {
    CTowerInfoItem *item = static_cast<CTowerInfoItem *>(towers->GetItem(i));
    if (item && item->unknown1c8) UnloadTexture(item->unknown1c8->name);
  }
  CPopupScreenBase::Uninit();
  if (options.menu) options.menu->showsAlmanac = false;
}

void CTowerInfoScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (towers && isTowerDeck) towers->OnButton(button, event);
  if (upgrades) upgrades->OnButton(button, event);
  if (button == closeButton) {
    if (options.fromMenu) static_cast<CMainMenuScreen *>(screens->FindFromSelf("MainMenuScreen"))->menu27();
    systems->profile->Save(files, true, true);
    ClosePopup();
    input->Reset();
  } else if (button == helpButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CTowerInfoScreen::ShowHelp), this));
    input->Reset();
  } else if (button->name == "UnlockTower") {
    if (!towers->visible) return;
    ignoresTap = true;
    CTowerInfoItem *item = static_cast<CTowerInfoItem *>(towers->GetItem(towers->GetMiddle()));
    store->Find("btd5towerlevelup");
    systems->profile->SetUnlocking(item->type);
    if (systems->store->GetState() == CStoreInterface::READY) {
      std::string tower = systems->towerFactory->GetFile(item->type);
      systems->profile->Save(files, true, true);
      systems->store->BuyProduct("btd5towerlevelup", name, tower);
    } else {
      ShowMessageBox(loc->GetText(3143, 0), loc->GetText(store->GetState() == CStoreInterface::NOT_ALLOWED ? 3145 : 468, 0));
    }
  }
}

void CTowerInfoScreen::On(CRoundEndedEvent *event, bool *stop) {
  if (systems->mode->unknown80 == 1 || systems->mode->map == 5) return;
  ClosePopup();
  input->Reset();
}

void CTowerInfoScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item >= 0 && towers) {
    static_cast<CDeck *>(scroller)->DisableButtons(true);
    if (scroller->visible) static_cast<CCard *>(scroller->GetItem(item))->DisableButtons(false);
    if (popupState == 2) static_cast<CTowerInfoItem *>(towers->GetItem(item))->PlayNew();
  }
}

void CTowerInfoScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (!scroller->visible || static_cast<CDeck *>(scroller)->before != item) return;
  if (ignoresTap) {
    ignoresTap = false;
    return;
  }
  if (scroller == towers) {
    scroller->StopAnimation();
    CTowerInfoItem *tower = static_cast<CTowerInfoItem *>(towers->GetItem(item));
    if (tower->IsBusy()) return;
    isTowerDeck = false;
    towers->animates = false;
    tower->SetParent(cards);
    tower->Hide(false, true);
    towers->RaiseOut();
    upgrades->Reset();
    upgrades->ScrollTo(0);
    upgrades->GoTo(upgrades->GetMiddle());
    upgrades->before = upgrades->GetMiddle();
    for (int i = 0; i < tiers; i++) {
      static_cast<CTowerUpgradeItem *>(upgrades->GetItem(i))->SetUpgrades(tower->type, tower->info, i);
    }
    CCard *card = static_cast<CCard *>(upgrades->GetItem(0));
    card->SetParent(cards);
    card->Show(false, true);
    upgrades->WaitThenSpread();
  } else if (scroller == upgrades) {
    CCard *card = static_cast<CCard *>(scroller->GetItem(item));
    if (card->IsBusy()) return;
    card->SetParent(cards);
    card->Hide(true, true);
    upgrades->Gather();
    CCard *tower = static_cast<CCard *>(towers->GetItem(towers->before));
    tower->SetParent(cards);
    tower->Show(true, true);
    towers->WaitThenDrop();
    isTowerDeck = true;
    towers->animates = true;
  }
}

void CTowerInfoScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) ignoresTap = true;
}

void CTowerInfoScreen::PurchaseStarted() {
  isStoreReady = false;
  STransitionScreenData data;
  data.unknown2c = true;
  data.loader = this;
  data.unknown30 = 25;
  Add(CreateScreen("TransitionScreen", CScreen::Instance()->device, systems), &data, -2, 0);
}

void CTowerInfoScreen::PurchaseEnded() { isStoreReady = true; }

void CTowerInfoScreen::PurchaseFailed(const SProductInfo &product) { isStoreReady = true; }

void CTowerInfoScreen::ProductPurchased(std::string id) {
  isStoreReady = true;
  if (id == "btd5towerlevelup") {
    CTowerInfoItem *item = static_cast<CTowerInfoItem *>(towers->GetItem(towers->before));
    item->vf49();
    item->PlayNew();
    PlayGameSound(15);
  }
}

void CTowerInfoScreen::RestoreEnded() { isStoreReady = true; }

void CTowerInfoScreen::RestoreFailed() { isStoreReady = true; }

void CTowerInfoScreen::PurchaseCancelled(std::string id) { isStoreReady = true; }

bool CTowerInfoScreen::IsReady() { return isStoreReady; }

void CTowerInfoScreen::vf6() {}

void CTowerInfoScreen::OnChildScreen(const std::string &name, bool opens) { ShowAllButtons(); }

void CTowerInfoScreen::OnRefresh() {
  towers->Refresh();
  upgrades->Refresh();
  CPopupScreenBase::OnRefresh();
}
