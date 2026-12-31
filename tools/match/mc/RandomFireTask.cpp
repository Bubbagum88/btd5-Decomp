// Fires at a random place around a point: at the track, where a tower fits, or anywhere.
// MATCH 0xa3e8fc _ZN15CRandomFireTaskC2Ev
// MATCH 0xa3e958 _ZN15CRandomFireTask12RandomOffsetEf
// NEAR  0xa3eb80 _ZN15CRandomFireTask5ShootEv
// MATCH 0xa3ea8c _ZN15CRandomFireTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa3f0c4 _ZN15CRandomFireTask6UpdateERKf
// MATCH 0xa3f13c _ZN15CRandomFireTaskD0Ev
// MATCH 0xa3f160 _ZNK15CRandomFireTask5CloneEv
// MATCH 0xa3f1e0 _ZN15CRandomFireTask9GetTargetEv
// MATCH 0x508534 _GLOBAL__sub_I_RandomFireTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/effect_names.h"
#include "constants/link_error.h"
#include "constants/territory_colours.h"
#include "constants/terrain_names.h"
#include "constants/link_names.h"
#include "constants/building_kinds.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "path_manager.h"
#include "track_screen.h"
#include "tower_manager.h"

CRandomFireTask::CRandomFireTask()
    : target(0), onTrack(false), forTower(false), exact(false), towerType(0), startsThere(false), radius(10), least(0),
      minDelay(0), maxDelay(0), delay(0) {}

CWeaponTask *CRandomFireTask::Clone() const { return new CRandomFireTask(*this); }

CVec2 CRandomFireTask::RandomOffset(float most) {
  float angle = Lerp(0, 359, random() / (float)RAND_MAX);
  if (!exact) {
    unsigned r = random();
    most = r % (int)most;
  }
  CVec2 offset(most + least, 0);
  offset.SetAngle(angle * 3.1415927f / 180);
  return offset;
}

void CRandomFireTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  random.seed(tower->NextRandom());
  delay = Lerp(minDelay, maxDelay, random() / (float)RAND_MAX);
  target = bloon;
  if (exact && onTrack) exact = false;
  if (delay <= 0) {
    from = at;
    Shoot();
  }
}

// With `forTower` the tries after the first use the first place again, so they don't help: `to`
// never gets the new offset.
void CRandomFireTask::Shoot() {
  CVec2 at = from;
  CPathManager *paths = systems->paths;
  float most = radius - 15;
  CVec2 offset = RandomOffset(most);
  if (onTrack) {
    CPath *path = 0;
    float distance;
    CVec2 to = at + offset;
    bool found = paths->FindClosest(to, path, distance, 15, true);
    unsigned tries = 0;
    while (!found && tries <= 100) {
      offset = RandomOffset(most);
      to = at + offset;
      found = paths->FindClosest(to, path, distance, 15, true);
      ++tries;
    }
    if (path) {
      CVec2 p = path->GetPosition(distance).position;
      offset = p - at;
      tower->SetTrackPlace(p);
    } else {
      CVec2 last = tower->trackPlace;
      if (last.x != -1) {
        float x = rand() % 10 - 5;
        float y = rand() % 10 - 5;
        offset = CVec2(last.x + x, last.y + y);
      }
    }
  } else if (forTower) {
    TrackBounds bounds = systems->track->GetBounds(int(tower->side));
    CTowerFactory *factory = systems->towerTypes;
    CMap *map = systems->map;
    factory->side = tower->side;
    CBaseTower *t = factory->Make(factory->Name(0, towerType) + ".tower");
    CVec2 to = at + offset;
    to.x = Clamp(to.x, bounds.left, bounds.right);
    to.y = Clamp(to.y, bounds.top, bounds.bottom);
    float x = to.x, y = to.y;
    t->MoveTo(CVec2(x, y));
    bool fits = map->Fits(t, 0);
    int tries = 30;
    while (!fits && tries--) {
      RandomOffset(most);
      x = Clamp(to.x, bounds.left, bounds.right);
      y = Clamp(to.y, bounds.top, bounds.bottom);
      t->MoveTo(CVec2(x, y));
      fits = map->Fits(t, 0);
    }
    offset.y = y - at.y;
    offset.x = x - at.x;
    delete t;
  }
  CWeaponFactory *weapons = systems->weapons;
  std::vector<CWeaponTask *> tasks;
  weapons->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(), end = tasks.end(); i != end; ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    if (startsThere) t->Fire(target, at + offset, CVec2(0, 0));
    else t->Fire(target, at, offset);
  }
  Finish();
}

void CRandomFireTask::Update(const float &dt) {
  if (done) return;
  if (delay > 0) {
    delay -= dt;
    if (delay <= 0 && tower) from = tower->GetPosition();
  } else {
    Shoot();
  }
}

CBloon **CRandomFireTask::GetTarget() { return &target; }
