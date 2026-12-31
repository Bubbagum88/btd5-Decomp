// The screen on which a player puts a new tower.
// MATCH 0xaffea8 _ZN21CTowerPlacementScreenC2EP13BattleSystems
// MATCH 0xb01194 _ZN21CTowerPlacementScreen12AddForbiddenERK9FloatRect
// MATCH 0xb011c4 _ZN21CTowerPlacementScreen6FollowEb
// MATCH 0xb01378 _ZN21CTowerPlacementScreen8OnOpenedEv
// MATCH 0xb013d0 _ZN21CTowerPlacementScreen4TakeEP10CBaseTower
// MATCH 0xb024b8 _ZN21CTowerPlacementScreen6UninitEv
// MATCH 0xb02560 _ZN21CTowerPlacementScreen4DrawEv
// NEAR  0xb027a8 _ZN21CTowerPlacementScreen5InputERKf
// NEAR  0xb02d44 _ZN21CTowerPlacementScreen6CancelEv
// MATCH 0xb03068 _ZN21CTowerPlacementScreen4DragEb
// NEAR  0xb032c4 _ZN21CTowerPlacementScreen13TryPlaceTowerEbP16CMapMaskModifier
// MATCH 0xb038e0 _ZN21CTowerPlacementScreen6UpdateERKf
// MATCH 0xb0390c _ZN21CTowerPlacementScreen8OnButtonEP13CSpriteButton
// MATCH 0xb039fc _ZThn392_N21CTowerPlacementScreen8OnButtonEP13CSpriteButton
// MATCH 0xb03a04 _ZN21CTowerPlacementScreen3vf7Ev
// MATCH 0xb04350 _ZN21CTowerPlacementScreen11HandleEventEP22CCloseGameScreensEventRb
// NEAR  0xb04378 _ZThn504_N21CTowerPlacementScreen11HandleEventEP22CCloseGameScreensEventRb
// MATCH 0xb043a4 _ZN21CTowerPlacementScreen11HandleEventEP14CLostGameEventRb
// MATCH 0xb043b8 _ZThn520_N21CTowerPlacementScreen11HandleEventEP14CLostGameEventRb
// MATCH 0xb043d0 _ZN21CTowerPlacementScreen11HandleEventEP13CWonGameEventRb
// MATCH 0xb043e4 _ZThn536_N21CTowerPlacementScreen11HandleEventEP13CWonGameEventRb
// MATCH 0xb043fc _ZN21CTowerPlacementScreen11HandleEventEP14CBeatBossEventRb
// MATCH 0xb04410 _ZThn552_N21CTowerPlacementScreen11HandleEventEP14CBeatBossEventRb
// MATCH 0xb04428 _ZN21CTowerPlacementScreen6CanPayEP10CBaseTower
// MATCH 0xb044d8 _ZN21CTowerPlacementScreen4vf10Ev
// MATCH 0xb044fc _ZN21CTowerPlacementScreenD2Ev
// MATCH 0xb04764 _ZN21CTowerPlacementScreenD0Ev
// MATCH 0xb04788 _ZThn392_N21CTowerPlacementScreenD1Ev
// MATCH 0xb04790 _ZThn392_N21CTowerPlacementScreenD0Ev
// MATCH 0xb047b8 _ZThn504_N21CTowerPlacementScreenD1Ev
// MATCH 0xb047c0 _ZThn504_N21CTowerPlacementScreenD0Ev
// MATCH 0xb047e8 _ZThn520_N21CTowerPlacementScreenD1Ev
// MATCH 0xb047f0 _ZThn520_N21CTowerPlacementScreenD0Ev
// MATCH 0xb04818 _ZThn536_N21CTowerPlacementScreenD1Ev
// MATCH 0xb04820 _ZThn536_N21CTowerPlacementScreenD0Ev
// MATCH 0xb04848 _ZThn552_N21CTowerPlacementScreenD1Ev
// MATCH 0xb04850 _ZThn552_N21CTowerPlacementScreenD0Ev
// MATCH 0xb04878 _ZN9CObserverI14CBeatBossEventE7ReceiveEP6IEventRb
// MATCH 0xb048b4 _ZN9CObserverI14CBeatBossEventE11ManagerGoneEv
// MATCH 0xb048bc _ZN9CObserverI14CBeatBossEventE11HandleEventEPS0_
// MATCH 0xb048c4 _ZN19CTowerPlacementDoneD0Ev
// MATCH 0xb048cc _ZN17SManualTargetDataD0Ev
// MATCH 0xb048d0 _ZN9CObserverI14CBeatBossEventED2Ev
// MATCH 0xb0491c _ZN9CObserverI14CBeatBossEventED0Ev
// MATCH 0xb04974 _ZNSt6__ndk16vectorI9FloatRectNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "tower_placement.h"
#include <float.h>
#include "logger.h"

