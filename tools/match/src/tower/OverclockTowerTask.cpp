// Overclock: the player picks a tower, then the subtasks are fired there.
// MATCH 0x576c78 _GLOBAL__sub_I_OverclockTowerTask.cpp
// MATCH 0x577304 _ZN19COverclockTowerTaskC2EP14CWeaponFactory
// MATCH 0x577334 _ZN19COverclockTowerTask4FireEP6CBloon4Vec2S2_
// MATCH 0x577470 _ZN19COverclockTowerTask6UpdateERKf
// MATCH 0x5775e0 _ZN19COverclockTowerTaskD0Ev
// MATCH 0x5775f8 _ZNK19COverclockTowerTask5CloneEv
// MATCH 0x577658 _ZN22STowerTargetScreenDataD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "weapon_task.h"
#include "game_screen.h"

// What the other player is told.
struct SMessage {
  SMessage(int k) : kind(k) {}
  virtual ~SMessage() {}
  virtual void vf2();
  virtual void vf3();
  virtual void vf4() = 0;
  void Send(void *net);               // 0x3b2e48
  int kind;                           // +0x8
};
struct SOpponentOverclock : public SMessage {
  SOpponentOverclock(int t) : SMessage(0x22), tower(t) {}
  virtual void vf4();                 // 0x3b44d8
  int tower;                          // +0xc, its id
  Vec2 offset;                        // +0x10, from it to the picked tower
};

COverclockTowerTask::COverclockTowerTask(CWeaponFactory *f) : CWeaponTask(f), screen(0), picked(false) {
  at = Vec2(0, 0);
}

void COverclockTowerTask::Fire(CBloon *bloon, Vec2 from, Vec2 direction) {
  screen = dynamic_cast<CGameScreen *>(systems->screens->Find("GameScreen"));
  CBaseScreen *target = CreateScreen("TowerTargetScreen", GameSettings::Get()->unknown40, systems);
  if (!picked) {
    STowerTargetScreenData data(tower, this);
    screen->Open(target, data, -1, 0);
  }
}

void COverclockTowerTask::Update(const float &dt) {
  if (picked) {
    if (tower->player == screen->side) {
      SOpponentOverclock m(tower->towerId);
      m.offset = at - tower->GetPosition();
      m.Send(systems->net);
    }
    std::vector<CWeaponTask *> children;
    factory->GetChildren(this, children, 0);
    for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
      CWeaponTask *child = *i;
      SetUp(child);
      systems->tasks->Add(child);
      child->Fire(0, at, Vec2(0, 0));
    }
    Finish();
  }
}

CWeaponTask *COverclockTowerTask::Clone() const { return new COverclockTowerTask(*this); }
