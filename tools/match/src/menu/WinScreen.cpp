// CWinScreen: the screen after a game that was won. CWinScreen is in the binary, the member and helper names are ours.
// Init (0x5f95f0), the functions that add the rewards (0x5face8, 0x5fc348, 0x5ff440, 0x6001a0), the button handler
// (0x5fd980) and the reward's picture and text (0x5fe874, 0x5ff028) are not written yet.
// MATCH 0x5f8634 _GLOBAL__sub_I_WinScreen.cpp
// MATCH 0x60011c _Z14RewardKindTextP19CGameSystemPointersi
// NEAR  0x5f91bc _ZN10CWinScreenC2EP19CGameSystemPointers
// MATCH 0x5fd2a4 _ZN10CWinScreen11UpdateInputERKf
// NEAR  0x5fd358 _ZN10CWinScreen6UpdateERKf
// MATCH 0x5f9328 _ZN10CWinScreenD2Ev
// MATCH 0x5f93bc _ZThn392_N10CWinScreenD1Ev
// MATCH 0x5f9450 _ZN10CWinScreenD0Ev
// MATCH 0x5f94ec _ZThn392_N10CWinScreenD0Ev
// MATCH 0x5f9588 _ZN10CWinScreen4DrawEv
// MATCH 0x5f958c _ZN10CWinScreen8SetStateEi
// MATCH 0x5fd580 _ZN10CWinScreen15UpdateButtonsInEv
// MATCH 0x5fd6f8 _ZN10CWinScreen7BringInEP11CMainButton
// MATCH 0x5fd894 _ZN10CWinScreen4ShowEv
// MATCH 0x5fd898 _ZN10CWinScreen6UninitEv
// MATCH 0x5fd934 _ZN10CWinScreen6OnBackEv
// MATCH 0x600694 _ZN14SWinScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include <functional>
#include "../coop/popup.h"
#include "../hud/sprite.h"
#include "../transition/transitions.h"

class CGameMusicManager {
public:
  static CGameMusicManager *Instance();            // 0x415970
  void Unmute();                                   // 0x416048
};

struct SWinScreenData : public IScreenData {
  SWinScreenData()
      : rules(0), monkeyMoney(0), tokens(0), xp(0), collectibles(0), medal(0), unknown2c(true), extraMedal(false), extraMedal2(false), bossType(0),
        huntWon(false), hunted(0), preferredScale(1), buildingScale(0), teamScale(1) {}
  CGameRules *rules;
  unsigned long monkeyMoney, tokens;               // +0x10
  unsigned xp;                                     // +0x20
  int collectibles, medal;                         // +0x24
  bool unknown2c, extraMedal, extraMedal2;         // +0x2c, medals for the reverse and the classic co-op game
  unsigned long bossType;                          // +0x30
  bool huntWon;                                    // +0x38
  unsigned long hunted;                            // +0x40
  float preferredScale, buildingScale, teamScale;  // +0x48, what Preferred Monkey, a building and Monkey Team add
};

// 0x60011c: the text for a reward kind, from the language file. Kinds without text give an empty string.
std::string RewardKindText(CGameSystemPointers *systems, int kind) {
  switch (kind) {
  case 1:
    return systems->loc->GetText(0x176, 0);
  case 4:
    return systems->loc->GetText(0x177, 0);
  case 8:
    return systems->loc->GetText(0x178, 0);
  case 0x20:
    return systems->loc->GetText(0x179, 0);
  case 0x40:
    return systems->loc->GetText(0x17a, 0);
  default:
    return std::string("");
  }
}

// A reward that flies in.
class CWinRewardItem : public CBasePositionableObject {
public:
  CWinRewardItem(CGameSystemPointers *systems, CSprite *icon, boost::shared_ptr<CFont> font, const std::string &text,
                 const std::string &better, SSpriteInfo *spark, float from, float to, int unknown9, bool unknown10);  // 0x52b598
  bool IsDone() const;                             // 0x52bd04, name is a guess
  void Start();                                    // 0x52c07c, name is a guess
  char padc8[0xfc - 0xc8];
  bool started;                                    // +0xfc
  char padfd[0x100 - 0xfd];
  int transition;                                  // +0x100
  char pad104[0x128 - 0x104];
};

// Bloons to pop while the screen is open.
class CQuickPlayBloons : public CBasePositionableObject, public CBaseButton {
public:
  CQuickPlayBloons(CInput *input, const std::string &name, CTransitions *transitions, SCompoundSpriteDef *bloons, void *unknown5,
                   void *unknown6, SSpriteInfo *pop);  // 0x50deb8
  virtual ~CQuickPlayBloons();
  virtual void Draw(bool withChildren);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);       // slot 48, name is a guess
  bool IsPopping() const;                          // 0x50e39c, name is a guess
  void Reset();                                    // 0x50e6e0, name is a guess
  void Pop();                                      // 0x50e968, name is a guess
  char pad[0x228 - 0xc8 - sizeof(CBaseButton)];
};
class CEveryplayPopup {
public:
  virtual ~CEveryplayPopup();
  void Update(CGameSystemPointers *systems);       // 0x6475fc
};

// A button that waits to fly in.
struct SButtonIn {
  CMainButton *button;
  TRANS_ID transition;
};

class CWinScreen : public CPopupScreenBase {
public:
  CWinScreen(CGameSystemPointers *systems);        // 0x5f91bc
  virtual ~CWinScreen();
  virtual void Init(IScreenData *data);
  virtual void Uninit();
  virtual void Show();
  virtual void OnBack();
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void SetState(int state);
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

private:
  enum { ITEMS = 9 };
  void UpdateButtonsIn();                          // 0x5fd580, name is a guess
  void BringIn(CMainButton *button);               // 0x5fd6f8, name is a guess
  void BringButtonsIn() {
    if (buttonsIn) return;
    BringIn(replay);
    BringIn(quit);
    BringIn(closeButton);
    BringIn(next);
    buttonsIn = true;
  }

