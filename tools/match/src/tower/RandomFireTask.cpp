// Fires at a random place around a point: at the track, where a tower fits, or anywhere.
// MATCH 0x57bd24 _GLOBAL__sub_I_RandomFireTask.cpp
// MATCH 0x57c2f0 _ZN15CRandomFireTaskC2EP14CWeaponFactory
// MATCH 0x57c33c _ZN15CRandomFireTask12RandomOffsetEf
// MATCH 0x57c468 _ZN15CRandomFireTask4FireEP6CBloon4Vec2S2_
// NEAR  0x57c544 _ZN15CRandomFireTask5ShootEv
// MATCH 0x57cadc _ZN15CRandomFireTask6UpdateERKf
// MATCH 0x57cb4c _ZN15CRandomFireTaskD0Ev
// MATCH 0x57cb64 _ZNK15CRandomFireTask5CloneEv
// MATCH 0x57cbd4 _ZN15CRandomFireTask9GetTargetEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "path_manager.h"

#include "tower_manager.h"
#include "game_screen.h"
#include "map.h"

CRandomFireTask::CRandomFireTask(CWeaponFactory *f) : CWeaponTask(f), target(0), onTrack(false), forTower(false), exact(false), towerType(0), startsThere(false), radius(10), least(0),
      minDelay(0), maxDelay(0), delay(0) {}

CWeaponTask *CRandomFireTask::Clone() const { return new CRandomFireTask(*this); }

Vec2 CRandomFireTask::RandomOffset(float most) {
  float angle = Lerp(0, 359, random() / (float)RAND_MAX);
  if (!exact) {
    unsigned r = random();
    most = r % (int)most;
  }
  Vec2 offset(0, most + least);
  offset.SetAngle(angle * 3.1415927f / 180);
  return offset;
}

void CRandomFireTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  random.seed(tower->NextRandom());
  delay = Lerp(minDelay, maxDelay, random() / (float)RAND_MAX);
  target = bloon;
  if (exact && onTrack) exact = false;
  if (delay <= 0) {
    from = at;
    Shoot();
  }
}

void CRandomFireTask::Shoot() {
  CPathManager *paths = systems->paths;
  Vec2 at = from;
  float most = radius - 15;
  Vec2 offset = RandomOffset(most);
  if (onTrack) {
    CPath *path = 0;
    float distance;
    bool found = paths->FindClosest(at + offset, path, distance, 15, true);
    unsigned tries = 0;
    while (!found && tries <= 100) {
      offset = RandomOffset(most);
      found = paths->FindClosest(at + offset, path, distance, 15, true);
      ++tries;
    }
    if (path) {
      offset = path->GetPosition(distance).position - at;
      if (!weapon->manual) tower->SetTrackPlace(offset);
    } else {
      Vec2 last = tower->trackPlace;
      if (last.x != -1) {
        offset = last + Vec2(rand() % 10 - 5, rand() % 10 - 5);
      }
    }
  } else if (forTower) {
    ScreenBounds bounds = systems->screen->GetBounds(int(tower->player));
    CTowerFactory *towerTypes = systems->towerTypes;
    CMap *map = systems->map;
    CBaseTower *t = towerTypes->Make(towerTypes->Name(0, towerType) + ".tower", tower->player);
    Vec2 to = at + offset;
    float x = Clamp((double)to.x, (double)bounds.left, (double)bounds.right);
    float y = Clamp((double)to.y, (double)bounds.top, (double)bounds.bottom);
    t->MoveTo(Vec2(x, y));
    bool fits = map->Fits(t, 0);
    unsigned tries = 30;
    while (!fits && tries-- > 0) {
      offset = RandomOffset(most);
      to = at + offset;
      x = Clamp((double)to.x, (double)bounds.left, (double)bounds.right);
      y = Clamp((double)to.y, (double)bounds.top, (double)bounds.bottom);
      t->MoveTo(Vec2(x, y));
      fits = map->Fits(t, 0);
    }
    offset = Vec2(x, y) - at;
    delete t;
  }
  std::vector<CWeaponTask *> tasks;
  factory->GetChildren(this, tasks, 0);
  std::vector<CWeaponTask *>::iterator i = tasks.begin(), end = tasks.end();
  for (; i != end; ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    if (startsThere) t->Fire(target, at + offset, Vec2(0, 0));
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

