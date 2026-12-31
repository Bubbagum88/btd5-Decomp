// The player holds a new tower: it follows the finger or the mouse, is placed if it fits and can be paid, or thrown away.
// MATCH 0x5ecd5c _GLOBAL__sub_I_TowerPlacementScreen.cpp
// MATCH 0x5ed464 _ZN21CTowerPlacementScreenC2EP19CGameSystemPointers
// MATCH 0x5ed60c _ZN21CTowerPlacementScreen4InitEP11IScreenData
// MATCH 0x5ee120 _ZN21CTowerPlacementScreen10AddBlockedERK9FloatRect
// MATCH 0x5ee228 _ZN21CTowerPlacementScreen6FollowEb
// MATCH 0x5ee3d8 _ZN21CTowerPlacementScreen4ShowEv
// MATCH 0x5ee480 _ZN21CTowerPlacementScreen5PlaceEP10CBaseTowerb
// MATCH 0x5eeba0 _ZN21CTowerPlacementScreen6UninitEv
// MATCH 0x5eec60 _ZN21CTowerPlacementScreen4DrawEv
// MATCH 0x5eee00 _ZN21CTowerPlacementScreen11UpdateInputERKf
// MATCH 0x5ef354 _ZN21CTowerPlacementScreen6CancelEv
// MATCH 0x5ef5b0 _ZN21CTowerPlacementScreen4DragEb
// MATCH 0x5ef818 _ZN21CTowerPlacementScreen13TryPlaceTowerEbP16CMapMaskModifier
// MATCH 0x5efe38 _ZN21CTowerPlacementScreen6OnBackEv
// MATCH 0x5efe4c _ZN21CTowerPlacementScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5eff4c _ZThn392_N21CTowerPlacementScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x5eff54 _ZN21CTowerPlacementScreen7OnPauseEv
// MATCH 0x5eff6c _ZN21CTowerPlacementScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5effa0 _ZThn504_N21CTowerPlacementScreen2OnEP16CRoundEndedEventPb
// MATCH 0x5effd8 _ZN21CTowerPlacementScreen2OnEP14CLostGameEventPb
// MATCH 0x5effec _ZThn520_N21CTowerPlacementScreen2OnEP14CLostGameEventPb
// MATCH 0x5f0004 _ZN21CTowerPlacementScreenD2Ev
// MATCH 0x5f0138 _ZN21CTowerPlacementScreenD0Ev
// MATCH 0x5f0150 _ZThn392_N21CTowerPlacementScreenD1Ev
// MATCH 0x5f0158 _ZThn392_N21CTowerPlacementScreenD0Ev
// MATCH 0x5f0174 _ZThn504_N21CTowerPlacementScreenD1Ev
// MATCH 0x5f017c _ZThn504_N21CTowerPlacementScreenD0Ev
// MATCH 0x5f0198 _ZThn520_N21CTowerPlacementScreenD1Ev
// MATCH 0x5f01a0 _ZThn520_N21CTowerPlacementScreenD0Ev
// MATCH 0x5f01bc _ZN19CTowerPlacementDoneD0Ev
// MATCH 0x5f01c0 _ZN17SManualTargetDataD0Ev
// MATCH 0x5a1d88 _ZN9CObserverI14CLostGameEventED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/effect_names.h"
#include <time.h>
#include "tower_placement_screen.h"
#include "coloured_quad.h"
#include "game_screen.h"
#include "network_events.h"
#include "text_object.h"

CTowerPlacementScreen::CTowerPlacementScreen(CGameSystemPointers *s)
    : CBloonsBaseScreen("TowerPlacementScreen", s), screen(0), tower(0), map(0), trash(0), letGo(false), touched(true),
      placesAtOnce(false), wasInside(false) {
  flags |= STOPS_INPUT;
  twoButtons = s->profile->GetInputMode() == 1;
}

