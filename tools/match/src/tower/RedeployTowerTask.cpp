// Lets the player pick another place for the tower.
// MATCH 0x57e06c _GLOBAL__sub_I_RedeployTowerTask.cpp
// MATCH 0x57e6f8 _ZN18CRedeployTowerTaskC2EP14CWeaponFactory
// MATCH 0x57e718 _ZN18CRedeployTowerTask4FireEP6CBloon4Vec2S2_
// MATCH 0x57e82c _ZN18CRedeployTowerTask6UpdateERKf
// MATCH 0x57e838 _ZN18CRedeployTowerTaskD0Ev
// MATCH 0x57e850 _ZNK18CRedeployTowerTask5CloneEv
// MATCH 0x57e8a0 _ZN25SInGameTowerSelectionDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "weapon_task.h"
#include "game_screen.h"

CRedeployTowerTask::CRedeployTowerTask(CWeaponFactory *f) : CWeaponTask(f) {}

void CRedeployTowerTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CBaseScreen *game = systems->screens->Find("GameScreen");
  CBaseScreen *screen = CreateScreen("InGameTowerSelectionScreen", GameSettings::Get()->unknown40, systems);
  game->Open(screen, SInGameTowerSelectionData(tower, weapon), -1, 0);
}

void CRedeployTowerTask::Update(const float &dt) { Finish(); }

CWeaponTask *CRedeployTowerTask::Clone() const { return new CRedeployTowerTask(*this); }