CTowerPlacementScreen::CTowerPlacementScreen(BattleSystems *s)
    : CBloonsBaseScreen("TowerPlacementScreen", s), game(0), tower(0), at(-1, -1), map(0), trash(0), dragging(false),
      last(0, 0), moved(true), placesAtOnce(false), wasInside(false), opensUpgrades(true) {
  flags |= 8;
  usesButtons = s->profile->GetInputKind() == 1;
}

void CTowerPlacementScreen::AddForbidden(const FloatRect &area) { forbidden.push_back(area); }

void CTowerPlacementScreen::Follow(bool fits) {
  CVec2 p = touch->GetPosition(0, 2);
  tower->MoveTo(p);
  tower->MoveMade(tower->GetPosition());
  tower->TurnMade(90);
  switch (tower->targetMode) {
    case 0x80: tower->SetAim(tower->GetPosition() + CVec2(1, 0)); break;
    case 0x40: tower->SetAim(tower->GetPosition() - CVec2(0, 1));
  }
  if (!fits)
    tower->SetShadow(CColour(0xff, 0, 0, 0x40));
  else
    tower->SetShadow(CColour(0, 0, 0, 0x40));
  last = p;
  systems->events->Send(new CTowerMovedEvent(tower));
}

void CTowerPlacementScreen::OnOpened() {
  CBaseScreen::OnOpened();
  if (placesAtOnce) {
    bool free = Take(tower);
    Place(tower, free);
    Close(this);
  }
}

bool CTowerPlacementScreen::Take(CBaseTower *t) {
  if (game->packet.gameMode == 3) {
    t->worth = game->rules->GetTowerPrice(*(const Tower *)t, *systems->towerTypes->GetDefinition(t->type));
    return true;
  }
  if (game->profile->TakeFreeTower(t->type)) return true;
  systems->mode->pool.Take(t->type);
  return false;
}

void CTowerPlacementScreen::Uninit() {
  CBaseScreen::Uninit();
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
  touch->Reset();
}

void CTowerPlacementScreen::Draw() {
  if (usesButtons) {
    confirm->DrawButton(1);
    cancel->DrawButton(1);
  } else if (HasTrash()) {
    trash->DrawButton(1);
  }
  tower->DrawTower();
  std::vector<CBaseTower *> made = tower->made;
  for (std::vector<CBaseTower *>::iterator it = made.begin(); it != made.end(); ++it) (*it)->DrawTower();
  effects->Draw();
}

