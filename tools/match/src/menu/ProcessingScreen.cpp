// CProcessingScreen: a sprite that turns while something is being done. The class name is in the binary.
// MATCH 0x6aa0f4 _GLOBAL__sub_I_ProcessingScreen.cpp
// MATCH 0x6aa780 _ZN17CProcessingScreenC2EP19CGameSystemPointers
// MATCH 0x6aa854 _ZN17CProcessingScreenD2Ev
// MATCH 0x6aa91c _ZThn392_N17CProcessingScreenD1Ev
// MATCH 0x6aa924 _ZN17CProcessingScreenD0Ev
// MATCH 0x6aa93c _ZThn392_N17CProcessingScreenD0Ev
// MATCH 0x6aa958 _ZN17CProcessingScreen4InitEP11IScreenData
// MATCH 0x6aa9e8 _ZN17CProcessingScreen4DrawEv
// MATCH 0x6aa9fc _ZN17CProcessingScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6aaa00 _ZThn392_N17CProcessingScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6aaa04 _ZN17CProcessingScreen11UpdateInputERKf
// MATCH 0x6aaa08 _ZN17CProcessingScreen6UpdateERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../hud/bloons_screen.h"
#include "../hud/button.h"
#include "../hud/screen.h"
#include "../hud/sprite.h"

struct SProcessingScreenData : public IScreenData {
  SSpriteInfo *sprite;                             // +0x8
};

class CProcessingScreen : public CBloonsBaseScreen, public IButtonDelegate {
public:
  CProcessingScreen(CGameSystemPointers *systems);  // 0x6aa780
  virtual ~CProcessingScreen();                    // 0x6aa854
  virtual void Init(IScreenData *data);            // 0x6aa958
  virtual void Update(const float &dt);            // 0x6aaa08
  virtual void UpdateInput(const float &dt);       // 0x6aaa04
  virtual void Draw();                             // 0x6aa9e8
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6aa9fc

private:
  CSprite *sprite;                                 // +0x1f8
};

CProcessingScreen::CProcessingScreen(CGameSystemPointers *systems) : CBloonsBaseScreen("ProcessingScreen", systems) {
  flags |= STOPS_INPUT;
}

CProcessingScreen::~CProcessingScreen() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CProcessingScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  sprite = new CSprite(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2), static_cast<SProcessingScreenData *>(data)->sprite, false);
}

void CProcessingScreen::Draw() { sprite->Draw(true); }

void CProcessingScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {}

void CProcessingScreen::UpdateInput(const float &dt) {}

void CProcessingScreen::Update(const float &dt) { sprite->SetAngle(sprite->angle + dt * 360.0f); }
