// CSpecialtiesScreen: the specialty buildings, as two rows of cards that are bought with Monkey Money.
// The class name is in the binary, member names are ours. Init (0x6cb51c), CreateItems (0x6cbe50), OnButton (0x6cd0f8),
// OnTap (0x6cdf54), the refresh after money changed (0x6cdcfc) and the help pop-up (0x6cce44) aren't written.
// MATCH 0x6cb0ac _ZN18CSpecialtiesScreenD2Ev
// MATCH 0x6cb214 _ZThn392_N18CSpecialtiesScreenD1Ev
// MATCH 0x6cb21c _ZThn1032_N18CSpecialtiesScreenD1Ev
// MATCH 0x6cb224 _ZN18CSpecialtiesScreenD0Ev
// MATCH 0x6cb23c _ZThn392_N18CSpecialtiesScreenD0Ev
// MATCH 0x6cb258 _ZThn1032_N18CSpecialtiesScreenD0Ev
// MATCH 0x6cb274 _ZN18CSpecialtiesScreen6OnBackEv
// MATCH 0x6cb2d4 _ZN18CSpecialtiesScreen4DrawEv
// MATCH 0x6cb348 _ZN18CSpecialtiesScreen10LoadAssetsEv
// MATCH 0x6ccc74 _ZN18CSpecialtiesScreen11UpdateInputERKf
// MATCH 0x6cccf8 _ZN18CSpecialtiesScreen6UpdateERKf
// MATCH 0x6cd048 _ZN18CSpecialtiesScreen4ShowEv
// MATCH 0x6cd0cc _ZN18CSpecialtiesScreen6UninitEv
// MATCH 0x6cdf2c _ZN18CSpecialtiesScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6cdf40 _ZThn1024_N18CSpecialtiesScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6ce308 _ZN18CSpecialtiesScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6ce364 _ZThn1024_N18CSpecialtiesScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6ce3c0 _ZN18CSpecialtiesScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6ce3c4 _ZThn1032_N18CSpecialtiesScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6ce3cc _ZN18CSpecialtiesScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6ce3f4 _ZN18CSpecialtiesScreen8SetStateEi
// MATCH 0x6ce430 _ZN18CSpecialtiesScreen9OnRefreshEv
// MATCH 0x6cdf54 _ZN18CSpecialtiesScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6ce300 _ZThn1024_N18CSpecialtiesScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x6cce44 _ZN18CSpecialtiesScreen8ShowHelpEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../coop/popup.h"
#include "../hud/card.h"
#include "../hud/currency_button.h"
#include "../hud/dynamic_scroller.h"
#include "../hud/events.h"
#include "../hud/info_box_pop_up.h"
#include "menu_systems.h"

class CMonkeyMoneyUpdated : public IEvent {
public:
  unsigned long money;
};

// What a card says about its building.
struct SSpecialtyInfo {
  char pad0[0x98];
  std::vector<std::string *> tiers;                  // +0x98, names are a guess
};

// The card of one building. It is made in the specialty building items (0x5157bc); names are ours.
class CSpecialtyCard : public CCard, public IButtonDelegate {
public:
  virtual ~CSpecialtyCard();
  void SetTier(std::string building, SSpecialtyInfo *info, int tier);  // 0x519428

  void *unknown198;
  std::string building;                            // +0x1a0
  SSpecialtyInfo *info;                            // +0x1b8
};

struct IMainMenuPause {
  virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
  virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
  virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
  virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
  virtual void vf24(); virtual void vf25();
  virtual void Pause();                            // slot 26, names are a guess
  virtual void Resume();
};

class CSpecialtiesScreen : public CPopupScreenBase,
                           public CDynamicScrollerDelegate,
                           public CObserver<CMonkeyMoneyUpdated> {
public:
  CSpecialtiesScreen(CGameSystemPointers *systems);
  virtual ~CSpecialtiesScreen();                   // 0x6cb0ac
  virtual void LoadAssets();                       // 0x6cb348
  virtual void Init(IScreenData *data);            // 0x6cb51c
  virtual void Uninit();                           // 0x6cd0cc
  virtual void Show();                             // 0x6cd048
  virtual void OnBack();                           // 0x6cb274
  virtual void OnRefresh();                        // 0x6ce430
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6ce3cc
  virtual void Update(const float &dt);            // 0x6cccf8
  virtual void UpdateInput(const float &dt);       // 0x6ccc74
  virtual void Draw();                             // 0x6cb2d4
  virtual void SetState(int state);                // 0x6ce3f4
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6cd0f8
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6ce308
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x6cdf54
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x6cdf2c
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x6ce3c0

  void ShowHelp();                                 // 0x6cce44, name is a guess
  void UpdateCards();                              // 0x6cdcfc, name is a guess

  CBasePositionableObject *cards;                  // +0x418
  CDeck *fronts, *backs;                           // +0x420, names are a guess
  CSpriteButton *helpButton;                       // +0x430
  boost::shared_ptr<CFont> priceFont, itemFont, textFont;  // +0x438
  CTextObject *description;                        // +0x468, name is a guess
  CSprite *icon;                                   // +0x470, name is a guess
  CPlayerCurrencyButton *money;                    // +0x478
  bool wantsToClose;                               // +0x480, name is a guess
  bool unknown481;                                 // +0x481, the next tap is left out
};

