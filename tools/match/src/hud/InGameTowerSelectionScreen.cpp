// The player drags a tower to another place, for the Redeploy ability of the heli pilot.
// MATCH 0x5dd968 _GLOBAL__sub_I_InGameTowerSelectionScreen.cpp
// MATCH 0x5ddf3c _ZN27CInGameTowerSelectionScreenC2EP19CGameSystemPointers
// MATCH 0x5de03c _ZN27CInGameTowerSelectionScreen4InitEP11IScreenData
// MATCH 0x5de564 _ZN27CInGameTowerSelectionScreen6UninitEv
// MATCH 0x5de5b0 _ZN27CInGameTowerSelectionScreen9GetTowersERNSt6__ndk16vectorIP10CBaseTowerNS0_9allocatorIS3_EEEE4Vec2f
// MATCH 0x5de8c0 _ZN27CInGameTowerSelectionScreen4DrawEv
// MATCH 0x5dee4c _ZN27CInGameTowerSelectionScreen11UpdateInputERKf
// MATCH 0x5df304 _ZN27CInGameTowerSelectionScreen7OnPauseEv
// MATCH 0x5df364 _ZN27CInGameTowerSelectionScreen6OnBackEv
// MATCH 0x5df3bc _ZN27CInGameTowerSelectionScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5df434 _ZThn392_N27CInGameTowerSelectionScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5df4b0 _ZN27CInGameTowerSelectionScreen2OnEP14CLostGameEventPb
// MATCH 0x5df508 _ZThn408_N27CInGameTowerSelectionScreen2OnEP14CLostGameEventPb
// MATCH 0x5df568 _ZN27CInGameTowerSelectionScreen2OnEP18CTowerRemovedEventPb
// MATCH 0x5df5d8 _ZThn424_N27CInGameTowerSelectionScreen2OnEP18CTowerRemovedEventPb
// MATCH 0x5df64c _ZN27CInGameTowerSelectionScreenD2Ev
// MATCH 0x5df7e8 _ZN27CInGameTowerSelectionScreenD0Ev
// MATCH 0x5df800 _ZThn392_N27CInGameTowerSelectionScreenD1Ev
// MATCH 0x5df808 _ZThn392_N27CInGameTowerSelectionScreenD0Ev
// MATCH 0x5df824 _ZThn408_N27CInGameTowerSelectionScreenD1Ev
// MATCH 0x5df82c _ZThn408_N27CInGameTowerSelectionScreenD0Ev
// MATCH 0x5df848 _ZThn424_N27CInGameTowerSelectionScreenD1Ev
// MATCH 0x5df850 _ZThn424_N27CInGameTowerSelectionScreenD0Ev
// MATCH 0x5a1d18 _ZN9CObserverI14CLostGameEventE7ReceiveEP6IEventPb
// MATCH 0x5a1d58 _ZN9CObserverI14CLostGameEventE11ManagerGoneEv
// MATCH 0x5a1d60 _ZN9CObserverI14CLostGameEventE2OnEPS0_
// MATCH 0x5a1dc4 _ZN9CObserverI14CLostGameEventED0Ev
// MATCH 0x5a1e00 _ZN9CObserverI14CLostGameEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "input.h"
#include "in_game_tower_selection_screen.h"
#include "coloured_quad.h"
#include "debug_circle.h"
#include "game_screen.h"
#include "network_events.h"
#include "screen.h"
#include "sprite.h"
#include "text_object.h"

CInGameTowerSelectionScreen::CInGameTowerSelectionScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("InGameTowerSelectionScreen", s), tower(0), target(0), reticule(0), fits(false), map(0),
      dragging(0) {
  flags |= STOPS_INPUT;
}

void CInGameTowerSelectionScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  textFont = fonts->GetFont("oetztype_30_black_stroke");
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  StartUsingAsset(CAssetBag::FONT, "oetztype_30_black_stroke");
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CLostGameEvent>::Observe(systems->events);
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
  SInGameTowerSelectionData *d = static_cast<SInGameTowerSelectionData *>(data);
  tower = d->tower;
  weapon = d->weapon;
  // Phones that aren't wide have no room beside the map.
  if (CScreen::Instance()->device == 0) {
    if (!(CScreen::Instance()->device == 0 &&
          CScreen::Instance()->width / CScreen::Instance()->unknown2c >= CScreen::Instance()->unknown4c))
      flags |= STOPS_DRAW;
    textX = CScreen::Instance()->width / 2;
  } else if (CScreen::Instance()->device == 1) {
    textX = (systems->map->bounds.left + systems->map->bounds.right) * 0.5f;
  }
  CGameScreen *game = static_cast<CGameScreen *>(screens->Find("GameScreen"));
  CMap *m = game->map;
  screen = game;
  map = m;
  reticule = new CCompoundSprite(
      Vec2(0, 0), textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", "mortar_small_reticule.json", true), 0);
  text = systems->loc->GetText(229, 0);
  otherSide = screen->otherSide;
  otherSideText = screen->otherSideText;
  blink = 0;
}

void CInGameTowerSelectionScreen::Uninit() {
  CBaseScreen::Uninit();
  if (reticule) {
    delete reticule;
    reticule = 0;
  }
  otherSide->SetAlpha(0.0f, CColouredQuad::ALL);
  otherSideText->SetAlpha(0);
}

namespace {
// Towers that can't be moved, those with both upgrade paths at least this far.
struct SFixedTower {
  SFixedTower(unsigned long t, unsigned l, unsigned r) : type(t), left(l), right(r) {}
  bool Allows(const CBaseTower *t) const {
    return type != t->type || (unsigned)t->upgrades[0] < left || (unsigned)t->upgrades[1] < right;
  }
  unsigned long type;
  unsigned left, right;
};
}

void CInGameTowerSelectionScreen::GetTowers(std::vector<CBaseTower *> &out, Vec2 at, float radius) {
  std::vector<CBaseTower *> near;
  if (radius > 0)
    systems->towers->GetInRange(at, radius, near);
  else
    near = systems->towers->GetTowers();
  SFixedTower fixed[] = {SFixedTower(1ul << 48, 0, 0), SFixedTower(0x2000, 0, 0), SFixedTower(0x4000, 0, 0),
                         SFixedTower(0x800, 4, 0)};
  out.clear();
  for (unsigned i = 0, count = near.size(); i < count; i++) {
    CBaseTower *t = near[i];
    if (t == tower || t->isAircraft || t->player != systems->mode->side) continue;
    bool ok = true;
    for (int j = 0; ok && j < 4; j++) ok = fixed[j].Allows(t);
    if (ok) out.push_back(t);
  }
}

void CInGameTowerSelectionScreen::Draw() {
  CColouredQuad shade(Vec2(CScreen::Instance()->width, CScreen::Instance()->height) * 0.5f,
                      Vec2(CScreen::Instance()->width, CScreen::Instance()->height));
  shade.SetColour(CColour(0, 0, 0, 38), CColouredQuad::ALL);
  shade.Draw(true);
  CTextObject *line = new CTextObject(Vec2(textX, CScreen::Instance()->height * 0.05), textFont, text);
  line->SetAnchors(0, 3);
  line->SetColour(kColourRed, 0);
  line->Draw(true);
  delete line;
  switch (dragging) {
  case 0: {
    std::vector<CBaseTower *> all;
    GetTowers(all, Vec2(0, 0), -1);
    for (unsigned i = 0, count = all.size(); i < count; i++) {
      reticule->MoveTo(all[i]->GetPosition());
      reticule->Draw(true);
    }
    break;
  }
  case 1: {
    reticule->Draw(true);
    CColour colour(0, 0, 0, 22);
    if (!fits) colour.colour.r = 255;
    static CDebugCircle *circle = new CDebugCircle(Vec2(0, 0), 1, CColour(255, 255, 255, 128), 360);
    circle->SetColour(colour);
    circle->MoveTo(reticule->GetPosition());
    float radius = 35;
    circle->SetRadius(radius);
    circle->Draw(true);
    circle->SetRadius(34.15f);
    circle->Draw(true);
    circle->SetRadius(32);
    circle->Draw(true);
    circle->SetRadius(31.15f);
    circle->Draw(true);
    circle->SetRadius(29);
    circle->Draw(true);
    circle->SetRadius(28.15f);
    circle->Draw(true);
    Vec2 was = target->GetPosition();
    target->MoveTo(reticule->GetPosition());
    target->DrawSprite();
    target->MoveTo(was);
    break;
  }
  }
}

