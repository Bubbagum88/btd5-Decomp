// CDailyRewardPopup: the reward for playing on another day, with the rewards of the next days beside it.
// CDailyRewardPopup is in the binary, the member and helper names are ours. Init (0x644a40) is not written yet.
// NEAR 0x646518 _ZN17CDailyRewardPopup11UpdateNamesEv (the loop is laid out with its step first in the original)
// MATCH 0x643f08 _GLOBAL__sub_I_DailyRewardPopup.cpp
// MATCH 0x644594 _ZN17CDailyRewardPopupC2EP19CGameSystemPointers
// MATCH 0x644688 _ZNSt6__ndk16vectorIP13CBuildingNameNS_9allocatorIS2_EEED2Ev
// MATCH 0x6446a0 _ZNSt6__ndk16vectorIP16CDailyRewardItemNS_9allocatorIS2_EEED2Ev
// MATCH 0x6446b8 _ZN17CDailyRewardPopupD2Ev
// MATCH 0x6447c8 _ZThn392_N17CDailyRewardPopupD1Ev
// MATCH 0x6447d0 _ZN17CDailyRewardPopupD0Ev
// MATCH 0x6447e8 _ZThn392_N17CDailyRewardPopupD0Ev
// MATCH 0x644804 _ZN17CDailyRewardPopup10LoadAssetsEv
// MATCH 0x646254 _ZN17CDailyRewardPopup11UpdateTitleEv
// MATCH 0x646678 _ZN17CDailyRewardPopup11UpdateInputERKf
// MATCH 0x64667c _ZN17CDailyRewardPopup6UpdateERKf
// MATCH 0x646840 _ZN17CDailyRewardPopup4ShowEv
// MATCH 0x646894 _ZN17CDailyRewardPopup6OnBackEv
// MATCH 0x6468d0 _ZN17CDailyRewardPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x646978 _ZThn392_N17CDailyRewardPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x646980 _ZN17CDailyRewardPopup13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x64698c _ZN23CCheckAchievementsEventD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../bloon/string_helper.h"
#include "../coop/popup.h"
#include "../hud/events.h"
#include "../hud/font.h"
#include "../transition/transitions.h"
#include "menu_systems.h"
#include <algorithm>
#include <map>

// The game's clock (src/screen/menu.h).
struct SClock {
  char pad0[0x28];
  unsigned long serverTime;                        // +0x28, milliseconds, name is a guess
};
extern SClock gameClock;                           // 0xbd88a0

class CCheckAchievementsEvent : public IEvent {};
// One of the reward boxes (its class is not written yet).
class CDailyRewardItem : public CBasePositionableObject {};

// As in src/loaders/game_rewards.h, whose headers can't be mixed with these.
class CGameRewardData {
public:
  CGameRewardData();                               // 0x4ac070
  std::string GetText(CGameSystemPointers &systems, bool byName) const;  // 0x4acde4
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;                                 // +0x10
  std::map<unsigned long, unsigned> agents;        // +0x18
  std::map<unsigned long, unsigned> towers;        // +0x30
};

// The sign with the name, the same as on the towers' buildings (src/screen/track_selection.h).
class CBuildingName : public CTextObject {
public:
  virtual ~CBuildingName();
  void Hide();                                     // 0x4cdb44
  void Show();                                     // 0x4ce044
  void SetName(const std::string &name);           // 0x4ce2ac
  char pad1a8[0x208 - sizeof(CTextObject)];
};

class CDailyRewardPopup : public CPopupScreenBase {
public:
  CDailyRewardPopup(CGameSystemPointers *systems); // 0x644594
  virtual ~CDailyRewardPopup();                    // 0x6446b8
  virtual void LoadAssets();                       // 0x644804
  virtual void Init(IScreenData *data);            // 0x644a40
  virtual void Show();                             // 0x646840
  virtual void OnBack();                           // 0x646894
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x646980
  virtual void Update(const float &dt);            // 0x64667c
  virtual void UpdateInput(const float &dt);       // 0x646678
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6468d0
  void UpdateTitle();                              // 0x646254
  void UpdateNames();                              // 0x646518

  boost::shared_ptr<CFont> font;                   // +0x400
  CGameRewardData reward;                          // +0x410, today's
  CTextObject *title;                              // +0x458
  CBasePositionableObject *highlight;              // +0x460
  CSprite *check;                                  // +0x468
  bool daily;                                      // +0x470, a new reward is being given
  std::vector<CDailyRewardItem *> items;           // +0x478, today's first
  std::vector<CBuildingName *> names;              // +0x490
  int openTransition;                              // +0x4a8
  int rewardTransition;                            // +0x4ac
};

CDailyRewardPopup::CDailyRewardPopup(CGameSystemPointers *systems)
    : CPopupScreenBase("DailyRewardPopup", systems), title(0), highlight(0), check(0), daily(false), openTransition(-1),
      rewardTransition(-1) {
  flags |= STOPS_INPUT;
}

CDailyRewardPopup::~CDailyRewardPopup() {
  systems->transitions->DeleteTransition(openTransition);
  systems->transitions->DeleteTransition(rewardTransition);
}

void CDailyRewardPopup::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_44");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_20_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(0), "special_agent_hut_avatars_icons");
  StartUsingAsset(CAssetBag::eAssetType(0), "basic_avatars");
  StartUsingAsset(CAssetBag::eAssetType(0), "quest_icons");
}

void CDailyRewardPopup::UpdateTitle() {
  if (daily) {
    std::string name = reward.GetText(*systems, true);
    title->SetText(name.c_str());
  } else {
    long left = systems->profile->nextDailyReward - gameClock.serverTime / 1000;
    std::string time = StringHelper::Format("%s", systems->loc->FormatTime(std::max(left, 0L)).c_str());
    std::string text = StringHelper::Format(systems->loc->GetText(0x34, 0), time.c_str());
    title->SetText(text);
  }
}

void CDailyRewardPopup::UpdateNames() {
  std::string today = systems->loc->GetText(daily ? 0x37 : 0x38, 0);
  names[0]->SetName(today);
  names[0]->Show();
  int days = systems->profile->dailyRewardDays;
  for (size_t i = 1; i < names.size(); i++) {
    std::string day = StringHelper::Format(systems->loc->GetText(0x35, 0), (int)(days + i));
    names[i]->SetName(day);
    names[i]->Show();
  }
}

void CDailyRewardPopup::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CDailyRewardPopup::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  if (rewardTransition != -1 && !transitions->IsPaused(rewardTransition)) {
    float scale = systems->transitions->GetValue(rewardTransition);
    items[0]->SetScale(Vec2(scale, scale));
    if (transitions->IsDone(rewardTransition)) {
      transitions->Pause(rewardTransition);
      if (check) check->visible = true;
    }
  }
  if (openTransition == -1) {
    if (!daily) UpdateTitle();
  } else if (transitions->IsDone(openTransition)) {
    UpdateTitle();
    UpdateNames();
    if (daily) transitions->Resume(rewardTransition);
  }
}

void CDailyRewardPopup::Show() {
  CPopupScreenBase::Show();
  transitions->Resume(openTransition);
  if (daily) systems->events->Send(new CCheckAchievementsEvent);
}

void CDailyRewardPopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (popupState == 2 && !closing && children.empty()) ClosePopup();
}

void CDailyRewardPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button->name == "CloseRewards") {
    for (size_t i = 0; i < names.size(); i++) names[i]->Hide();
    if (check) check->visible = false;
    ClosePopup();
  }
}

void CDailyRewardPopup::OnChildScreen(const std::string &name, bool opens) {
  if (!opens) ShowAllButtons();
}