void CTowerPlacementScreen::Init(IScreenData *data) {
  CBaseScreen::Init(data);
  CObserver<CRoundEndedEvent>::Observe(systems->events);
  CObserver<CLostGameEvent>::Observe(systems->events);
  StartUsingAsset(CAssetBag::TEXTURE, "InGame");
  STowerPlacementData *d = static_cast<STowerPlacementData *>(data);
  Vec2 at = d->at;
  placesAtOnce = d->placesAtOnce;
  unknown290 = d->unknown29;
  if (d->tower == "RoadSpikes" || d->tower == "ExplodingPineapple" || d->tower == "BloonberryBush" ||
      d->tower == "BloonberryBushPro") {
    twoButtons = false;
  }
  screen = static_cast<CGameScreen *>(screens->Find("GameScreen"));
  map = screen->map;
  FloatRect bounds = map->GetBounds();
  float right = bounds.right;
  if (right > CScreen::Instance()->width) right = CScreen::Instance()->width;
  if (screen->coop) {
    float middle = (bounds.left + bounds.right) * 0.5f;
    if (screen->side == 0) {
      AddBlocked(FloatRect(middle, bounds.right, bounds.top, bounds.bottom));
    } else {
      AddBlocked(FloatRect(bounds.left, middle, bounds.top, bounds.bottom));
    }
  }
  float left = std::max(bounds.left, 0.0f);
  SSpriteInfo *info = textures->GetSpriteInfoPtr("in_game_hud", "plain_button");
  trash = new CSpriteButton(input, "Trash", Vec2(0, 0), info, false);
  float halfWidth = info->width * 0.5f, halfHeight = info->height * 0.5f;
  trash->MoveTo(Vec2(left + halfWidth + info->width / 10, bounds.bottom - halfHeight - info->height / 10));
  trash->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  CSprite *sprite = new CSprite(0, 0, textures->GetSpriteInfoPtr("in_game_hud", "drag_lock_no"), false);
  trash->AddChild(sprite);

  info = textures->GetSpriteInfoPtr("in_game_hud", "plain_button");
  confirm = new CSpriteButton(input, "Trash", Vec2(0, 0), info, true);
  confirm->SetAnchors(1, 4);
  confirm->MoveTo(Vec2(left + info->width / 10, bounds.bottom - info->height / 10));
  confirm->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  sprite = new CSprite(confirm->halfSize.x, -confirm->halfSize.y, textures->GetSpriteInfoPtr("in_game_hud", "drag_lock_yes"), false);
  confirm->AddChild(sprite);

  info = textures->GetSpriteInfoPtr("in_game_hud", "plain_button");
  cancel = new CSpriteButton(input, "Trash", Vec2(0, 0), info, true);
  cancel->SetAnchors(1, 4);
  cancel->MoveTo(Vec2(left + info->width / 10 + confirm->GetScaledWidth(), bounds.bottom - info->height / 10));
  cancel->AddDelegate(SButtonDelegate(0xf, SButtonEvent::CLICKED, this));
  sprite = new CSprite(cancel->halfSize.x, -cancel->halfSize.y, textures->GetSpriteInfoPtr("in_game_hud", "drag_lock_no"), false);
  cancel->AddChild(sprite);

  CTowerFactory *factory = systems->towerFactory;
  file = d->tower;
  file += ".tower";
  tower = factory->Make(file, systems->mode->side);
  systems->towers->AddPassive(tower);
  tower->ShowRange(true);
  tower->MoveTo(at);
  tower->MoveMade(at);
  tower->TurnMade(90);
  otherSide = screen->otherSide;
  otherSideText = screen->otherSideText;
  blink = 0;
  if (systems->profile->GetInputMode() == 2) {
    tower->MoveTo(input->GetTouchPosition(0, AT_HOVER));
    CMapMaskModifier *on = 0;
    Follow(Fits(on));
  }
}

void CTowerPlacementScreen::AddBlocked(const FloatRect &r) { blocked.push_back(r); }

void CTowerPlacementScreen::Follow(bool fits) {
  Vec2 at = input->GetTouchPosition(0, AT_HOVER);
  tower->MoveTo(at);
  tower->MoveMade(tower->GetPosition());
  tower->TurnMade(90);
  switch (tower->targetMode) {
  case CBaseTower::AIMS_RIGHT: tower->SetAim(tower->GetPosition() + Vec2(1, 0)); break;
  case CBaseTower::AIMS_UP: tower->SetAim(tower->GetPosition() - Vec2(0, 1)); break;
  }
  if (!fits) {
    tower->SetRangeColour(CColour(255, 0, 0, 64));
  } else {
    tower->SetRangeColour(CColour(0, 0, 0, 64));
  }
  lastTouch = at;
  systems->events->Send(new CTowerMovedEvent(tower, false, -9999));
}