void CInGameTowerSelectionScreen::UpdateInput(const float &dt) {
  if (input->IsTouch(0, IS_NEW) && dragging == 0) {
    Vec2 at = input->GetTouchPosition(0, AT_START);
    std::vector<CBaseTower *> near;
    GetTowers(near, at, 65);
    float best = 65 * 65;
    CBaseTower *closest = 0;
    for (unsigned i = 0, count = near.size(); i < count; i++) {
      if (near[i]->player != systems->mode->side) continue;
      float distance = (near[i]->GetPosition() - at).LengthSquared();
      if (distance < best) {
        best = distance;
        closest = near[i];
      }
    }
    if (closest) {
      target = closest;
      dragging = 1;
      reticule->MoveTo(at);
    } else {
      Cancel();
    }
  } else if (dragging == 1) {
    if (input->IsTouch(0, IS_DOWN)) {
      Vec2 at = input->GetTouchPosition(0, AT_MOVE);
      reticule->MoveTo(at);
      Vec2 was = target->GetPosition();
      target->MoveTo(reticule->GetPosition());
      CMapMaskModifier *on = 0;
      fits = map->Fits(target, &on);
      target->MoveTo(was);
      if (otherSide && screen->coop) {
        float x = reticule->GetPosition().x;
        float left = otherSide->GetTopLeft().x;
        float right = otherSide->GetBottomRight().x;
        if (x >= left && x <= right) {
          blink += dt;
          fits = false;
        } else {
          blink -= dt;
        }
        blink = Clamp((double)blink, 0, 0.5);
        float part = Clamp((double)(blink * 2), 0, 1);
        otherSide->SetAlpha(Lerp(0, 0.5f, part), CColouredQuad::ALL);
        otherSideText->SetAlpha(Lerp(0, 0.5f, part));
      }
    } else if (input->IsTouch(0, HAS_ENDED)) {
      Vec2 at = input->GetTouchPosition(0, AT_END);
      if (fits) {
        Leave();
        systems->towers->SortTowers();
        CBaseTower *t = tower;
        if (t->isAircraft) {
          CAircraft *aircraft = static_cast<CAircraft *>(t);
          aircraft->Redeploy(target, at);
          SOpponentRedeploy event;
          event.aircraftId = aircraft->towerId;
          event.towerId = target->towerId;
          event.offset = at - aircraft->base->GetPosition();
          Send(&event, connection);
        }
      } else {
        dragging = 0;
      }
    }
  }
}

void CInGameTowerSelectionScreen::OnPause() {
  CBaseScreen::OnPause();
  Cancel();
}

void CInGameTowerSelectionScreen::OnBack() { Cancel(); }

void CInGameTowerSelectionScreen::On(CRoundEndedEvent *event, bool *stop) {
  if (systems->mode->unknown80 != 1 && systems->mode->map != 5) Cancel();
}

void CInGameTowerSelectionScreen::On(CLostGameEvent *event, bool *stop) { Cancel(); }

void CInGameTowerSelectionScreen::On(CTowerRemovedEvent *event, bool *stop) {
  if (event->tower == target) Cancel();
}
