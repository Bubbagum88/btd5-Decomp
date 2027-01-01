// CSpecialAgentScreen: the special agents' hut, a deck of cards that agents are hired from. The class name is in the
// binary, member names are ours. CreateAgents (0x6c38d4)
// isn't written. Init is NEAR: 4 bytes short, and the stack slots differ. OnTap (0x6c509c) is NEAR: the same instructions in another order.
// MATCH 0x6c11e8 _GLOBAL__sub_I_SpecialAgentScreen.cpp
// MATCH 0x6c1ea4 _ZN19CSpecialAgentScreenD2Ev
// MATCH 0x6c1ff4 _ZThn392_N19CSpecialAgentScreenD1Ev
// MATCH 0x6c1ffc _ZThn1032_N19CSpecialAgentScreenD1Ev
// MATCH 0x6c2004 _ZThn1048_N19CSpecialAgentScreenD1Ev
// MATCH 0x6c200c _ZN19CSpecialAgentScreenD0Ev
// MATCH 0x6c2024 _ZThn392_N19CSpecialAgentScreenD0Ev
// MATCH 0x6c2040 _ZThn1032_N19CSpecialAgentScreenD0Ev
// MATCH 0x6c205c _ZThn1048_N19CSpecialAgentScreenD0Ev
// MATCH 0x6c2078 _ZN19CSpecialAgentScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6c2448 _ZN19CSpecialAgentScreen8ShowHelpEi
// MATCH 0x6c26c0 _ZThn392_N19CSpecialAgentScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6c26c8 _ZN19CSpecialAgentScreen10TurnMiddleEv
// MATCH 0x6c26e0 _ZN19CSpecialAgentScreen3BuyEv
// MATCH 0x6c2ae4 _ZN19CSpecialAgentScreen12RefreshMoneyEv
// NEAR  0x6c3018 _ZN19CSpecialAgentScreen4InitEP11IScreenData
// MATCH 0x6c2d48 _ZN19CSpecialAgentScreen4DrawEv
// MATCH 0x6c2db0 _ZN19CSpecialAgentScreen10LoadAssetsEv
// MATCH 0x6c4bb4 _ZN19CSpecialAgentScreen11UpdateInputERKf
// MATCH 0x6c4c0c _ZN19CSpecialAgentScreen6UpdateERKf
// MATCH 0x6c4de8 _ZN19CSpecialAgentScreen6UninitEv
// MATCH 0x6c4ef0 _ZN19CSpecialAgentScreen6OnBackEv
// MATCH 0x6c4fac _ZN19CSpecialAgentScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6c506c _ZThn1024_N19CSpecialAgentScreen8OnMiddleEP16CDynamicScrolleri
// MATCH 0x6c5074 _ZN19CSpecialAgentScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6c5088 _ZThn1024_N19CSpecialAgentScreen7OnTouchEP16CDynamicScrolleri
// MATCH 0x6c5194 _ZN19CSpecialAgentScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6c53c4 _ZThn1032_N19CSpecialAgentScreen2OnEP19CMonkeyMoneyUpdatedPb
// MATCH 0x6c53cc _ZN19CSpecialAgentScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x6c53f4 _ZN19CSpecialAgentScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x6c5400 _ZThn1048_N19CSpecialAgentScreen2OnEP24CTowerPurchaseAgentEventPb
// MATCH 0x6c540c _ZN19CSpecialAgentScreen9OnRefreshEv
// MATCH 0x6c5434 _ZN24CTowerPurchaseAgentEventD0Ev
// MATCH 0x6c5438 _ZN5boost6detail8function15functor_managerINSt6__ndk19binder1stINS3_10mem_fun1_tIv19CSpecialAgentScreeniEEEEE6manageERKNS1_15function_bufferERSA_NS1_30functor_manager_operation_typeE
// MATCH 0x6c54e8 _ZN5boost6detail8function26void_function_obj_invoker1INSt6__ndk19binder1stINS3_10mem_fun1_tIv19CSpecialAgentScreeniEEEEviE6invokeERNS1_15function_bufferEi
#include <boost/system/error_code.hpp>
#include <functional>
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
#include "../hud/text_object.h"
#include "../event/analytics.h"
#include "../hud/assert_reporter.h"
#include "../hud/math_helper.h"
#include "../hud/sprite_button.h"
#include "menu_systems.h"

class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &m) : money(m) {}
  unsigned long money;
};
struct SSpecialAgentScreenData : public IScreenData {
  bool unknown8;
};
class CGameScreen : public CBaseScreen {
public:
  void Resume();                                   // 0x5c499c
};
std::string FormatNumber(int number, const std::string &separator);  // 0x83d148