  SWinScreenData won, bonus;                       // +0x400, bonus = with the event's part
  int phase;                                       // +0x4b0, 1 = the first reward came
  int unknown4b4;
  bool preferred, team;                            // +0x4b8
  std::vector<SButtonIn> coming;                   // +0x4c0
  bool buttonsIn;                                  // +0x4d8
  TRANS_ID unknown4dc, unknown4e0;                 // +0x4dc
  CQuickPlayBloons *left, *right;                  // +0x4e8
  void *unknown4f8[2];                             // +0x4f8
  void *unknown508[3];                             // +0x508
  CWinRewardItem *items[ITEMS];                    // +0x520
  void *unknown568;
  CMainButton *quit, *replay, *next;               // +0x570, the names are guesses
  void *unknown588[2];
  boost::shared_ptr<CFont> rewardFont;             // +0x598
  CEveryplayPopup *overlay;                        // +0x5a8
  bool unknown5b0;                                 // +0x5b0
};

CWinScreen::CWinScreen(CGameSystemPointers *systems)
    : CPopupScreenBase("WinScreen", systems), phase(0), preferred(false), team(false), unknown508(), unknown568(0), quit(0), replay(0), next(0), unknown588(), overlay(0) {
  unknown1fc = true;
  unknown1fd = true;
  left = 0;
  right = 0;
  unknown4f8[0] = unknown4f8[1] = 0;
  buttonsIn = false;
  unknown5b0 = true;
  for (int i = 0; i < ITEMS; i++) items[i] = 0;
  flags |= STOPS_INPUT;
}

CWinScreen::~CWinScreen() {}

void CWinScreen::Draw() { CPopupScreenBase::Draw(); }

void CWinScreen::SetState(int state) {
  CPopupScreenBase::SetState(state);
  if (state == 2 && systems->recorder->IsRecording()) {
    CGameMusicManager::Instance()->Unmute();
    systems->recorder->Stop();
  }
}

void CWinScreen::UpdateInput(const float &dt) {
  CPopupScreenBase::UpdateInput(dt);
  if (left) left->UpdateInput(dt);
  if (right) right->UpdateInput(dt);
  if (input->IsTouch(0, 1)) BringButtonsIn();
  else if (input->IsAnyKey(8)) BringButtonsIn();
}

void CWinScreen::Update(const float &dt) {
  if (overlay) overlay->Update(systems);
  CPopupScreenBase::Update(dt);
  if (left) left->Update(dt);
  if (right) right->Update(dt);
  if (popupState == 2) {
    int count = 0, done = 0;
    for (size_t i = 0; i < ITEMS; i++) {
      if (items[i]) {
        count++;
        items[i]->Update(dt);
        if (items[i]->IsDone()) {
          if (i < ITEMS - 1 && items[i + 1] && !items[i + 1]->started && !items[i + 1]->IsDone()) {
            items[i + 1]->Start();
          } else if (i == 5) {
            if (items[0]->transition) transitions->Resume(items[0]->transition);
            if (items[5]->transition) transitions->Resume(items[5]->transition);
          }
          done++;
        }
      }
    }
    if (done == count) BringButtonsIn();
    if (phase == 0) {
      phase = 1;
      if (items[0] && !items[0]->started) items[0]->Start();
    }
  }
  if (!buttonsIn) {
    if (closeButton) closeButton->visible = false;
    if (replay) replay->visible = false;
    if (quit) quit->visible = false;
    if (next) next->visible = false;
  }
  if (replay && !replay->looksEnabled && systems->recorder->HasRecording()) replay->SetLooksEnabled(true);
  UpdateButtonsIn();
}

void CWinScreen::UpdateButtonsIn() {
  for (std::vector<SButtonIn>::iterator i = coming.begin(); i != coming.end();) {
    CMainButton *button = i->button;
    TRANS_ID id = i->transition;
    if (transitions->IsPaused(id)) transitions->Resume(id);
    static_cast<CSprite &>(*button).SetScale(transitions->GetValue(id), true);
    if (transitions->IsDone(id)) {
      button->SetDisabled(false);
      transitions->DeleteTransition(id);
      i = coming.erase(i);
    } else {
      ++i;
    }
  }
}

void CWinScreen::BringIn(CMainButton *button) {
  if (!button) return;
  static_cast<CSprite *>(button)->SetScale(Vec2(0, 0));
  button->visible = true;
  SButtonIn in = {button, transitions->Create(0, true)};
  coming.push_back(in);
  transitions->AddStep(in.transition, 0, 0, 1, 0.25f, static_cast<TRANSITION_TYPE>(0));
  transitions->AddStep(in.transition, 0, 1, 1, 0.2f, static_cast<TRANSITION_TYPE>(6));
  transitions->Pause(in.transition);
}

void CWinScreen::Show() { CPopupScreenBase::Show(); }

void CWinScreen::Uninit() {
  CPopupScreenBase::Uninit();
  systems->transitions->DeleteTransition(unknown4dc);
  systems->transitions->DeleteTransition(unknown4e0);
  for (size_t i = 0; i < coming.size(); i++) transitions->DeleteTransition(coming[i].transition);
  input->Reset();
  if (overlay) {
    delete overlay;
    overlay = 0;
  }
}

void CWinScreen::OnBack() {
  if (popupState == 2 && !closing) {
    SButtonEvent event;
    OnButton(closeButton, event);
  }
}
