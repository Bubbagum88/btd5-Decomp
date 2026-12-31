// Overclock: the player picks a tower, then the subtasks are fired there.
// MATCH 0xa3bad0 _ZN19COverclockTowerTaskC2Ev
// MATCH 0xa3bb10 _ZN19COverclockTowerTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3bc7c _ZN19COverclockTowerTask6UpdateERKf
// MATCH 0xa3bdfc _ZN19COverclockTowerTaskD0Ev
// MATCH 0xa3be20 _ZNK19COverclockTowerTask5CloneEv
// MATCH 0xa3be88 _ZN22STowerTargetScreenDataD0Ev
// MATCH 0x4fb72c _GLOBAL__sub_I_OverclockTowerTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/link_names.h"
#include "constants/building_kinds.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "weapon_task.h"
#include "game_screen.h"

COverclockTowerTask::COverclockTowerTask() : screen(0), picked(false), at(0, 0) {}

void COverclockTowerTask::Fire(CBloon *bloon, CVec2 from, CVec2 direction) {
  screen = dynamic_cast<CGameScreen *>(systems->screens->Find("GameScreen"));
  CBaseScreen *target = CreateScreen("TowerTargetScreen", GameSettings::Get()->unknown40, systems);
  if (!picked) {
    STowerTargetScreenData data(tower, this);
    screen->Open(target, &data, 0, -1);
  }
}

void COverclockTowerTask::Update(const float &dt) {
  if (picked) {
    std::string unused;  // something with a destructor is there
    if (tower->side == screen->packet.side) tower->GetPosition();
    CWeaponFactory *weapons = systems->weapons;
    std::vector<CWeaponTask *> children;
    weapons->GetChildren(this, children, 0);
    for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
      CWeaponTask *child = *i;
      SetUp(child);
      systems->tasks->Add(child);
      child->Fire(0, at, CVec2(0, 0));
    }
    Finish();
  }
}

CWeaponTask *COverclockTowerTask::Clone() const { return new COverclockTowerTask(*this); }
