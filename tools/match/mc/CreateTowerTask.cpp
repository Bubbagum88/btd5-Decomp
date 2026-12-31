// Sentries and other towers that towers make.
// MATCH 0xa35300 _ZN16CCreateTowerTaskC2Ev
// MATCH 0xa353b8 _ZN16CCreateTowerTaskD2Ev
// MATCH 0xa35428 _ZThn400_N16CCreateTowerTaskD1Ev
// MATCH 0xa3549c _ZN16CCreateTowerTaskD0Ev
// MATCH 0xa35514 _ZThn400_N16CCreateTowerTaskD0Ev
// MATCH 0xa35590 _ZN16CCreateTowerTask4DrawEv
// MATCH 0xa35594 _ZN16CCreateTowerTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa35d8c _ZN16CCreateTowerTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa35dac _ZThn400_N16CCreateTowerTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa35dd0 _ZN16CCreateTowerTask6UpdateERKf
// MATCH 0xa35e68 _ZN16CCreateTowerTask6FireAtERK5CVec2
// MATCH 0xa35fa8 _ZNK16CCreateTowerTask5CloneEv
// MATCH 0x4efb88 _GLOBAL__sub_I_CreateTowerTask.cpp
// MATCH 0x65e228 _ZNSt6__ndk16vectorI5CVec2NS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "game_profile.h"
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/territory_colours.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "weapon_task.h"
#include "tower_manager.h"
#include "track_screen.h"
#include "game_screen.h"

CCreateTowerTask::CCreateTowerTask()
    : towerType(0), made(0), hasDuration(false), duration(0), hasSource(false), copiesUpgrades(false), removesTower(false),
      playerPlaces(false), leftUpgrades(0), rightUpgrades(0), colour(255, 255, 255, 255) {}

CCreateTowerTask::~CCreateTowerTask() {}

void CCreateTowerTask::Draw() {}

void CCreateTowerTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  float x = at.x + direction.x, y = at.y + direction.y;
  BattleSystems *s = systems;
  if (playerPlaces) {
    CGameProfile *mode = s->mode;
    CVec2 to(x, y);
    mode->placed.push_back(to);
    CTowerSelectionScreen *screen;
    if (GameSettings::Get()->unknown40 == 1) {
      screen = dynamic_cast<CTowerSelectionScreen *>(systems->screens->Find("TowerSelectionScreen"));
    } else {
      CGameHudScreen *hud = dynamic_cast<CGameHudScreen *>(systems->screens->Find("GameHudScreen"));
      hud->OpenTowerSelection();
      screen = dynamic_cast<CTowerSelectionScreen *>(systems->screens->Find("TowerSelectionScreen"));
    }
    screen->Place(0x200000, CVec2(x, y), "engineer_icon");
  } else {
    CTowerFactory *factory = s->towerTypes;
    CTowerManager *towers = s->towers;
    factory->side = tower->side;
    made = factory->Make(factory->Name(0, towerType) + ".tower");
    made->SetColour(colour);
    made->MoveTo(CVec2(x, y));
    made->SetShadow(CColour(0, 0, 0, 64));
    made->side = tower->side;
    if (!made->made.empty()) systems->aircraft->AddMade();
    made->PlaceMade();
    if (!made->made.empty()) {
      std::vector<CBaseTower *> &children = made->made;
      for (size_t i = 0; i < children.size(); ++i) {
        CAircraft *a = static_cast<CAircraft *>(children[i]);
        a->MoveTo(made->GetPosition());
        a->SetHome(made->GetPosition());
      }
      made->unknown125 = false;
      made->unknown138 = false;
    }
    if (hasSource) made->SetSource(tower);
    if (copiesUpgrades) {
      CBaseTower *t = tower;
      if (t) {
        for (int i = 0; i < t->GetUpgrades(0); ++i) systems->towers->Upgrade(made, 0, false);
        for (int i = 0; i < t->GetUpgrades(1); ++i) systems->towers->Upgrade(made, 1, false);
      }
    } else if (leftUpgrades || rightUpgrades) {
      for (size_t i = 0; i < leftUpgrades; ++i) systems->towers->Upgrade(made, 0, false);
      for (size_t i = 0; i < rightUpgrades; ++i) systems->towers->Upgrade(made, 1, false);
    }
    made->changed = true;
    if (systems->track->unknown580) made->unknown125 = false;
    if (hasDuration) made->duration = duration;
    Observe(systems->events);
    towers->AddLater(made);
    towers->changed = true;
    CWeaponFactory *weapons = systems->weapons;
    std::vector<CWeaponTask *> tasks;
    weapons->GetChildren(this, tasks, 0);
    for (std::vector<CWeaponTask *>::iterator i = tasks.begin(), end = tasks.end(); i != end; ++i) {
      CWeaponTask *t = *i;
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(bloon, CVec2(x, y), direction);
    }
    if (!hasDuration) Finish();
  }
  if (removesTower) {
    systems->track->ShowSmoke(tower);
    tower->removed = true;
  }
  if (playerPlaces) Finish();
}

void CCreateTowerTask::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  if (event->tower == made) Finish();
}

void CCreateTowerTask::Update(const float &dt) {
  if (!hasDuration) return;
  if (systems->rounds->playing || weapon->runsBetweenRounds) {
    duration -= dt;
    if (duration <= 0) {
      made->removed = true;
      FireAt(made->GetPosition());
      Finish();
    }
  }
}

void CCreateTowerTask::FireAt(const CVec2 &at) {
  CWeaponFactory *weapons = systems->weapons;
  std::vector<CWeaponTask *> tasks;
  weapons->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(0, at, CVec2(1, 0));
  }
}

CWeaponTask *CCreateTowerTask::Clone() const { return new CCreateTowerTask(*this); }
