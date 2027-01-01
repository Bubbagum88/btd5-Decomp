// CChallengeAchievementReceivedScreen: the pop-up for a challenge that a friend sent. The class name is in the binary, member names are ours.
// MATCH 0x6145e4 _GLOBAL__sub_I_ChallengeAchievementReceivedScreen.cpp
// MATCH 0x614c70 _ZN35CChallengeAchievementReceivedScreenC2EP19CGameSystemPointers
// MATCH 0x614d60 _ZN35CChallengeAchievementReceivedScreenD2Ev
// MATCH 0x614eb8 _ZThn392_N35CChallengeAchievementReceivedScreenD1Ev
// MATCH 0x614ec0 _ZN35CChallengeAchievementReceivedScreenD0Ev
// MATCH 0x614ed8 _ZThn392_N35CChallengeAchievementReceivedScreenD0Ev
// Init is NEAR: 8 bytes short, in the landing pads.
// NEAR  0x614ef4 _ZN35CChallengeAchievementReceivedScreen4InitEP11IScreenData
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
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "menu_systems.h"

// What the pop-up is given: four lines of text. Names are ours.
struct SChallengeReceivedData : public IScreenData {
  std::string lines[4];                            // +0x8
};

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

void CChallengeAchievementReceivedScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  SChallengeReceivedData *lines = static_cast<SChallengeReceivedData *>(data);
  StartUsingAsset(CAssetBag::TEXTURE, "icloud_popup");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::FONT, "oetztype_22_black_stroke");
  panel = new CSprite(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2,
                      textures->GetSpriteInfoPtr("icloud_popup", "planks"), false);
  accept = new CSpriteButton(input, "AcceptChallenge",
                             Vec2(panel->GetScaledWidth() * 0.25f, panel->GetScaledHeight() * 0.25f),
                             textures->GetSpriteInfoPtr("icloud_popup", "save_icon"), true);
  accept->AddDelegate(SButtonDelegate(15, 8, this));
  accept->SetParent(panel);
  other = new CSpriteButton(input, "Later",
                            Vec2(panel->GetScaledWidth() * -0.25f, panel->GetScaledHeight() * 0.25f),
                            textures->GetSpriteInfoPtr("icloud_popup", "delete_icon"), true);
  other->AddDelegate(SButtonDelegate(15, 8, this));
  other->SetParent(panel);
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_22_black_stroke");
  SetupFontObject(&texts[0], panel, big, Vec2(0, panel->GetScaledHeight() / -3), 0, 0, lines->lines[0],
                  CColour(255, 255, 255, 255));
  SetupFontObject(&texts[1], panel, small, Vec2(0, panel->GetScaledHeight() * -0.25f), 0, 0, lines->lines[1],
                  CColour(255, 255, 255, 255));
  SetupFontObject(&texts[2], panel, small, Vec2(0, 0), 0, 0, lines->lines[2], CColour(255, 255, 255, 255));
  SetupFontObject(&texts[3], panel, small, Vec2(0, panel->GetScaledHeight() / 6), 0, 0, lines->lines[3],
                  CColour(255, 255, 255, 255));
  texts[0]->SetWrapping(panel->GetScaledWidth(), true);
  texts[1]->SetWrapping(panel->GetScaledWidth(), true);
  texts[2]->SetWrapping(panel->GetScaledWidth(), true);
  texts[3]->SetWrapping(panel->GetScaledWidth(), true);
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
