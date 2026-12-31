// The player picks the tower that an ability (Overclock) is for. The game waits meanwhile.
// MATCH 0x5f30f4 _GLOBAL__sub_I_TowerTargetScreen.cpp
// MATCH 0x5f36c0 _ZN18CTowerTargetScreenC2EP19CGameSystemPointers
// MATCH 0x5f3790 _ZN18CTowerTargetScreen4InitEP11IScreenData
// MATCH 0x5f3b6c _ZN18CTowerTargetScreen6UninitEv
// MATCH 0x5f3b98 _ZN18CTowerTargetScreen9GetTowersE4Vec2fRNSt6__ndk16vectorIP10CBaseTowerNS1_9allocatorIS4_EEEE
// MATCH 0x5f3d2c _ZN18CTowerTargetScreen4DrawEv
// MATCH 0x5f3e8c _ZN18CTowerTargetScreen11UpdateInputERKf
// MATCH 0x5f3ff8 _ZN18CTowerTargetScreen6UpdateERKf
// MATCH 0x5f4010 _ZN18CTowerTargetScreen7OnPauseEv
// MATCH 0x5f4034 _ZN18CTowerTargetScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5f406c _ZThn392_N18CTowerTargetScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5f40a8 _ZN18CTowerTargetScreen2OnEP14CLostGameEventPb
// MATCH 0x5f40c4 _ZThn408_N18CTowerTargetScreen2OnEP14CLostGameEventPb
// MATCH 0x5f40e8 _ZN18CTowerTargetScreenD2Ev
// MATCH 0x5f41d0 _ZN18CTowerTargetScreenD0Ev
// MATCH 0x5f41e8 _ZThn392_N18CTowerTargetScreenD1Ev
// MATCH 0x5f41f0 _ZThn392_N18CTowerTargetScreenD0Ev
// MATCH 0x5f420c _ZThn408_N18CTowerTargetScreenD1Ev
// MATCH 0x5f4214 _ZThn408_N18CTowerTargetScreenD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "input.h"
#include "tower_target_screen.h"
#include "coloured_quad.h"
#include "screen.h"
#include "text_object.h"

CTowerTargetScreen::CTowerTargetScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("TowerTargetScreen", s), tower(0), target(0), task(0), text(0), done(0) {
  flags |= STOPS_INPUT;
}

void CTowerTargetScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CLostGameEvent>::Observe(systems->events);
  STowerTargetScreenData *d = static_cast<STowerTargetScreenData *>(data);
  tower = d->tower;
  task = d->task;
  // Phones that aren't wide have no room beside the map.
  if (CScreen::Instance()->device == 0) {
    if (!(CScreen::Instance()->device == 0 &&
          CScreen::Instance()->width / CScreen::Instance()->unknown2c >= CScreen::Instance()->unknown4c))
      flags |= STOPS_DRAW;
    textX = CScreen::Instance()->width / 2;
  } else if (CScreen::Instance()->device == 1) {
    textX = (systems->map->bounds.left + systems->map->bounds.right) * 0.5f;
  }
  int id = systems->input->HasMouse() ? 3166 : 230;
  boost::shared_ptr<CFont> font = fonts->GetFont("oetztype_30_black_stroke");
  text = new CTextObject(Vec2(textX, CScreen::Instance()->height * 0.05), font, loc->GetText(id, 0));
  text->SetAnchors(0, 3);
  text->SetColour(kColourRed, 0);
  text->Draw(true);
}

void CTowerTargetScreen::Uninit() {
  CBaseScreen::Uninit();
  if (text) {
    delete text;
    text = 0;
  }
}

void CTowerTargetScreen::GetTowers(Vec2 at, float radius, std::vector<CBaseTower *> &out) {
  std::vector<CBaseTower *> near;
  systems->towers->GetInRange(at, radius, near);
  out.clear();
  for (unsigned i = 0, count = near.size(); i < count; i++) {
    CBaseTower *t = near[i];
    if (!t->isAircraft) out.push_back(t);
  }
}

void CTowerTargetScreen::Draw() {
  CColouredQuad shade(Vec2(CScreen::Instance()->width, CScreen::Instance()->height) * 0.5f,
                      Vec2(CScreen::Instance()->width, CScreen::Instance()->height));
  shade.SetColour(CColour(0, 0, 0, 38), CColouredQuad::ALL);
  shade.Draw(true);
  text->Draw(true);
}

void CTowerTargetScreen::UpdateInput(const float &dt) {
  if (!input->IsTouch(0, IS_NEW) || done != 0) return;
  Vec2 at = input->GetTouchPosition(0, AT_START);
  std::vector<CBaseTower *> near;
  GetTowers(at, 65, near);
  float best = 65 * 65;
  CBaseTower *closest = 0;
  for (unsigned i = 0, count = near.size(); i < count; i++) {
    float distance = (near[i]->GetPosition() - at).LengthSquared();
    if (distance < best) {
      best = distance;
      closest = near[i];
    }
  }
  if (closest) {
    target = closest;
    done = 1;
    task->hasTarget = true;
    task->SetTarget(target->GetPosition());
  }
}

void CTowerTargetScreen::Update(const float &dt) {
  if (done == 1) CBaseScreen::Close(this);
}

void CTowerTargetScreen::OnPause() {
  CBaseScreen::OnPause();
  Cancel();
}

void CTowerTargetScreen::On(CRoundEndedEvent *event, bool *stop) {
  if (systems->mode->unknown80 != 1) Cancel();
}

void CTowerTargetScreen::On(CLostGameEvent *event, bool *stop) { Cancel(); }
