// CChallengeScoreReceivedScreen: the pop-up for a challenge that a friend sent. The class name is in the binary, member names are ours.
// Init is not written yet.
// MATCH 0x616040 _GLOBAL__sub_I_ChallengeScoreReceivedScreen.cpp
// MATCH 0x6166cc _ZN29CChallengeScoreReceivedScreenC2EP19CGameSystemPointers
// MATCH 0x6167bc _ZN29CChallengeScoreReceivedScreenD2Ev
// MATCH 0x616914 _ZThn392_N29CChallengeScoreReceivedScreenD1Ev
// MATCH 0x61691c _ZN29CChallengeScoreReceivedScreenD0Ev
// MATCH 0x616934 _ZThn392_N29CChallengeScoreReceivedScreenD0Ev
// MATCH 0x6174ec _ZN29CChallengeScoreReceivedScreen4DrawEv
// MATCH 0x617584 _ZN29CChallengeScoreReceivedScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6175ac _ZThn392_N29CChallengeScoreReceivedScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6175cc _ZN29CChallengeScoreReceivedScreen11UpdateInputERKf
// MATCH 0x617608 _ZN29CChallengeScoreReceivedScreen6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../coop/popup.h"
#include "menu_systems.h"

class CChallengeScoreReceivedScreen : public CBloonsBaseScreen, public IButtonDelegate {
public:
  CChallengeScoreReceivedScreen(CGameSystemPointers *systems);
  virtual ~CChallengeScoreReceivedScreen();
  virtual void Init(IScreenData *data);
  virtual void Update(const float &dt);
  virtual void UpdateInput(const float &dt);
  virtual void Draw();
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);

  CSprite *panel;                                  // +0x1f8
  CSpriteButton *accept, *other;                   // +0x200, names are guesses
  CTextObject *texts[4];                           // +0x210
};

CChallengeScoreReceivedScreen::CChallengeScoreReceivedScreen(CGameSystemPointers *systems) : CBloonsBaseScreen("ChallengeScoreReceivedScreen", systems) {
  flags |= STOPS_INPUT;
}

CChallengeScoreReceivedScreen::~CChallengeScoreReceivedScreen() {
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

void CChallengeScoreReceivedScreen::Draw() {
  panel->Draw(true);
  texts[0]->Draw(true);
  texts[1]->Draw(true);
  texts[2]->Draw(true);
  texts[3]->Draw(true);
  accept->Draw(true);
  other->Draw(true);
}

void CChallengeScoreReceivedScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == accept || button == other) screens->Close(this);
}

void CChallengeScoreReceivedScreen::UpdateInput(const float &dt) {
  accept->UpdateTouches(dt);
  other->UpdateTouches(dt);
}

void CChallengeScoreReceivedScreen::Update(const float &dt) {
  accept->Update(dt);
  other->Update(dt);
}
