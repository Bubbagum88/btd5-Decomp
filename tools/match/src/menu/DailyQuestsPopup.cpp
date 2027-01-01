// CDailyQuestsPopup: the three daily quests. CDailyQuestsPopup and On(CDailyQuestsUpdated) are in the binary, the other names
// are ours.
// NEAR 0x6423e8 _ZN17CDailyQuestsPopupC2EP19CGameSystemPointers (the original keeps the observer part in a register)
// NEAR 0x642578 _ZThn392_N17CDailyQuestsPopupD1Ev
// NEAR 0x6426e0 _ZThn392_N17CDailyQuestsPopupD0Ev (both: another register for the object)
// MATCH 0x641d5c _GLOBAL__sub_I_DailyQuestsPopup.cpp
// MATCH 0x64250c _ZN17CDailyQuestsPopupD2Ev
// NEAR  0x642578 _ZThn392_N17CDailyQuestsPopupD1Ev
// MATCH 0x6425f0 _ZThn1024_N17CDailyQuestsPopupD1Ev
// MATCH 0x64266c _ZN17CDailyQuestsPopupD0Ev
// NEAR  0x6426e0 _ZThn392_N17CDailyQuestsPopupD0Ev
// MATCH 0x642760 _ZThn1024_N17CDailyQuestsPopupD0Ev
// MATCH 0x6427e4 _ZN17CDailyQuestsPopup10LoadAssetsEv
// MATCH 0x642968 _ZN17CDailyQuestsPopup4InitEP11IScreenData
// MATCH 0x643454 _ZN17CDailyQuestsPopup6UninitEv
// MATCH 0x6434f4 _ZN17CDailyQuestsPopup6UpdateERKf
// MATCH 0x64356c _ZN17CDailyQuestsPopup11UpdateInputERKf
// MATCH 0x643570 _ZN17CDailyQuestsPopup4DrawEv
// MATCH 0x643574 _ZN17CDailyQuestsPopup4ShowEv
// MATCH 0x6435f8 _ZN17CDailyQuestsPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x643770 _ZThn392_N17CDailyQuestsPopup8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x643778 _ZN17CDailyQuestsPopup6OnBackEv
// MATCH 0x6437d0 _ZN17CDailyQuestsPopup13OnChildScreenERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x643830 _ZN17CDailyQuestsPopup8SetStateEi
// MATCH 0x643834 _ZN17CDailyQuestsPopup2OnEP19CDailyQuestsUpdatedPb
// MATCH 0x64395c _ZThn1024_N17CDailyQuestsPopup2OnEP19CDailyQuestsUpdatedPb
// MATCH 0x643964 _ZN9CObserverI19CDailyQuestsUpdatedE7ReceiveEP6IEventPb
// MATCH 0x6439a4 _ZN9CObserverI19CDailyQuestsUpdatedE11ManagerGoneEv
// MATCH 0x6439ac _ZN9CObserverI19CDailyQuestsUpdatedE2OnEPS0_
// MATCH 0x6439b0 _ZN9CObserverI19CDailyQuestsUpdatedED2Ev
// MATCH 0x6439ec _ZN9CObserverI19CDailyQuestsUpdatedED0Ev
// MATCH 0x643a28 _ZN9CObserverI19CDailyQuestsUpdatedE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/popup.h"
#include "../hud/events.h"
#include "../hud/logger.h"
#include "../hud/positionable.h"
#include "../hud/font.h"
#include "menu_systems.h"

class CDailyQuestsUpdated : public IEvent {};
class CDailyQuest {
public:
  char pad0[0xa4];
  bool active;                                     // +0xa4
};

// As in src/quest/daily_quest_manager.h.
class CDailyQuestManager {
public:
  CDailyQuest *GetActiveQuest(int index) const;    // 0x410e58
  char pad0[0x58];
  bool updated;                                    // +0x58
  bool changed;                                    // +0x59
  void Refresh(bool unknown);                      // 0x4100c0
};
// One quest's part of the pop-up.
class CDailyQuestInfoPanel : public CBasePositionableObject {
public:
  CDailyQuestInfoPanel(CTransitions *transitions, CDailyQuest *quest, boost::shared_ptr<CFont> big,
                       boost::shared_ptr<CFont> small, IButtonDelegate *delegate, CGameSystemPointers *systems);  // 0x4d99ac
  void SetQuest(CDailyQuest *quest);               // 0x4de568
  std::string GetButtonName();                     // 0x4de5c4
  void OnPressed();                                // 0x4de5fc
  void UpdateTime();                               // 0x4dd2b4
  char pad[0x1e8 - sizeof(CBasePositionableObject)];
};
class CPlayerProfileV1 {
public:
  bool Save(CBaseFileIO *files, bool updateTime, bool updateQuests);  // 0x48ab5c
};
class CMainMenuScreen {
public:
  void RefreshHut();                               // 0x6875c4
};
struct IMainMenuPause {
#define V(n) virtual void slot##n();
  V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
  V(21) V(22) V(23) V(24) V(25)
#undef V
  virtual void Pause();                            // slot 26, name is a guess
};

class CDailyQuestsPopup : public CPopupScreenBase, public CObserver<CDailyQuestsUpdated> {
public:
  CDailyQuestsPopup(CGameSystemPointers *systems); // 0x6423e8
  virtual ~CDailyQuestsPopup();                    // 0x64250c
  virtual void LoadAssets();                       // 0x6427e4
  virtual void Init(IScreenData *data);            // 0x642968
  virtual void Uninit();                           // 0x643454
  virtual void Show();                             // 0x643574
  virtual void OnBack();                           // 0x643778
  virtual void OnChildScreen(const std::string &name, bool opens);  // 0x6437d0
  virtual void Update(const float &dt);            // 0x6434f4
  virtual void UpdateInput(const float &dt);       // 0x64356c
  virtual void Draw();                             // 0x643570
  virtual void SetState(int state);                // 0x643830
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6435f8
  virtual void On(CDailyQuestsUpdated *event, bool *stop);  // 0x643834