// The card of one agent (its constructor is 0x4c248c); what is used here, names are ours.
class CAgentItem : public CCard {
public:
  void SetMark(CSprite *mark);                     // 0x4c31d0, name is a guess
  unsigned long GetAgent() const { return *reinterpret_cast<const unsigned long *>(reinterpret_cast<const char *>(this) + 0x258); }
  unsigned GetPrice() const { return *reinterpret_cast<const unsigned *>(reinterpret_cast<const char *>(this) + 0x260); }
  void SetCount(int count, bool arrived);          // 0x4c3238
  bool HasMark() const { return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(this) + 0x2d0) != 0; }
  float GetDistance() { return scroller->GetTotalPosition().x - GetTotalPosition().x; }  // from the middle, across
  bool IsNew() const { return *reinterpret_cast<const bool *>(reinterpret_cast<const char *>(this) + 0x2a4); }
};

class CSpecialAgentScreen : public CPopupScreenBase,
                            public CDynamicScrollerDelegate,
                            public CObserver<CMonkeyMoneyUpdated>,
                            public CObserver<CTowerPurchaseAgentEvent> {
public:
  CSpecialAgentScreen(CGameSystemPointers *systems);
  virtual ~CSpecialAgentScreen();                  // 0x6c1ea4
  virtual void LoadAssets();                       // 0x6c2db0
  virtual void Init(IScreenData *data);            // 0x6c3018
  virtual void Uninit();                           // 0x6c4de8
  virtual void OnBack();                           // 0x6c4ef0
  virtual void OnRefresh();                        // 0x6c540c
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6c53cc
  virtual void Update(const float &dt);            // 0x6c4c0c
  virtual void UpdateInput(const float &dt);       // 0x6c4bb4
  virtual void Draw();                             // 0x6c2d48
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6c2078
  virtual void OnMiddle(CDynamicScroller *scroller, int item);  // 0x6c4fac
  virtual void OnTap(CDynamicScroller *scroller, int item);     // 0x6c509c
  virtual void OnTouch(CDynamicScroller *scroller, int item);   // 0x6c5074
  virtual void On(CMonkeyMoneyUpdated *event, bool *stop);      // 0x6c5194
  virtual void On(CTowerPurchaseAgentEvent *event, bool *stop);  // 0x6c53f4

  void ShowHelp(int unused);                       // 0x6c2448, name is a guess
  void Buy();                                      // 0x6c26e0
  void RefreshMoney();                             // 0x6c2ae4
  bool CanAfford() {
    if (agents) {
      CAgentItem *item = static_cast<CAgentItem *>(agents->GetItem(agents->middle));
      if (item && systems->profile->money >= item->GetPrice()) return true;
    }
    return false;
  }
  void NotEnoughMoney(int unused) { ShowNotEnoughMoney(this, 0, true); }  // 0x6c241c
  void TurnMiddle();                               // 0x6c26c8, name is a guess
  void CreateAgents();                             // 0x6c38d4

  void *unknown428;
  bool noHelpRow;                                  // +0x430, from the data, name is a guess
  CBasePositionableObject board;                   // +0x438, name is a guess
  CBasePositionableObject *unknown500;             // +0x500
  CDeck *agents;                                   // +0x508
  boost::shared_ptr<CFont> priceFont;              // +0x510
  CBasePositionableObject *unknown520;             // +0x520
  bool noTaps;                                     // +0x528, name is a guess
  void *unknown530;
  boost::shared_ptr<CFont> textFont;               // +0x538
  CSpriteButton *helpButton;                       // +0x548
  void *unknown550;
  int pending;                                     // +0x558, 1 = nothing to do, 2 = hire
  CCompoundSprite *mark;                           // +0x560, the glow behind an agent, name is a guess
  CPlayerCurrencyButton *money;                    // +0x568
  bool ignoreTap;                                  // +0x570
  bool hired;                                      // +0x571
};

CSpecialAgentScreen::~CSpecialAgentScreen() {}

void CSpecialAgentScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  priceFont = fonts->GetFont("oetztype_24");
  textFont = fonts->GetFont("oetztype_24_black_stroke");
  CObserver<CMonkeyMoneyUpdated>::Observe(systems->events);
  CObserver<CTowerPurchaseAgentEvent>::Observe(systems->events);
  CGameScreen *game = static_cast<CGameScreen *>(screens->Find("GameScreen"));
  if (game) reinterpret_cast<bool *>(game)[0x7dc] = true;
  if (!systems->profile->HasViewedScreenHelp(name)) waitsForHelp = true;
  unknown1fc = true;
  unknown1fd = true;
  AddCornerBehind("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCornerBehind("newshared", "newshared_vines", 1, 1, 1, 1);
  AddCornerBehind("special_agent_hut", "front_desk", 2, 1, 1, 0);
  AddCornerBehind("special_agent_hut", "front_desk", 3, 1, 1, 1);
  unknown500 = new CBasePositionableObject;
  unknown500->MoveTo(Vec2(0, 0));
  AddOnTop(unknown500, 0, true, 1);
  SetTitle(62);
  AddCloseButton(0, "");
  std::string folder = "Assets/JSON/ScreenDefinitions/MapSelectScreen/";
  mark = new CCompoundSprite(Vec2(), textures->GetCompoundSprite(folder, "unlock_rotating_glow_compoundsprite.json", true), 0);
  mark->timeline->Loop(false);
  mark->visible = true;
  if (data) {
    noHelpRow = static_cast<SSpecialAgentScreenData *>(data)->unknown8;
    if (noHelpRow) flags |= 0xc;
  }
  bool canBuy = reinterpret_cast<const bool *>(systems->store)[0x2c];
  money = AddMoneyButton(this, canBuy, "MonkeyMoney", true);
  CreateAgents();
  helpButton = AddHelpButton(this, "Info");
  helpButton->visible = true;
  helpButton->SetDisabled(false);
}

void CSpecialAgentScreen::ShowHelp(int unused) {
  if (money) money->ShowPlus(false);
  CCompoundSprite *sprite = new CCompoundSprite(
      Vec2(), textures->GetCompoundSprite("Assets/JSON/UILayout/", "special_agent_lineup.json", true), 0);
  sprite->MoveTo(Vec2(0, 130));
  sprite->SetScale(Vec2(0.95f, 0.95f));
  sprite->SetAnchors(0, 4);
  SInfoBoxPopUpData data;
  data.title = 0x55;
  data.unknown10 = "oetztype_44";
  data.text = 0x56;
  data.icon = sprite;
  Add(CreateScreen("InfoBoxPopUp", CScreen::Instance()->device, systems), &data, -1, SAddFlags(0));
  input->Reset();
}

void CSpecialAgentScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (agents) agents->OnArrow(button, event);
  if (button == closeButton) {
    ClosePopup();
    return;
  }
  if (button->name == "CardButton" || button->name == "ConfirmYes" || button->name == "BuyYes") {
    if (closing) return;
    ignoreTap = true;
    if (CanAfford()) {
      pending = 2;
      return;
    }
    HideAllButtons(std::bind1st(std::mem_fun(&CSpecialAgentScreen::NotEnoughMoney), this));
  } else if (button == helpButton) {
    HideAllButtons(std::bind1st(std::mem_fun(&CSpecialAgentScreen::ShowHelp), this));
  } else if (button->name == "ConfirmNo" || button->name == "BuyNo" || button == closeButton) {
    pending = 1;
  } else if (button->name == "MonkeyMoney") {
    if (reinterpret_cast<const bool *>(systems->store)[0x2c])
      HideAllButtons(std::bind1st(std::mem_fun(&CSpecialAgentScreen::NotEnoughMoney), this));
  }
}

void CSpecialAgentScreen::Buy() {
  CAgentItem *item = static_cast<CAgentItem *>(agents->GetItem(agents->middle));
  if (item && CanAfford()) {
    systems->profile->AddAgent(item->GetAgent());
    systems->profile->SpendMonkeyMoney(
        item->GetPrice(), loc->GetText(systems->towerFactory->GetName(item->GetAgent()), loc->GetLanguage("en", true)),
        "in_frontend");
    systems->profile->Save(files, true, true);
    RefreshMoney();
    item->SetCount(systems->profile->CountFreeTowers(item->GetAgent()), false);
    C_GameSFXManager::PlayKnown(0xf);
    systems->events->Send(new CTowerPurchaseAgentEvent(item->GetAgent()));
    std::string name = loc->GetText(systems->towerFactory->GetName(item->GetAgent()), loc->GetLanguage("en", true));
    CTracking::Get()->Send(CTrackingEvent("Purchase Agent").Add("Agent", name), true, 0, 2);
  }
}

void CSpecialAgentScreen::RefreshMoney() {
  if (boost::shared_ptr<CFont>(font) && money) {
    money->SetText("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
    systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->money));
  }
}