void CTowerPlacementScreen::Input(const float &dt) {
  if (usesButtons) {
    confirm->Update(dt);
    cancel->Update(dt);
    confirm->InputButton(dt);
    cancel->InputButton(dt);
  } else if (HasTrash()) {
    trash->Update(dt);
    trash->InputButton(dt);
  }
  if (!tower) return;
  int input = systems->profile->GetInputKind();
  if (!moved && !touch->IsState(0, 2) && input != 2) return;
  CMapMaskModifier *on = 0;
  bool fits = Fits(&on);
  if (input == 2 && touch->IsState(0, 4)) {
    Follow(fits);
    CVec2 p = tower->GetPosition();
    bool outside = map->IsOutside(p, 1);
    if (wasInside && outside) Cancel();
    if (!outside) wasInside = true;
  } else if (touch->IsState(0, 2)) {
    if (dragging) {
      float most = 35;
      if (IsInCircle(touch->GetPosition(0, 1), most, tower->GetPosition())) dragging = false;
    }
    Drag(fits);
    CVec2 p = tower->GetPosition();
    bool outside = map->IsOutside(p, 1);
    if (!outside && tower->type == kRedHotSpikes) outside = IsBetween(p.x, trashArea.left, trashArea.right) && IsBetween(p.y, trashArea.top, trashArea.bottom);
    if (wasInside && outside) Cancel();
    if (!outside) wasInside = true;
    moved = true;
  } else if (usesButtons) {
    dragging = true;
  } else {
    CVec2 p = tower->GetPosition();
    bool outside = map->IsOutside(p, 1);
    if (!outside && tower->type == kRedHotSpikes) outside = IsBetween(p.x, trashArea.left, trashArea.right) && IsBetween(p.y, trashArea.top, trashArea.bottom);
    if (outside && !wasInside)
      Cancel();
    else
      TryPlaceTower(fits, on);
  }
  if (HasTrash() && trash->Contains(tower->GetPosition(), 1)) Cancel();
}

bool CTowerPlacementScreen::Cancel() {
  if (!tower) return false;
  if (at.x >= 0 && at.y >= 0) return false;
  moved = false;
  systems->towers->ClearPassive();
  systems->towers->HideRanges();
  CBaseScreen *upgrades = ((CBaseScreen *)systems->track)->Find("TowerUpgradeScreen");
  if (upgrades) ((CBaseScreen *)systems->screens)->Close(upgrades);
  ((CTowerManager *)systems->aircraft)->ClearPassive();
  systems->events->Send(new CTowerRemovedEvent(tower));
  systems->events->Send(new CTowerPlacementDone(tower, false));
  std::vector<CBaseTower *> made = tower->made;
  std::vector<CBaseTower *>::iterator child = made.begin();
  while (child != made.end()) {
    ((CAircraft *)*child)->SetBase(0);
    ++child;
  }
  delete tower;
  tower = 0;
  for (std::vector<CBaseTower *>::iterator it = made.begin(); it != made.end();) {
    delete *it;
    it = made.erase(it);
  }
  Close(this);
  touch->Reset();
  return true;
}

void CTowerPlacementScreen::Drag(bool fits) {
  bool held = touch->IsState(0, 1);
  if (dragging && !held) tower->MoveTo(tower->GetPosition() + (touch->GetPosition(0, 1) - last) * 0.25f);
  if (!dragging) tower->MoveTo(touch->GetPosition(0, 1));
  if (!dragging || !held) {
    tower->MoveMade(tower->GetPosition());
    tower->TurnMade(90);
    switch (tower->targetMode) {
      case 0x80: tower->SetAim(tower->GetPosition() + CVec2(1, 0)); break;
      case 0x40: tower->SetAim(tower->GetPosition() - CVec2(0, 1));
    }
  }
  if (!fits)
    tower->SetShadow(CColour(0xff, 0, 0, 0x40));
  else
    tower->SetShadow(CColour(0, 0, 0, 0x40));
  last = touch->GetPosition(0, 1);
  systems->events->Send(new CTowerMovedEvent(tower));
}