void CTowerPlacementScreen::Show() {
  CBaseScreen::Show();
  if (!placesAtOnce) return;
  CBaseTower *t = tower;
  if (screen->kind == CGameScreen::SANDBOX) {
    t->worth = screen->rules->GetTowerPrice(t, systems->towerFactory->GetInfoByType(t->type));
  } else if (!screen->data->TakeFreeTower(t->type)) {
    systems->profile->TakeFreeTower(t->type);
  }
  Place(tower, false);
  Close(this);
}

void CTowerPlacementScreen::Place(CBaseTower *t, bool unknown) {
  t->SetRangeColour(CColour(0, 0, 0, 64));
  if (screen->coop) {
    t->ShowRange(false);
    float until = screen->side == 0 ? screen->GetBuildTime() : -1.0;
    systems->towers->Build(t, until);
    SOpponentBuiltATower m;
    m.type = t->type;
    FloatRect b = systems->map->GetBounds();
    m.offset = t->GetPosition() - Vec2(b.left + b.right, b.top + b.bottom) * 0.5f;
    m.towerId = t->towerId;
    m.until = until;
    int seed = clock();
    t->SetSeed(seed);
    m.seed = seed;
    for (unsigned i = 0; i < t->made.size(); i++) {
      t->made[i]->SetSeed(seed);
      m.made.push_back(t->made[i]->towerId);
      systems->aircraft->Build(t->made[i], -1);
    }
    Send(&m, systems->connection);
  } else {
    systems->towers->Add(t);
    t->SetSeed(rand());
    if (!t->made.empty()) systems->aircraft->AddMade();
  }
  systems->towers->ClearPassive();
  systems->towers->HideRanges();
  systems->towers->PlayPlaceSound();
  systems->aircraft->ClearPassive();
  systems->towers->SortTowers();
  if (t->noUpgrades) systems->towers->AddTowerXP(t->type, 1);
  if (t->type == 0x4000) systems->events->Send(new CTipPopupEvent(0x200));
  if (t->type == 0x40000) systems->events->Send(new CTipPopupEvent(0x400));
  std::string name = systems->towerFactory->Name(0, t->type) + ".tower";
  STowerInfo *info = systems->towerFactory->Load(name);
  if (info->tower->noUpgrades) {
    CEventManager *events = systems->events;
    events->Send(new CTipPopupEvent(0x80));
  }
  for (unsigned i = 0; i < t->weapons.size(); i++) {
    CWeaponSlot *slot = t->weapons[i];
    if (slot && slot->GetWeapon() && slot->GetWeapon()->manual) {
      bool active = t->GetModifiers().IsWeaponActive(bool(slot->enabled), i, slot);
      if (active && t->type != 0x400000000 && t->type != 0x800000000)
        systems->events->Send(new CTipPopupEvent(0x100));
    }
  }
  t->PlaceMade();
  if (screen) screen->OnTowerPlaced(t);
}

void CTowerPlacementScreen::Uninit() {
  CBaseScreen::Uninit();
  otherSide->SetAlpha(0.0f, CColouredQuad::ALL);
  otherSideText->SetAlpha(0);
  trash->DeleteChildren();
  if (trash) {
    delete trash;
    trash = 0;
  }
  confirm->DeleteChildren();
  if (confirm) {
    delete confirm;
    confirm = 0;
  }
  cancel->DeleteChildren();
  if (cancel) {
    delete cancel;
    cancel = 0;
  }
  input->Reset();
}

void CTowerPlacementScreen::Draw() {
  if (twoButtons) {
    confirm->Draw(true);
    cancel->Draw(true);
  } else if (HasTrash()) {
    trash->Draw(true);
  }
  tower->DrawSprite();
  std::vector<CAircraft *> made = tower->made;
  for (std::vector<CAircraft *>::iterator i = made.begin(); i != made.end(); ++i) (*i)->DrawAll();
}

