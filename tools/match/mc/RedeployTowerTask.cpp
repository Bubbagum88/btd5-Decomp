// Lets the player pick another place for the tower.
// MATCH 0xa3f758 _ZN18CRedeployTowerTaskC2Ev
// MATCH 0xa3f788 _ZN18CRedeployTowerTask4FireEP6CBloon4Vec2S2_
// MATCH 0xa3f8e4 _ZN18CRedeployTowerTask6UpdateERKf
// MATCH 0xa3f8f0 _ZN18CRedeployTowerTaskD0Ev
// MATCH 0xa3f914 _ZNK18CRedeployTowerTask5CloneEv
// MATCH 0xa3f96c _ZN25SInGameTowerSelectionDataD0Ev
#include "weapon_task.h"
#include "game_screen.h"

CRedeployTowerTask::CRedeployTowerTask() {}

void CRedeployTowerTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CBaseScreen *game = systems->screens->Find("GameScreen");
  CBaseScreen *screen = CreateScreen("InGameTowerSelectionScreen", GameSettings::Get()->unknown40, systems);
  game->Open(screen, SInGameTowerSelectionData(tower, weapon), 0, -1);
}

void CRedeployTowerTask::Update(const float &dt) { Finish(); }

CWeaponTask *CRedeployTowerTask::Clone() const { return new CRedeployTowerTask(*this); }
