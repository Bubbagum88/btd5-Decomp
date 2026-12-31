// CChallengeAchievementReceivedScreen: the pop-up for a challenge that a friend sent. The class name is in the binary, member names are ours.
// Init is not written yet.
// MATCH 0x6145e4 _GLOBAL__sub_I_ChallengeAchievementReceivedScreen.cpp
// MATCH 0x614c70 _ZN35CChallengeAchievementReceivedScreenC2EP19CGameSystemPointers
// MATCH 0x614d60 _ZN35CChallengeAchievementReceivedScreenD2Ev
// MATCH 0x614eb8 _ZThn392_N35CChallengeAchievementReceivedScreenD1Ev
// MATCH 0x614ec0 _ZN35CChallengeAchievementReceivedScreenD0Ev
// MATCH 0x614ed8 _ZThn392_N35CChallengeAchievementReceivedScreenD0Ev
// MATCH 0x615a0c _ZN35CChallengeAchievementReceivedScreen4DrawEv
// MATCH 0x615aa4 _ZN35CChallengeAchievementReceivedScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x615acc _ZThn392_N35CChallengeAchievementReceivedScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x615aec _ZN35CChallengeAchievementReceivedScreen11UpdateInputERKf
// MATCH 0x615b28 _ZN35CChallengeAchievementReceivedScreen6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/popup.h"
#include "menu_systems.h"

class CChallengeAchievementReceivedScreen : public CBloonsBaseScreen, public IButtonDelegate {
public:
  CChallengeAchievementReceivedScreen(CGameSystemPointers *systems);
  virtual ~CChallengeAchievementReceivedScreen();
  virtual void Init(IScreenData *data);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

  CSprite *panel;                                  // +0x1f8
  CSpriteButton *accept, *other;                   // +0x200, names are guesses
  CTextObject *texts[4];                           // +0x210
};

CChallengeAchievementReceivedScreen::CChallengeAchievementReceivedScreen(CGameSystemPointers *systems) : CBloonsBaseScreen("ChallengeAchievementReceivedScreen", systems) {
  flags |= STOPS_INPUT;
}

CChallengeAchievementReceivedScreen::~CChallengeAchievementReceivedScreen() {
  if (panel) {
    delete panel;
    panel = 0;
  }
  if (accept) {
    delete accept;
    accept = 0;
  }
  if (other) {
    delete other;
    other = 0;
  }
  for (int i = 0; i < 4; i++) {
    if (texts[i]) {
      delete texts[i];
      texts[i] = 0;
    }
  }
}

void CChallengeAchievementReceivedScreen::Draw() {
  panel->Draw(true);
  texts[0]->Draw(true);
  texts[1]->Draw(true);
  texts[2]->Draw(true);
  texts[3]->Draw(true);
  accept->Draw(true);
  other->Draw(true);
}

void CChallengeAchievementReceivedScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == accept || button == other) screens->Close(this);
}

void CChallengeAchievementReceivedScreen::UpdateInput(const float &dt) {
  accept->UpdateTouches(dt);
  other->UpdateTouches(dt);
}

void CChallengeAchievementReceivedScreen::Update(const float &dt) {
  accept->Update(dt);
  other->Update(dt);
}