void CSpecialAgentScreen::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (popupState == 6 && !systems->profile->HasSeenHelp(name)) {
    systems->profile->SetSeenHelp(name, true);
    systems->profile->Save(files, true, true);
    ShowHelp(0);
  }
  if (unknown500) unknown500->Update(dt);
  if (money) money->Update(dt);
  if (helpButton) static_cast<CSprite *>(helpButton)->Update(dt);
  switch (pending) {
  case 0: break;
  case 1: pending = 0; break;
  case 2: Buy(); pending = 0; break;
  default:
    NKAssertReporter::Instance().Report("Game/Screens/Generic/Menu/SpecialAgentScreen.cpp",
                                        "virtual void CSpecialAgentScreen::Process(const GameTime &)", 0x178,
                                        "Unhandled close operation: %d.", pending);
    pending = 0;
    break;
  }
  CAgentItem *item = static_cast<CAgentItem *>(agents->GetItem(agents->middle));
  if (item->HasMark()) {
    mark->Update(dt);
    double t = Abs(item->GetDistance()) / 60.0f;
    float u = Clamp(static_cast<double>(t), 0.0, 1.0);
    mark->SetAlpha(Lerp(1.0f, 0.0f, u), 4);
  }
}

void CSpecialAgentScreen::Draw() {
  isDirty = false;
  CPopupScreenBase::Draw();
  if (unknown520) unknown520->Draw(false);
  board.Draw(true);
  popup25();
  if (money) money->Draw(true);
}

void CSpecialAgentScreen::LoadAssets() {
  StartUsingAsset(CAssetBag::TEXTURE, "shared_sheet");
  StartUsingAsset(CAssetBag::TEXTURE, "newshared");
  StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut");
  StartUsingAsset(CAssetBag::TEXTURE, "special_agent_hut_avatars_icons");
  StartUsingAsset(CAssetBag::TEXTURE, "map_select");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24");
  StartUsingAsset(CAssetBag::FONT, "oetztype_24_black_stroke");
}

void CSpecialAgentScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (money) money->UpdateTouches(dt);
  if (helpButton) helpButton->UpdateTouches(dt);
}

void CSpecialAgentScreen::Uninit() {
  board.DeleteChildren();
  if (unknown520) {
    delete unknown520;
    unknown520 = 0;
  }
  if (money) {
    delete money;
    money = 0;
  }
  CPopupScreenBase::Uninit();
  CGameScreen *game = static_cast<CGameScreen *>(screens->Find("GameScreen"));
  if (game) game->Resume();
  if (hired) systems->events->Send(new CTipPopupEvent(128));
}

void CSpecialAgentScreen::OnBack() {
  CBaseScreen::OnBack();
  if (popupState == 2 && !closing && children.empty() && !screens->FindAny("LoadingScreen")) ClosePopup();
}

void CSpecialAgentScreen::OnMiddle(CDynamicScroller *scroller, int item) {
  if (item >= 0 && agents) {
    static_cast<CDeck *>(scroller)->DisableButtons(true);
    if (scroller->visible && !static_cast<CDeck *>(scroller)->IsBusy())
      static_cast<CCard *>(scroller->GetItem(item))->DisableButtons(false);
    CAgentItem *agent = static_cast<CAgentItem *>(agents->GetItem(item));
    if (!agent) return;
    if (agent->IsNew()) {
      agent->SetMark(mark);
      systems->profile->SetViewedAgent(agent->GetAgent(), true);
    } else {
      agent->SetMark(0);
    }
  }
}

void CSpecialAgentScreen::OnTouch(CDynamicScroller *scroller, int item) {
  if (scroller->animating) ignoreTap = true;
}

void CSpecialAgentScreen::TurnMiddle() {
  static_cast<CCardUpgrades *>(agents->GetItem(agents->middle))->Turn();
}

void CSpecialAgentScreen::OnTap(CDynamicScroller *scroller, int item) {
  if (noTaps) return;
  if (item < 0) return;
  if (agents->IsDragged() || agents->middle != item) return;
  CCard *card = static_cast<CCard *>(agents->GetItem(item));
  if (!card || card->IsBusy()) return;
  if (ignoreTap) {
    ignoreTap = false;
    return;
  }
  agents->StopAnimation();
  TurnMiddle();
}

void CSpecialAgentScreen::On(CMonkeyMoneyUpdated *event, bool *stop) {
  if (boost::shared_ptr<CFont>(font) && money)
    money->SetText("$" + FormatNumber(systems->profile->money, loc->GetText(2, 0)));
}

void CSpecialAgentScreen::OnChildScreen(const std::string &name, bool opens) {
  if (opens) return;
  ShowAllButtons();
  if (money) money->ShowPlus(true);
}

void CSpecialAgentScreen::On(CTowerPurchaseAgentEvent *event, bool *stop) { hired = true; }

void CSpecialAgentScreen::OnRefresh() {
  agents->Refresh();
  if (money) money->PlaceInCorner();
  CPopupScreenBase::OnRefresh();
}