CSpecialtiesScreen::~CSpecialtiesScreen() {}

void CSpecialtiesScreen::OnBack() {
  CBaseScreen::OnBack();
  if (popupState == 2 && !wantsToClose && !closing && children.empty()) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CSpecialtiesScreen::Draw() {
  isDirty = false;
  CPopupScreenBase::Draw();
  if (money) money->Draw(true);
  popup25();
  if (description) description->Draw(true);
  if (icon) icon->Draw(true);
}

void CSpecialtiesScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "speciality_popup");
  StartUsingAsset(CAssetBag::TEXTURE, "speciality_buildings_images");
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_36");
}

void CSpecialtiesScreen::UpdateInput(const float &dt) {
  if (fronts && fronts->IsBusy()) return;
  if (backs && backs->IsBusy()) return;
  if (popupState == 2 && !wantsToClose && !closing) {
    CPopupScreenBase::UpdateInput(dt);
    if (money) money->UpdateTouches(dt);
  }
}

void CSpecialtiesScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 2 && wantsToClose) {
    ClosePopup();
    reinterpret_cast<IMainMenuPause *>(screens->FindFromSelf("MainMenuScreen"))->Resume();
  }
  if (popupState == 6 && !systems->profile->HasSeenHelp(name)) {
    systems->profile->SetSeenHelp(name, true);
    systems->profile->Save(files, true, true);
    ShowHelp();
  }
  if (money) money->Update(dt);
  if (description) description->Update(dt);
  if (backs) backs->Update(dt);
}

void CSpecialtiesScreen::Show() {
  CPopupScreenBase::Show();
  reinterpret_cast<IMainMenuPause *>(screens->FindFromSelf("MainMenuScreen"))->Pause();
}

void CSpecialtiesScreen::ShowHelp() {
  if (money) money->ShowPlus(false);
  CSprite *sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("speciality_popup", "specialty_pop_up_icon"), false);
  sprite->MoveTo(Vec2(-5, 125));
  sprite->SetAnchors(0, 4);
  SInfoBoxPopUpData data;
  data.title = 0x5a;
  data.text = 0x5b;
  data.icon = sprite;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, SAddFlags(0));
}

void CSpecialtiesScreen::Uninit() {
  if (money) {
    delete money;
    money = 0;
  }
  CPopupScreenBase::Uninit();
}

void CSpecialtiesScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) unknown481 = true;
}

void CSpecialtiesScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item >= 0 && fronts) {
    static_cast<CDeck *>(scroller)->DisableButtons(true);
    if (scroller->visible) static_cast<CCard *>(scroller->GetItem(item))->vf49();
  }
}

void CSpecialtiesScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (!scroller->visible) return;
  if (static_cast<CDeck *>(scroller)->before != item) return;
  if (unknown481) {
    unknown481 = false;
    return;
  }
  if (scroller == fronts) {
    scroller->StopAnimation();
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(fronts->GetItem(item));
    if (card->building == "SpecialtyLand.json" || card->IsBusy()) return;
    fronts->animates = false;
    card->SetParent(cards);
    card->Hide(false, true);
    fronts->RaiseOut();
    backs->Reset();
    backs->ScrollTo(0);
    backs->GoTo(backs->middle);
    backs->before = backs->middle;
    for (int i = 0; i < 4; i++)
      static_cast<CSpecialtyCard *>(backs->GetItem(i))->SetTier(card->building, card->info, i);
    CSpecialtyCard *first = static_cast<CSpecialtyCard *>(backs->GetItem(0));
    first->SetParent(cards);
    first->Show(false, true);
    backs->WaitThenSpread();
    description->SetText(systems->loc->GetText(*card->info->tiers.back(), 0));
    description->visible = true;
    icon->visible = true;
  } else if (scroller == backs) {
    CSpecialtyCard *card = static_cast<CSpecialtyCard *>(backs->GetItem(item));
    if (card->IsBusy()) return;
    card->SetParent(cards);
    card->Hide(true, true);
    backs->DisableButtons(true);
    backs->Gather();
    CSpecialtyCard *front = static_cast<CSpecialtyCard *>(fronts->GetItem(fronts->before));
    front->SetParent(cards);
    front->Show(true, true);
    fronts->WaitThenDrop();
    description->visible = false;
    icon->visible = false;
    fronts->animates = true;
  }
}

void CSpecialtiesScreen::On(CMonkeyMoneyUpdated *event, bool *stop) { UpdateCards(); }

void CSpecialtiesScreen::OnChildScreen(const std::string &name, bool opens) {
  ShowAllButtons();
  if (money) money->ShowPlus(true);
}

void CSpecialtiesScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  switch (state) {
  case 3:
  case 4:
  case 5:
    description->visible = false;
    icon->visible = false;
  }
}

void CSpecialtiesScreen::OnRefresh() {
  fronts->Refresh();
  backs->Refresh();
  if (money) money->PlaceInCorner();
  CPopupScreenBase::OnRefresh();
}
