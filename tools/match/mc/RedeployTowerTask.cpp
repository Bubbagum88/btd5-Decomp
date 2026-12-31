// Lets the player pick another place for the tower.
// MATCH 0xa3f758 _ZN18CRedeployTowerTaskC2Ev
// MATCH 0xa3f788 _ZN18CRedeployTowerTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3f8e4 _ZN18CRedeployTowerTask6UpdateERKf
// MATCH 0xa3f8f0 _ZN18CRedeployTowerTaskD0Ev
// MATCH 0xa3f914 _ZNK18CRedeployTowerTask5CloneEv
// MATCH 0xa3f96c _ZN25SInGameTowerSelectionDataD0Ev
// MATCH 0x50cffc _GLOBAL__sub_I_RedeployTowerTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/pixel_formats.h"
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
#include "game_screen.h"

CRedeployTowerTask::CRedeployTowerTask() {}

void CRedeployTowerTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CBaseScreen *game = systems->screens->Find("GameScreen");
  CBaseScreen *screen = CreateScreen("InGameTowerSelectionScreen", GameSettings::Get()->unknown40, systems);
  SInGameTowerSelectionData data(tower, weapon);
  game->Open(screen, &data, 0, -1);
}

void CRedeployTowerTask::Update(const float &dt) { Finish(); }

CWeaponTask *CRedeployTowerTask::Clone() const { return new CRedeployTowerTask(*this); }
