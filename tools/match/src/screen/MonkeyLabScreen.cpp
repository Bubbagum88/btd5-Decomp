// The Monkey Lab: a deck of cards, one for each upgrade, that are bought with tokens and can be switched off again.
// Its cards come from Assets/JSON/ScreenDefinitions/MainMenu/LabShop.json, their levels from Assets/JSON/LabDefinitions.
// MATCH 0x6924f8 _ZN16CMonkeyLabScreenC2EP19CGameSystemPointers
// MATCH 0x6925dc _ZN16CMonkeyLabScreenD2Ev
// NEAR  0x69261c _ZThn392_N16CMonkeyLabScreenD1Ev
// NEAR  0x692660 _ZThn1032_N16CMonkeyLabScreenD1Ev
// MATCH 0x6926a0 _ZN16CMonkeyLabScreenD0Ev
// NEAR  0x6926e8 _ZThn392_N16CMonkeyLabScreenD0Ev
// NEAR  0x692734 _ZThn1032_N16CMonkeyLabScreenD0Ev
// MATCH 0x69277c _ZN16CMonkeyLabScreen4vf19Ev
// MATCH 0x6927d8 _ZN16CMonkeyLabScreen3vf2Ev
// MATCH 0x6929f0 _ZN16CMonkeyLabScreen4InitEP11IScreenData
// NEAR  0x692fbc _ZN16CMonkeyLabScreen11CreateItemsEv
// MATCH 0x693d24 _ZN16CMonkeyLabScreen4vf18ERK9STimeStep
// MATCH 0x693d88 _ZN16CMonkeyLabScreen15UpdateFixedStepERKf
// MATCH 0x694208 _ZN16CMonkeyLabScreen8ShowHelpEi
// MATCH 0x69456c _ZN16CMonkeyLabScreen3BuyEv
// MATCH 0x694a14 _ZN16CMonkeyLabScreen6UninitEv
// MATCH 0x694a64 _ZN16CMonkeyLabScreen4vf10Ev
// MATCH 0x694b38 _ZN16CMonkeyLabScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6950a4 _ZN16CMonkeyLabScreen8FlipCardEv
// MATCH 0x6950bc _ZN16CMonkeyLabScreen13ShowNotEnoughEi
// MATCH 0x695194 _ZThn392_N16CMonkeyLabScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x69519c _ZN16CMonkeyLabScreen10UpdateItemEP14CMonkeyLabItem
// MATCH 0x69530c _ZN16CMonkeyLabScreen14GetDescriptionEP14CMonkeyLabItem
// MATCH 0x695a94 _ZN16CMonkeyLabScreen12UpdateTokensEv
// MATCH 0x695c44 _ZN16CMonkeyLabScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x695c58 _ZThn1024_N16CMonkeyLabScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x695c6c _ZN16CMonkeyLabScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x695dd8 _ZThn1024_N16CMonkeyLabScreen8OnMiddleEP16CDynamicScrolleri
// NEAR  0x695de0 _ZN16CMonkeyLabScreen5OnTapEP16CDynamicScrolleri
// NEAR  0x695e58 _ZThn1024_N16CMonkeyLabScreen5OnTapEP16CDynamicScrolleri
// MATCH 0x695ed8 _ZN16CMonkeyLabScreen2OnEP14CTokensUpdatedPb
// MATCH 0x696080 _ZThn1032_N16CMonkeyLabScreen2OnEP14CTokensUpdatedPb
// MATCH 0x696088 _ZN16CMonkeyLabScreen13OnChildClosedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6960c4 _ZN16CMonkeyLabScreen4vf11Ev
// MATCH 0x6960ec _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv16CMonkeyLabScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x69619c _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv16CMonkeyLabScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include "../constants/log_channels.h"
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "monkey_lab.h"
#include "analytics.h"
#include "json_wrapper.h"
#include "base_factory.h"

#define LAB_FILE "Game/Screens/Generic/Menu/MonkeyLabScreen.cpp"

