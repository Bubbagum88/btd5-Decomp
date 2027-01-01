// CChallengeScoreReceivedScreen: the pop-up for a challenge that a friend sent. The class name is in the binary, member names are ours.
// MATCH 0x616040 _GLOBAL__sub_I_ChallengeScoreReceivedScreen.cpp
// MATCH 0x6166cc _ZN29CChallengeScoreReceivedScreenC2EP19CGameSystemPointers
// MATCH 0x6167bc _ZN29CChallengeScoreReceivedScreenD2Ev
// MATCH 0x616914 _ZThn392_N29CChallengeScoreReceivedScreenD1Ev
// MATCH 0x61691c _ZN29CChallengeScoreReceivedScreenD0Ev
// MATCH 0x616934 _ZThn392_N29CChallengeScoreReceivedScreenD0Ev
// Init is NEAR: 12 bytes short, in the landing pads.
// NEAR  0x616950 _ZN29CChallengeScoreReceivedScreen4InitEP11IScreenData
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
#include "../bloon/string_helper.h"
#include "../coop/popup.h"
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "menu_systems.h"

// What the pop-up is given. Names are ours.
struct SChallengeScoreData : public IScreenData {
  std::string name;                                // +0x8
  unsigned long score;                             // +0x20
  std::string middle, bottom;                      // +0x28
};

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

void CChallengeScoreReceivedScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  SChallengeScoreData *lines = static_cast<SChallengeScoreData *>(data);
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
  std::string score = StringHelper::Format<unsigned long>("%llu", lines->score);
  boost::shared_ptr<CFont> big = fonts->GetFont("oetztype_30_black_stroke");
  boost::shared_ptr<CFont> small = fonts->GetFont("oetztype_22_black_stroke");
  SetupFontObject(&texts[0], panel, big, Vec2(0, panel->GetScaledHeight() / -3), 0, 0, lines->name,
                  CColour(255, 255, 255, 255));
  SetupFontObject(&texts[1], panel, small, Vec2(0, panel->GetScaledHeight() * -0.25f), 0, 0, score,
                  CColour(255, 255, 255, 255));
  SetupFontObject(&texts[2], panel, small, Vec2(0, 0), 0, 0, lines->middle, CColour(255, 255, 255, 255));
  SetupFontObject(&texts[3], panel, small, Vec2(0, panel->GetScaledHeight() / 6), 0, 0, lines->bottom,
                  CColour(255, 255, 255, 255));
  texts[0]->SetWrapping(panel->GetScaledWidth(), true);
  texts[1]->SetWrapping(panel->GetScaledWidth(), true);
  texts[2]->SetWrapping(panel->GetScaledWidth(), true);
  texts[3]->SetWrapping(panel->GetScaledWidth(), true);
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