  CBasePositionableObject *list;                  // +0x410, name is a guess
  std::vector<CDailyQuestInfoPanel *> panels;      // +0x418
  float timer;                                     // +0x430
};

CDailyQuestsPopup::CDailyQuestsPopup(CGameSystemPointers *systems)
    : CPopupScreenBase("DailyQuests", systems), list(0), timer(0) {
  flags |= STOPS_INPUT;
  Observe(systems->events);
  systems->quests->updated = false;
}

CDailyQuestsPopup::~CDailyQuestsPopup() {}

void CDailyQuestsPopup::LoadAssets() {
  CPopupScreenBase::LoadAssets();
  StartUsingAsset(CAssetBag::eAssetType(1), "oetztype_24_black_stroke");
  StartUsingAsset(CAssetBag::eAssetType(1), "main_menu_font");
  StartUsingAsset(CAssetBag::eAssetType(0), "daily_quests");
  StartUsingAsset(CAssetBag::eAssetType(0), "quest_icons");
}

void CDailyQuestsPopup::Init(IScreenData *data) {
  CPopupScreenBase::Init(data);
  systems->quests->Refresh(false);
  boost::shared_ptr<CFont> text = fonts->GetFont("oetztype_24_black_stroke");
  boost::shared_ptr<CFont> main = fonts->GetFont("main_menu_font");
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_24");
  layout.at = Vec2(0, 0);
  unknown1fc = true;
  unknown1fd = true;
  layout.columns = 1;
  layout.cell = Vec2(120, 105);
  style.textAt = Vec2(0, 48);
  style.unknown14 = Vec2(0, 0);
  style.sheet = "newshared";
  style.iconSheet = "shared_sheet";
  SetRow(1, 0, 0, -1.0f);
  SetTitle(systems->loc->GetText(0xb97, 0).c_str());
  AddCloseButton(0, "");
  CBasePositionableObject *box = new CBasePositionableObject();
  list = box;
  list->SetParent(content);
  list->MoveTo(0, 0);
  int top = CScreen::Instance()->height / -4;
  for (int count = 0, i = 0; i < 3; i++) {
    CDailyQuest *quest = systems->quests->GetActiveQuest(i);
    if (!quest) {
      Logger::Get().Log("Game/Screens/Generic/Menu/DailyQuestsPopup.cpp",
                        "virtual void CDailyQuestsPopup::Init(IScreenData *)", 112, "Quest not found!!");
    } else if (quest->active) {
      CDailyQuestInfoPanel *panel = new CDailyQuestInfoPanel(transitions, quest, big, small, this, systems);
      panel->SetParent(list);
      panel->MoveTo(0, count * 90 + top);
      panels.push_back(panel);
      count++;
    }
  }
  for (int i = panels.size() - 1; i >= 0; i--) AddOnTop(panels[i], content, true, 0);
  AddCorner("newshared", "newshared_vines", 0, 1, 1, 0);
  AddCorner("newshared", "newshared_vines", 1, 1, 1, 1);
  AddCorner("daily_quests", "daily_quests_envelopes", 2, 1, 1, 0);
  AddCorner("daily_quests", "daily_quests_envelopes", 3, 1, 1, 1);
  Layout();
}

void CDailyQuestsPopup::Uninit() {
  CPopupScreenBase::Uninit();
  systems->profile->Save(files, true, true);
  systems->quests->changed = false;
  reinterpret_cast<CMainMenuScreen *>(screens->FindFromSelf("MainMenuScreen"))->RefreshHut();
}

void CDailyQuestsPopup::Update(const float &dt) {
  CPopupScreenBase::Update(dt);
  timer += dt;
  if (timer > 60.0f) {
    for (size_t i = 0; i < panels.size(); i++) panels[i]->UpdateTime();
    timer = 0;
  }
}

void CDailyQuestsPopup::UpdateInput(const float &dt) { CPopupScreenBase::UpdateInput(dt); }

void CDailyQuestsPopup::Draw() { CPopupScreenBase::Draw(); }

void CDailyQuestsPopup::Show() {
  CPopupScreenBase::Show();
  reinterpret_cast<IMainMenuPause *>(screens->FindFromSelf("MainMenuScreen"))->Pause();
}

void CDailyQuestsPopup::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == closeButton) {
    input->Reset();
    ClosePopup();
    return;
  }
  for (size_t i = 0; i < panels.size(); i++) {
    if (panels[i]->GetButtonName() == button->name) panels[i]->OnPressed();
  }
}

void CDailyQuestsPopup::OnBack() {
  CPopupScreenBase::OnBack();
  if (popupState == 2 && !closing && children.empty()) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}

void CDailyQuestsPopup::OnChildScreen(const std::string &name, bool opens) {
  if (!opens && name != "ConfirmationScreen") ShowAllButtons();
}

void CDailyQuestsPopup::SetState(int state) { CPopupScreenBase::SetState(state); }

void CDailyQuestsPopup::On(CDailyQuestsUpdated *event, bool *stop) {
  if (popupState == 1 || popupState == 2) {
    for (int i = 0; i < 3; i++) {
      CDailyQuest *quest = systems->quests->GetActiveQuest(i);
      if (quest)
        panels[i]->SetQuest(quest);
      else
        Logger::Get().Log("Game/Screens/Generic/Menu/DailyQuestsPopup.cpp",
                          "virtual void CDailyQuestsPopup::HandleEvent(CDailyQuestsUpdated *, bool &)", 304,
                          "Quest not found!!");
    }
  }
}
