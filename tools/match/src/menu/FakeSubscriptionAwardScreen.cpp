// CFakeSubscriptionAwardScreen: what a subscription hands out, with a button that takes it. CFakeSubscriptionAwardScreen and
// CFakeSubscriptions are in the binary, member names are ours.
// MATCH 0x647e30 _GLOBAL__sub_I_FakeSubscriptionAwardScreen.cpp
// NEAR  0x6488b4 _ZN28CFakeSubscriptionAwardScreen10AddRewardsEv
// MATCH 0x6484bc _ZN28CFakeSubscriptionAwardScreenC2EP19CGameSystemPointers
// MATCH 0x648574 _ZN28CFakeSubscriptionAwardScreenD2Ev
// MATCH 0x648578 _ZThn392_N28CFakeSubscriptionAwardScreenD1Ev
// MATCH 0x648580 _ZN28CFakeSubscriptionAwardScreenD0Ev
// MATCH 0x648598 _ZThn392_N28CFakeSubscriptionAwardScreenD0Ev
// MATCH 0x6485b4 _ZN28CFakeSubscriptionAwardScreen4DrawEv
// MATCH 0x6485b8 _ZN28CFakeSubscriptionAwardScreen10LoadAssetsEv
// MATCH 0x6485bc _ZN28CFakeSubscriptionAwardScreen4InitEP11IScreenData
// MATCH 0x648df4 _ZN28CFakeSubscriptionAwardScreen6UninitEv
// MATCH 0x648df8 _ZN28CFakeSubscriptionAwardScreen11UpdateInputERKf
// MATCH 0x648e44 _ZN28CFakeSubscriptionAwardScreen6UpdateERKf
// MATCH 0x648e48 _ZN28CFakeSubscriptionAwardScreen4ShowEv
// MATCH 0x648e4c _ZN28CFakeSubscriptionAwardScreen6OnBackEv
// MATCH 0x648ea4 _ZN28CFakeSubscriptionAwardScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x648f88 _ZThn392_N28CFakeSubscriptionAwardScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x648f90 _ZN28CFakeSubscriptionAwardScreen13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include <map>
#include "../coop/popup.h"
#include "../hud/button.h"
#include "../hud/font.h"
#include "../hud/input.h"
#include "../hud/sprite.h"
#include "../hud/systems.h"
#include "../hud/text_object.h"

// As in src/loaders/game_rewards.h, whose headers can't be mixed with these.
class CGameRewardData {
public:
  CBasePositionableObject *CreateIcons(CGameSystemPointers &systems, const boost::shared_ptr<CFont> &font, float size);  // 0x4ae984
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;                                 // +0x10
  std::map<unsigned long, unsigned> agents;        // +0x18
  std::map<unsigned long, unsigned> towers;        // +0x30
};

class CFakeSubscriptions {
public:
  CGameRewardData GetRewards();                    // 0x413ec0
  void Confirm();                                  // 0x4141b8, name is a guess
};

class CFakeSubscriptionAwardScreen : public CPopupScreenBase {
public:
  CFakeSubscriptionAwardScreen(CGameSystemPointers *systems);  // 0x6484bc
  virtual ~CFakeSubscriptionAwardScreen();         // 0x648574
  virtual void LoadAssets();                       // 0x6485b8
  virtual void Init(IScreenData *data);            // 0x6485bc
  virtual void Draw();                             // 0x6485b4
  virtual void Uninit();                           // 0x648df4
  virtual void Show();                             // 0x648e48
  virtual void Update(const float &dt);            // 0x648e44
  virtual void UpdateInput(const float &dt);       // 0x648df8
  virtual void OnBack();                           // 0x648e4c
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x648f90
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x648ea4
  void AddRewards();                               // 0x6488b4, name is a guess

private:
  CSpriteButton *confirm;                          // +0x400
  CSprite *icon;                                   // +0x408
};

CFakeSubscriptionAwardScreen::CFakeSubscriptionAwardScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("FakeSubscriptionAwardScreen", systems), confirm(0) {
  flags |= STOPS_INPUT;
}

CFakeSubscriptionAwardScreen::~CFakeSubscriptionAwardScreen() {}

void CFakeSubscriptionAwardScreen::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  StartUsingAsset(CAssetBag::eAssetType(0), "shared_sheet");
  StartUsingAsset(CAssetBag::eAssetType(0), "newshared");
  StartUsingAsset(CAssetBag::eAssetType(0), "achievements");
  StartUsingAsset(CAssetBag::eAssetType(0), "quest_icons");
  StartUsingAsset(CAssetBag::eAssetType(0), "premium_store_building");
  AddCorner("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCorner("newshared", "newshared_vines", 1, 1, 1, 1);
  AddRewards();
}

void CFakeSubscriptionAwardScreen::AddRewards() {
  SetTitle(loc->GetText(0x54a, 0));
  CGameRewardData rewards = systems->subscriptions->GetRewards();
  CBasePositionableObject *holder = new CBasePositionableObject;
  AddOnTop(holder, 0, true, true);
  icon = new CSprite(0, -20, systems->textures->GetSpriteInfoPtr("premium_store_building", "monkey_money_saver_icon"), false);
  icon->SetScale(Vec2(0.7f, 0.7f));
  icon->SetParent(holder);
  CBasePositionableObject *icons = rewards.CreateIcons(*systems, boost::shared_ptr<CFont>(bigFont), 1.0f);
  icons->SetY(60);
  AddOnTop(icons, 0, true, true);
  confirm = new CSpriteButton(systems->input, "ConfirmRewards", Vec2(0, 0),
                              systems->textures->GetSpriteInfoPtr("newshared", "newshared_button_wide"), true);
  confirm->AddChild(new CTextObject(Vec2(), bigFont, systems->loc->GetText(0xb98, 0)));
  // ASSUMPTION: the original has a local with an empty destructor here (the calls from here on get their own
  // landing pad). Its type is not known.
  struct SEmptyScope {
    ~SEmptyScope() {}
  } scope;
  confirm->MoveTo(Vec2(0, CScreen::Instance()->height / 2 - 50.0f));
  confirm->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  AddOnTop(confirm, 0, true, true);
}

void CFakeSubscriptionAwardScreen::Draw() { CPopupScreenBase::Draw(); }

void CFakeSubscriptionAwardScreen::LoadAssets() { CPopupScreenBase::LoadAssets(); }

void CFakeSubscriptionAwardScreen::Uninit() { CPopupScreenBase::Uninit(); }

void CFakeSubscriptionAwardScreen::UpdateInput(const float &dt) {
  if (popupState == 2) {
    CPopupScreenBase::UpdateInput(dt);
    if (confirm) confirm->UpdateTouches(dt);
  }
}

void CFakeSubscriptionAwardScreen::Update(const float &dt) { CPopupScreenBase::Update(dt); }

void CFakeSubscriptionAwardScreen::Show() { CPopupScreenBase::Show(); }

void CFakeSubscriptionAwardScreen::OnBack() {
  CBaseScreen::OnBack();
  if (children.empty() && popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CFakeSubscriptionAwardScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button) {
    if (button->name == "Close") {
      systems->subscriptions->Confirm();
      ClosePopup();
      input->Reset();
    }
    if (button->name == "ConfirmRewards") {
      systems->subscriptions->Confirm();
      ClosePopup();
      input->Reset();
    }
  }
}

void CFakeSubscriptionAwardScreen::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
