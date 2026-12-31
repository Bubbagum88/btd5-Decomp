// CTransitionScreen: covers the screen, loads, then shows the next screen.
// MATCH 0x6f6070 _GLOBAL__sub_I_TransitionScreen.cpp
// MATCH 0x6f65bc _ZN17CTransitionScreenC2EP19CGameSystemPointers
// MATCH 0x6f66b8 _ZN17CTransitionScreenD2Ev
// MATCH 0x6f6748 _ZN17CTransitionScreenD0Ev
// MATCH 0x6f67e0 _ZN17CTransitionScreen4DrawEv
// MATCH 0x6f67fc _ZN17CTransitionScreen4InitEP11IScreenData
// MATCH 0x6f6b28 _ZN17CTransitionScreen6UpdateERKf
// MATCH 0x6f6ddc _ZN17CTransitionScreen9AddScreenEv
// MATCH 0x6f6e70 _ZN17CTransitionScreen4ShowEv
// MATCH 0x6f6e9c _ZN17CTransitionScreen6UninitEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../coop/spinner.h"
#include "../hud/animation_system.h"
#include "../hud/input.h"
#include "../hud/local_timer.h"
#include "../hud/math_helper.h"
#include "../hud/sprite.h"
#include "transition_screen.h"

void AfterTransition();                            // 0x6a5e30

static Vec2 Rounded(Vec2 v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

CTransitionScreen::CTransitionScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("LoadingScreen", s), picture(0), spinner(0), background(0), state(COVERS), time(0), hasClosedOthers(false) {
  flags |= STOPS_INPUT;
}

void CTransitionScreen::Draw() {
  if (picture) picture->Draw(true);
}

void CTransitionScreen::Init(IScreenData *d) {
  CBloonsBaseScreen::Init(d);
  StartUsingAsset(CAssetBag::TEXTURE, "loading_screen");
  if (d) data = *static_cast<STransitionScreenData *>(d);
  std::string folder = "Assets/JSON/UILayout/";
  picture = new CCompoundSprite(Vec2(CScreen::Instance()->width / 2, CScreen::Instance()->height / 2),
                                textures->GetCompoundSprite(folder, "loading_screen.json", true), 0);
  picture->SetTime(0.0001f);
  background = picture->Find(21);
  spinner = new CSpinner(textures->GetSpriteInfoPtr("loading_screen", "loading_spinner"), 0.05f, 30);
  spinner->visible = false;
  spinner->SetParent(picture->Find(7));
  spinner->MoveTo(Rounded(Vec2(0, 0)));
}

void CTransitionScreen::Update(const float &dt) {
  if (!picture) return;
  if (dt > 1) return;
  const SNoTime &step = reinterpret_cast<const SNoTime &>(dt);
  SNoTime faster = step;
  faster.seconds *= 1.75f;
  picture->Update(faster.seconds);
  faster = step;
  spinner->Update(dt);
  if (data.loader) data.loader->Update(dt);
  if (picture->timeline->state == CAnimationSystem::STOPPED) {
    switch (state) {
    case COVERS:
      spinner->visible = true;
      state = STARTS_LOOP;
      break;
    case STARTS_LOOP:
      for (unsigned i = 0; i < picture->parts.size(); i++) {
        CSprite *part = picture->parts[i];
        if (part->spriteKind == 2) static_cast<CCompoundSprite *>(part)->timeline->Loop(false);
      }
      state = WAITS;
      break;
    case WAITS:
      if (time > 0) {
        state = LOADS;
        time = 0;
        if (data.loader) data.loader->OnTransitionDone();
      } else {
        time += dt;
      }
      break;
    case LOADS: {
      time += dt;
      bool waits = IsLoading();
      if (!waits && time >= 0.25f && AddScreen()) state = SHOWS_NEXT;
      break;
    }
    case SHOWS_NEXT:
      if (!data.screen || data.screen->state == ACTIVE) {
        if (data.loader && !data.loader->IsReady()) break;
        state = UNCOVERS;
        picture->timeline->GoTo(picture->timeline->length);
        spinner->visible = false;
      }
      break;
    case UNCOVERS:
      Close(this);
      if (data.loader) {
        data.loader->Delete();
        data.loader = 0;
      }
      break;
    }
  }
  float x = (512 - CScreen::Instance()->unknown44[0]) * 0.5f;
  if (x != 0 && background) background->SetX(x);
}

bool CTransitionScreen::AddScreen() {
  if (!data.screen) return true;
  if (hasClosedOthers) {
    AfterTransition();
    parent->Add(data.screen, data.data, data.z, data.flags);
    flags &= ~STOPS_UPDATE;
    return true;
  }
  if (data.closesOthers) parent->CloseOthers(this);
  hasClosedOthers = true;
  return false;
}

void CTransitionScreen::Show() {
  CBloonsBaseScreen::Show();
  if (picture) picture->timeline->GoTo(0.5f);
}

void CTransitionScreen::Uninit() {
  CBloonsBaseScreen::Uninit();
  if (spinner) {
    delete spinner;
    spinner = 0;
  }
  if (picture) {
    delete picture;
    picture = 0;
  }
  input->Reset();
}