void CTowerPlacementScreen::TryPlaceTower(bool fits, CMapMaskModifier *const on) {
  switch (tower->type) {
    default:
      if (!fits) {
        dragging = true;
        return;
      }
      break;
    case kRoadSpikes:
    case kExplodingPineapple:
    case kRedHotSpikes:
    case kTrackTower56:
    case kTrackTower57:
      if (!fits) {
        CVec2 p = tower->GetPosition();
        CPath *path = 0;
        float distance;
        if (systems->paths->FindClosest(p, path, distance, FLT_MAX, true))
          p = path->GetPosition(distance).position;
        else
          Logger::Get().Log("Game/Screens/Generic/Game/TowerPlacementScreen.cpp", __PRETTY_FUNCTION__, 0x448,
                            "Path not found for placing road spikes");
        tower->MoveTo(p);
      }
      break;
  }
  CTowerManager *towers = systems->towers;
  CBaseTower *t = tower;
  if (on) on->towers.push_back(t);
  CVec2 p = t->GetPosition();
  int input = systems->profile->GetInputKind();
  bool another = false;
  if (t->canStack || (input == 2 && touch->IsKey(0x100, 8) && tower->made.empty())) {
    CTowerFactory *types = systems->towerTypes;
    if (game->packet.gameMode == 3 || CanPay(t)) {
      types->side = systems->mode->side;
      tower = types->Make(type);
      towers->AddPassive(tower);
      another = true;
      tower->ShowRange(true);
      tower->MoveTo(p);
      moved = false;
      dragging = false;
    }
  }
  bool free = IsFree(t);
  bool limited = IsLimited(t);
  bool left = limited && IsLeft(t);
  if (free || (limited ? left && Buy(t) : Buy(t))) {
    if (limited && left) Take(t);
    Place(t, free);
    if (!another) {
      Close(this);
    } else {
      if (tower) {
        systems->towers->AddPassive(tower);
        tower->ShowRange(true);
        if (tower->type == kRoadSpikes || tower->type == kRedHotSpikes || tower->type == kExplodingPineapple) tower->MoveTo(CVec2(-1000, -1000));
      }
      if (!IsLeft(t)) {
        tower->MoveTo(CVec2(-1000, -1000));
        Close(this);
      }
    }
  } else {
    tower->MoveTo(CVec2(-1000, -1000));
    Close(this);
  }
  if (t->targetMode == 0x40) {
    SManualTargetData data(t);
    data.unknown10 = unknown2e0;
    game->Open(CreateScreen("ManualTargetScreen", GetScreenSize().device, systems), &data, ScreenChange(0), -1);
  }
  systems->events->Send(new CTowerPlacementDone(tower, true));
}

void CTowerPlacementScreen::Update(const float &dt) {
  CBaseScreen::Update(dt);
  effects->Update(dt);
}

void CTowerPlacementScreen::OnButton(CSpriteButton *button) {
  if (button == trash || button == cancel) {
    Cancel();
  } else if (button == confirm) {
    CMapMaskModifier *on = 0;
    bool fits = Fits(&on);
    TryPlaceTower(fits, on);
  }
}

void CTowerPlacementScreen::vf7() {
  CBaseScreen::vf7();
  Cancel();
}

void CTowerPlacementScreen::HandleEvent(CCloseGameScreensEvent *, bool &) {
  if (state == kOpen) {
    if (systems->mode->kind != 1) Cancel();
  }
}
void CTowerPlacementScreen::HandleEvent(CLostGameEvent *, bool &) {
  if (state == kOpen) Cancel();
}
void CTowerPlacementScreen::HandleEvent(CWonGameEvent *, bool &) {
  if (state == kOpen) Cancel();
}
void CTowerPlacementScreen::HandleEvent(CBeatBossEvent *, bool &) {
  if (state == kOpen) Cancel();
}

bool CTowerPlacementScreen::CanPay(CBaseTower *t) {
  CTowerFactory *types = systems->towerTypes;
  if (t->type == kRedHotSpikes) {
    STowerInfo *info = types->GetDefinition(t->type);
    return systems->profile->bloonstones.Get() >= info->cost.Get();
  }
  unsigned price = game->rules->GetTowerPrice(*(const Tower *)t, *types->GetDefinition(t->type));
  return game->profile->money.Get() >= price;
}

void CTowerPlacementScreen::vf10() {
  CBaseScreen::vf10();
  Cancel();
}