class CMonkeyLabScreen : public CPopupScreenBase, public CDynamicScrollerDelegate, public CObserver<CTokensUpdated> {
public:
  CMonkeyLabScreen(CGameSystemPointers *systems);  // 0x6924f8
  virtual ~CMonkeyLabScreen();                     // 0x6925dc
  virtual void vf2();                              // 0x6927d8, loads what it shows
  virtual void Init(IScreenData *data);            // 0x6929f0
  virtual void Uninit();                           // 0x694a14
  virtual void vf10();                             // 0x694a64, the back key
  virtual void vf11();                             // 0x6960c4
  virtual void OnChildClosed(const std::string &name, bool unknown);  // 0x696088
  virtual void UpdateFixedStep(const float &dt);   // 0x693d88, Process in the binary's text
  virtual void vf18(const STimeStep &step);        // 0x693d24
  virtual void vf19();                             // 0x69277c, draws
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x694b38
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x695c6c
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x695de0
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x695c44
  virtual void On(CTokensUpdated *event, bool *stop);  // 0x695ed8

  void CreateItems();                              // 0x692fbc, in the binary; the names from here on are ours
  void ShowHelp(int unknown);                      // 0x694208
  void Buy();                                      // 0x69456c
  void FlipCard();                                 // 0x6950a4
  void ShowNotEnough(int unknown);                 // 0x6950bc
  void UpdateItem(CMonkeyLabItem *item);           // 0x69519c
  std::string GetDescription(CMonkeyLabItem *item);  // 0x69530c
  void UpdateTokens();                             // 0x695a94

private:
  CMonkeyLabItem *GetItem() { return static_cast<CMonkeyLabItem *>(deck->GetItem(deck->middle)); }
  unsigned GetLevel(CMonkeyLabItem *item) { return item->GetLevel(systems->profile->GetLabValue(item->name)); }
  unsigned GetPrice(CMonkeyLabItem *item) { return item->GetPrice(systems->profile->GetLabValue(item->name)); }
  void UpdateLevel() {
    CMonkeyLabItem *item = GetItem();
    if (item) item->SetLevel(GetLevel(item));
  }
  void UpdatePrice() {
    CMonkeyLabItem *item = GetItem();
    if (item) item->SetPrice(GetPrice(item));
  }

  int playing;                                     // +0x418, 1 while `glow` comes and goes; never set in this file
  int fadeIn, stay, fadeOut;                       // +0x41c, transitions of `glow`
  CSprite *glow;                                   // +0x428
  CDeck *deck;                                     // +0x430
  bool unknown438;                                 // a tap does nothing while it is set
  int unknown43c, unknown440;
  bool handled;                                    // +0x444, a button took the touch, so the card doesn't turn
  int unknown448;                                  // a transition, never made in this file
  int pending;                                     // +0x44c, 1 = no, 2 = buy
  CSpriteButtonExtra *tokensBar;                   // +0x450
  bool unknown458;
  bool asking;                                     // +0x459, the pop-up for more tokens is open
  CBasePositionableObject *holder;                 // +0x460
  CSpriteButtonExtra *helpButton;                  // +0x468
};

CMonkeyLabScreen::CMonkeyLabScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("MonkeyLabScreen", systems), playing(0), fadeIn(-1), stay(-1), fadeOut(-1), glow(0), deck(0), unknown438(false),
      unknown43c(0), unknown440(0), unknown448(-1), pending(0), tokensBar(0), asking(false) {
  flags |= 8;
}

CMonkeyLabScreen::~CMonkeyLabScreen() {}

void CMonkeyLabScreen::vf19() {
  unknown2bd = false;
  CPopupScreenBase::vf19();
  if (glow) glow->Draw(1);
  popup25();
  if (tokensBar) tokensBar->Draw(1);
}

void CMonkeyLabScreen::vf2() {
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "monkey_lab");
  StartUsingAsset(CAssetBag::FONT, "oetztype_44");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
}

void CMonkeyLabScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  CObserver<CTokensUpdated>::Observe(systems->events);
  unknown1fc = true;
  unknown1fd = true;
  if (!systems->profile->HasSeen(name)) unknown1ff = true;
  AddPicture("monkey_lab", "front_cables", 0, true, true, false);
  AddPicture("monkey_lab", "front_cables", 1, true, true, true);
  AddPicture("monkey_lab", "front_desk", 2, true, true, false);
  AddPicture("monkey_lab", "front_desk", 3, true, true, true);
  holder = new CBasePositionableObject;
  holder->SetPosition(Vec2(0, 0));
  AddOnTop(holder, 0, true, true);
  SetTitle(67);
  AddCloseButton(0, "");
  tokensBar = CreateTokensBar(this, systems->platform->hasShop, true, "Tokens");
  fadeIn = sequencer->Create(0, true);
  sequencer->AddStep(fadeIn, 0, 0, 1, 0.2f, 0);
  sequencer->AddStep(fadeIn, 0, 1, 1, 0.5f, 0);
  sequencer->Pause(fadeIn);
  stay = sequencer->Create(0, true);
  sequencer->AddStep(stay, 0, 1, 1, 0.1f, 0);
  sequencer->AddStep(stay, 1, 0, 1, 0.1f, 0);
  sequencer->Pause(stay);
  fadeOut = sequencer->Create(0, true);
  sequencer->AddStep(fadeOut, 0, 0, 1, 0.2f, 0);
  sequencer->AddStep(fadeOut, 0, 1, 1, 0.5f, 6);
  sequencer->AddStep(fadeOut, 1, 1, 1, 0.1f, 0);
  sequencer->Pause(fadeOut);
  CreateItems();
  helpButton = AddHelpButton(this, "Help");
}

void CMonkeyLabScreen::CreateItems() {
  float height = CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_med_parch.json", true), 0)
                   .GetFullHeight();
  deck = new CDeck(&textures, Vec2(0, 0), Vec2(CScreen::Instance()->fullWidth, (int)height));
  AddOnTop(deck, 0, true, true);
  deck->SetButtons(this);
  try {
    CJSONWrapper json(files);
    json_spirit::mObject shop = json.ReadObject("Assets/JSON/ScreenDefinitions/MainMenu/LabShop.json");
    JSON_PropertyReader reader;
    reader.SetObject(shop);
    json_spirit::mArray items;
    reader.Read(items, "LabItems");
    for (unsigned i = 0; i < items.size(); i++) {
      reader.SetArray(items);
      json_spirit::mObject object;
      reader.ReadElementValue(object, i);
      reader.SetObject(object);
      std::string type;
      reader.Read(type, "Type");
      std::vector<double> offset;
      reader.TryRead(offset, "DisplayOffset");
      SLabInfo *info = systems->labs->GetInfo(type + ".json");
      CSprite *picture = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("monkey_lab", info->icon), false);
      CCompoundSprite *card = new CCompoundSprite(
          Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/UILayout/", "wooden_card_w_large_parch.json", true), 0);
      boost::shared_ptr<CFont> font = fonts->Get("oetztype_24");
      boost::shared_ptr<CFont> priceFont = fonts->Get("oetztype_24_black_stroke");
      CMonkeyLabItem *item = new CMonkeyLabItem(picture, type, info, font, card, systems, this, i, priceFont);
      UpdateItem(item);
      item->SetLevel(GetLevel(item));
      item->SetPriceIcon(textures->GetSpriteInfoPtr("shared_sheet", "tokens_icon_shared"), Vec2(50, 0));
      deck->Add(item);
      float points = systems->profile->GetLabValue(item->name);
      unsigned price = item->GetPrice(points);
      item->SetPrice(price);
    }
  } catch (const std::exception &e) {
    NKAssertReporter::Instance()->Report(LAB_FILE, "void CMonkeyLabScreen::CreateItems()", 499, e.what());
  }
  deck->AddDelegate(this);
  deck->ScrollTo(0);
}

void CMonkeyLabScreen::vf18(const STimeStep &step) {
  CPopupScreenBase::vf18(step);
  if (popupState == 2) {
    if (tokensBar) tokensBar->UpdateTouches(step.seconds);
    if (helpButton) helpButton->UpdateTouches(step.seconds);
  }
}