void CTowerPlacementScreen::UpdateInput(const float &dt) {
  if (twoButtons) {
    confirm->Update(dt);
    cancel->Update(dt);
    confirm->UpdateTouches(dt);
    cancel->UpdateTouches(dt);
  } else if (HasTrash()) {
    trash->Update(dt);
    trash->UpdateTouches(dt);
  }
  if (!tower) return;
  if (otherSide && screen->coop) {
    float x = tower->GetPosition().x;
    float left = otherSide->GetTopLeft().x;
    float right = otherSide->GetBottomRight().x;
    blink += x >= left && x <= right ? dt : -dt;
    blink = Clamp((double)blink, 0, 0.5);
    float part = Clamp((double)(blink * 2), 0, 1);
    otherSide->SetAlpha(Lerp(0, 0.5f, part), CColouredQuad::ALL);
    otherSideText->SetAlpha(Lerp(0, 0.5f, part));
  }
  int mode = systems->profile->GetInputMode();
  if (!touched && !input->IsTouch(0, IS_DOWN) && mode != 2) return;
  CMapMaskModifier *on = 0;
  bool fits = Fits(on);
  if (mode == 2 && input->IsTouch(0, IS_UP)) {
    Follow(fits);
    Vec2 at = tower->GetPosition();
    bool outside = map->IsOutside(at, 1);
    if (outside && wasInside) Cancel();
    if (!outside) wasInside = true;
  } else if (input->IsTouch(0, IS_DOWN)) {
    if (letGo) {
      float near = 35;
      if (IsInCircle(input->GetTouchPosition(0, AT_MOVE), near, tower->GetPosition())) letGo = false;
    }
    Drag(fits);
    Vec2 at = tower->GetPosition();
    bool outside = map->IsOutside(at, 1);
    if (outside && wasInside) Cancel();
    if (!outside) wasInside = true;
    touched = true;
  } else if (twoButtons) {
    letGo = true;
  } else {
    Vec2 at = tower->GetPosition();
    if (map->IsOutside(at, 1) && !wasInside) {
      Cancel();
    } else {
      TryPlaceTower(fits, on);
    }
  }
  if (HasTrash()) {
    if (trash->HitTest(tower->GetPosition(), 1)) Cancel();
  }
}

void CTowerPlacementScreen::Cancel() {
  if (tower && state == ACTIVE) {
    touched = false;
    systems->towers->ClearPassive();
    systems->towers->HideRanges();
    systems->aircraft->ClearPassive();
    systems->events->Send(new CTowerRemovedEvent(tower));
    systems->events->Send(new CTowerPlacementDone(tower, false, false));
    {
    std::vector<CAircraft *> made = tower->made;
    std::vector<CAircraft *>::iterator i;
    for (i = made.begin(); i != made.end(); ++i) (*i)->SetBase(0);
    if (tower) {
      delete tower;
      tower = 0;
    }
    for (i = made.begin(); i != made.end();) {
      if (*i) delete *i;
      i = made.erase(i);
    }
    }
    Close(this);
    input->Reset();
  }
}

void CTowerPlacementScreen::Drag(bool fits) {
  bool begins = input->IsTouch(0, IS_NEW);
  if (!begins && letGo) tower->MoveTo(tower->GetPosition() + (input->GetTouchPosition(0, AT_MOVE) - lastTouch) * 0.25f);
  if (!letGo) tower->MoveTo(input->GetTouchPosition(0, AT_MOVE));
  if (!letGo || !begins) {
    tower->MoveMade(tower->GetPosition());
    tower->TurnMade(90);
    switch (tower->targetMode) {
    case CBaseTower::AIMS_RIGHT: tower->SetAim(tower->GetPosition() + Vec2(1, 0)); break;
    case CBaseTower::AIMS_UP: tower->SetAim(tower->GetPosition() - Vec2(0, 1)); break;
    }
  }
  if (!fits) {
    tower->SetRangeColour(CColour(255, 0, 0, 64));
  } else {
    tower->SetRangeColour(CColour(0, 0, 0, 64));
  }
  lastTouch = input->GetTouchPosition(0, AT_MOVE);
  systems->events->Send(new CTowerMovedEvent(tower, false, -9999));
}