void CMonkeyLabScreen::UpdateFixedStep(const float &dt) {
  CPopupScreenBase::UpdateFixedStep(dt);
  if (popupState == 6 && !systems->profile->HasSeen(name)) {
    systems->profile->SetViewedScreenHelp(name, true);
    systems->profile->SaveTo(files, true, true);
    ShowHelp(0);
  }
  if (tokensBar) tokensBar->Update(dt);
  if (helpButton) static_cast<CSprite *>(helpButton)->Update(dt);
  if (pending != 0) {
    switch (pending) {
      case 1:
        break;
      case 2:
        Buy();
        break;
      default:
        NKAssertReporter::Instance()->Report(LAB_FILE, "virtual void CMonkeyLabScreen::Process(const GameTime &)", 0xe0,
                                             "Unhandled close operation: %d.", pending);
    }
    touch->Reset();
    pending = 0;
  }
  if (playing == 0) return;
  if (glow) glow->Update(dt);
  GetItem();
  if (!sequencer->IsPaused(fadeIn)) {
    float value = sequencer->Value(fadeIn);
    glow->ScaleTo(Lerp(1, 0, value));
    if (sequencer->IsOver(fadeIn)) {
      sequencer->Pause(fadeIn);
      sequencer->Restart(stay);
      sequencer->Resume(stay);
      UpdateLevel();
    }
  }
  if (!sequencer->IsPaused(stay) && sequencer->IsOver(stay)) {
    sequencer->Pause(stay);
    sequencer->Restart(fadeOut);
    sequencer->Resume(fadeOut);
    if (glow) {
      delete glow;
      glow = 0;
    }
  }
  if (!sequencer->IsPaused(fadeOut) && sequencer->IsOver(fadeOut)) {
    sequencer->Pause(fadeOut);
    playing = 0;
  }
}

void CMonkeyLabScreen::ShowHelp(int unknown) {
  if (tokensBar) tokensBar->ShowShop(false);
  CSprite *flask = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("monkey_lab", "flask"), false);
  flask->SetPosition(Vec2(-35, 130));
  flask->ScaleTo(0.95f);
  flask->SetAnchor(0, 4);
  CSprite *tubes = new CSprite(Vec2(0, 0), textures->GetSpriteInfoPtr("monkey_lab", "test_tubes"), false);
  tubes->SetParent(flask);
  tubes->SetPosition(Vec2(flask->half.x + tubes->half.x - 10, -tubes->half.y));
  SInfoBoxPopUpData data;
  data.titleId = 83;
  data.textId = systems->touch->HasMouse() ? 3164 : 84;
  data.picture = flask;
  Add(GetScreenForParadigm("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, 0);
  touch->Reset();
}

void CMonkeyLabScreen::Buy() {
  CMonkeyLabItem *item = GetItem();
  if (!item) return;
  if (GetLevel(item) >= systems->profile->GetMaxLabLevel()) return;
  unsigned points = systems->profile->GetLabValue(item->name);
  unsigned price = item->GetPrice(points);
  if (!systems->profile->SpendTokens(price)) return;
  CTracking::Get()->Send(CTrackingEvent("SpendTokens").Add("CurrentTokens", points).Add("ItemType", item->name).Add("ItemCost", price),
                         true, 0, 2);
  systems->profile->AddLabXP(price, item->name);
  systems->profile->SetLabItem(item->name, true);
  systems->profile->SaveTo(files, true, true);
  UpdatePrice();
  UpdateTokens();
  UpdateLevel();
  UpdateItem(item);
  systems->towerFactory->ready = true;
  item->PlayUnlock();
  CSound::Play(15);
}

void CMonkeyLabScreen::Uninit() {
  if (tokensBar) {
    delete tokensBar;
    tokensBar = 0;
  }
  sequencer->DeleteTransition(fadeIn);
  sequencer->DeleteTransition(stay);
  sequencer->DeleteTransition(fadeOut);
  CPopupScreenBase::Uninit();
}

void CMonkeyLabScreen::vf10() {
  CBaseScreen::vf10();
  if (screenCount != 0) return;
  CBaseScreen *loading = screens->FindBelow("LoadingScreen");
  if (!loading && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CMonkeyLabScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (popupState != 2) return;
  if (deck) deck->OnButton(button, event);
  if (closeButton == button) {
    ClosePopup();
    return;
  }
  if (helpButton == button) {
    HideAllButtons(std::bind1st(std::mem_fun(&CMonkeyLabScreen::ShowHelp), this));
    touch->Reset();
    return;
  }
  if (button->name == "InfoButton") {
    if (!closing) GetItem()->Flip();
  } else if (button->name == "CardButton" || button->name == "ConfirmYes" || button->name == "BuyYes") {
    if (!asking && !closing) {
      handled = true;
      unsigned price = GetPrice(GetItem());
      if (systems->profile->tokens < price) {
        asking = true;
        HideAllButtons(std::bind1st(std::mem_fun(&CMonkeyLabScreen::ShowNotEnough), this));
      } else {
        sequencer->Resume(unknown448);
        pending = 2;
        CPopupScreenBase *popup = FindScreen<CPopupScreenBase>("BuyPopup");
        if (popup) popup->ClosePopup();
      }
    }
  } else if (button->name == "ConfirmNo" || button->name == "BuyNo" || closeButton == button) {
    sequencer->Resume(unknown448);
    pending = 1;
  } else if (button->name == "Tokens" && systems->platform->hasShop) {
    asking = true;
    HideAllButtons(std::bind1st(std::mem_fun(&CMonkeyLabScreen::ShowNotEnough), this));
  } else if (button->name == "Toggle") {
    if (asking) return;
    handled = true;
    CMonkeyLabItem *item = GetItem();
    bool on = !systems->profile->HasLabItem(item->name);
    systems->profile->SetLabItem(item->name, on);
    systems->profile->SaveTo(files, true, true);
    item->SetToggle(on);
    systems->towerFactory->ready = true;
  }
}

void CMonkeyLabScreen::FlipCard() { GetItem()->Flip(); }

void CMonkeyLabScreen::ShowNotEnough(int unknown) {
  CPopupScreenBase *popup = FindScreen<CPopupScreenBase>("BuyPopup");
  if (popup)
    ShowNotEnoughTokens(this, popup, 0);
  else
    ShowNotEnoughTokens(this, this, 0);
}

void CMonkeyLabScreen::UpdateItem(CMonkeyLabItem *item) {
  std::string text = GetDescription(item);
  item->SetDescription(text, Vec2(0, 0));
  item->isBought = item && GetLevel(item) >= systems->profile->GetMaxLabLevel();
  if (item->isBought) {
    bool on = systems->profile->HasLabItem(item->name);
    item->SetToggle(on);
  }
}

std::string CMonkeyLabScreen::GetDescription(CMonkeyLabItem *item) {
  unsigned level = GetLevel(item);
  std::string text = "";
  if (level <= 12) {
    std::string next = item->info->levels[level].text;
    std::string id = item->info->levelDescription;
    if (level > 0) {
      std::string now = item->info->levels[level - 1].text;
      std::string both = item->info->levelDescription;
      text = StringHelper::Format(systems->loc->GetText(both, 0).c_str(), next.c_str(), now.c_str());
    } else {
      std::string first = StringHelper::Format("%s_none", item->info->levelDescription.c_str());
      text = StringHelper::Format(systems->loc->GetText(first, 0).c_str(), next.c_str());
    }
  } else {
    std::string now = item->info->levels[level - 1].text;
    std::string id = StringHelper::Format("%s_full", item->info->levelDescription.c_str());
    text = StringHelper::Format(systems->loc->GetText(id, 0).c_str(), now.c_str());
  }
  return text;
}

void CMonkeyLabScreen::UpdateTokens() { tokensBar->SetText(StringHelper::Format("%lu", systems->profile->tokens).c_str()); }

void CMonkeyLabScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) handled = true;
}

void CMonkeyLabScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item < 0) return;
  CDeck *cards = static_cast<CDeck *>(scroller);
  cards->TurnBack(true);
  if (cards->visible && !cards->IsBusy()) static_cast<CCard *>(cards->GetItem(item))->Turn(false);
  cards->GetItem(item);
  UpdateLevel();
  UpdatePrice();
}

void CMonkeyLabScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (unknown438) return;
  if (item < 0 || deck->dragging || scroller->middle != item) return;
  CMonkeyLabItem *card = GetItem();
  if (!card || card->IsTurning()) return;
  if (handled) {
    handled = false;
    return;
  }
  deck->StopAnimating();
  FlipCard();
}

void CMonkeyLabScreen::On(CTokensUpdated *event, bool *stop) {
  if (tokensBar) tokensBar->SetText(StringHelper::Format("%llu", systems->profile->tokens).c_str());
}

void CMonkeyLabScreen::OnChildClosed(const std::string &name, bool unknown) {
  if (asking) asking = false;
  if (!unknown) {
    ShowAllButtons();
    if (tokensBar) tokensBar->ShowShop(true);
  }
}

void CMonkeyLabScreen::vf11() {
  deck->Leave();
  if (tokensBar) tokensBar->PlaceInCorner();
  CPopupScreenBase::vf11();
}