void CTowerPlacementScreen::TryPlaceTower(bool fits, CMapMaskModifier *const on) {
  if (screen->coop) {
    float middle = (map->bounds.left + map->bounds.right) * 0.5f;
    if ((screen->side == 0 && tower->GetX() > middle) || (screen->side != 0 && tower->GetX() <= middle)) {
      letGo = true;
      return;
    }
  }
  if (!tower->onTrack && !fits) {
    letGo = true;
    return;
  }
  if (!fits) {
    Vec2 at = tower->GetPosition();
    CPath *path = 0;
    float distance;
    if (systems->paths->FindClosest(at, path, distance, FLT_MAX, true)) {
      at = path->GetPosition(distance).position;
    } else {
      NKAssertReporter::Instance().Report("Game/Screens/Generic/Game/TowerPlacementScreen.cpp",
                                          "void CTowerPlacementScreen::TryPlaceTower(bool, CMapMaskModifier *const)", 0x374,
                                          "Path not found for placing road spikes");
    }
    tower->MoveTo(at);
  }
  CBaseTower *t = tower;
  CGameData *data = screen->data;
  if (on) on->towers.push_back(t);
  Vec2 at = t->GetPosition();
  bool placed;
  if (screen->kind == CGameScreen::SANDBOX) {
    t->worth = screen->rules->GetTowerPrice(t, systems->towerFactory->GetInfoByType(t->type));
    placed = true;
  } else if (screen->data->TakeFreeTower(t->type) || systems->profile->TakeFreeTower(t->type)) {
    placed = true;
  } else {
    CTowerFactory *factory = systems->towerFactory;
    unsigned price = screen->rules->GetTowerPrice(t, factory->GetInfoByType(t->type));
    if (systems->profile->freeTowers) {
      placed = true;
    } else if (price <= screen->data->cash) {
      t->worth = price;
      screen->data->SpendCash(price);
      placed = true;
    } else {
      tower->MoveTo(Vec2(-1000, -1000));
      placed = false;
    }
  }
  if (placed) Place(t, false);
  bool again = false;
  bool more = t->canStack || (systems->profile->GetInputMode() == 2 && input->IsSpecialKey(0x100, IS_HELD));
  if (placed && more) {
    CTowerFactory *factory = systems->towerFactory;
    unsigned price = screen->rules->GetTowerPrice(t, factory->GetInfoByType(t->type));
    int free = screen->data->CountFreeTowers(t->type) + systems->profile->CountFreeTowers((unsigned long)t->type);
    if (free != 0 || screen->kind == CGameScreen::SANDBOX || (price != 0 && price <= data->cash)) {
      tower = systems->towerFactory->Make(file, systems->mode->side);
      tower->ShowRange(true);
      tower->MoveTo(at);
      tower->MoveMade(at);
      tower->TurnMade(90);
      touched = false;
      letGo = false;
      again = true;
    }
  }
  if (t->targetMode == CBaseTower::AIMS_UP) {
    SManualTargetData target(t, unknown290);
    screen->Add(CreateScreen("ManualTargetScreen", CScreen::Instance()->device, systems), &target, -1, 0);
  }
  systems->events->Send(new CTowerPlacementDone(t, placed, again));
  if (again) {
    if (tower) {
      systems->towers->AddPassive(tower);
      tower->ShowRange(true);
      if (tower->canStack) tower->MoveTo(Vec2(-1000, -1000));
    }
  } else {
    Close(this);
  }
}

void CTowerPlacementScreen::OnBack() {
  if (state == ACTIVE) Cancel();
}

void CTowerPlacementScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (button == trash || button == cancel) {
    Cancel();
  } else if (button == confirm) {
    CMapMaskModifier *on = 0;
    bool fits = Fits(on);
    TryPlaceTower(fits, on);
  }
}

void CTowerPlacementScreen::OnPause() {
  CBaseScreen::OnPause();
  Cancel();
}

void CTowerPlacementScreen::On(CRoundEndedEvent *event, bool *stop) {
  if (state == ACTIVE && systems->mode->unknown80 != 1 && systems->mode->map != 5) Cancel();
}

void CTowerPlacementScreen::On(CLostGameEvent *event, bool *stop) {
  if (state == ACTIVE) Cancel();
}

CTowerPlacementScreen::~CTowerPlacementScreen() {}
