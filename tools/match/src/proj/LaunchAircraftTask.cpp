// BTD5
// MATCH 0x361084 _ZN10SGraphNodeD2Ev
// MATCH 0x3610bc _ZN23CBasePositionableObject7HitTestE4Vec2f
// MATCH 0x3610f0 _ZN23CBasePositionableObject6MoveToE4Vec3
// MATCH 0x361100 _ZN23CBasePositionableObject6MoveToE4Vec2
// MATCH 0x36110c _ZN23CBasePositionableObject6MoveToEff
// MATCH 0x361118 _ZN23CBasePositionableObject4SetXEf
// MATCH 0x361120 _ZN23CBasePositionableObject4SetYEf
// MATCH 0x361128 _ZN23CBasePositionableObject4SetZEf
// MATCH 0x361130 _ZN23CBasePositionableObject6MoveByE4Vec3
// MATCH 0x361150 _ZN23CBasePositionableObject6MoveByE4Vec2
// MATCH 0x361164 _ZN23CBasePositionableObject7MoveXByEf
// MATCH 0x361174 _ZN23CBasePositionableObject7MoveYByEf
// MATCH 0x361184 _ZN23CBasePositionableObject7MoveZByEf
// MATCH 0x361194 _ZN23CBasePositionableObject8SetScaleEff
// MATCH 0x3611a0 _ZN23CBasePositionableObject8SetScaleE4Vec2
// MATCH 0x3611ac _ZN23CBasePositionableObject9SetScaleXEf
// MATCH 0x3611b4 _ZN23CBasePositionableObject9SetScaleYEf
// MATCH 0x3611bc _ZN23CBasePositionableObject8SetAngleEf
// MATCH 0x3611c4 _ZN23CBasePositionableObject7SetSizeE4Vec2
// MATCH 0x3611e4 _ZN23CBasePositionableObject8SetWidthEf
// MATCH 0x361200 _ZN23CBasePositionableObject9SetHeightEf
// MATCH 0x36121c _ZN23CBasePositionableObject9SetAnchorEi
// MATCH 0x361224 _ZN23CBasePositionableObject10SetAnchorYEi
// MATCH 0x36122c _ZN23CBasePositionableObject10SetAnchorsEii
// MATCH 0x361234 _ZNK23CBasePositionableObject12GetPosition3Ev
// MATCH 0x361240 _ZNK23CBasePositionableObject11GetPositionEv
// MATCH 0x361248 _ZNK23CBasePositionableObject4GetXEv
// MATCH 0x361250 _ZNK23CBasePositionableObject4GetYEv
// MATCH 0x361258 _ZNK23CBasePositionableObject4GetZEv
// MATCH 0x361260 _ZNK23CBasePositionableObject13GetScaledSizeEv
// MATCH 0x361274 _ZNK23CBasePositionableObject14GetScaledWidthEv
// MATCH 0x361284 _ZNK23CBasePositionableObject15GetScaledHeightEv
// MATCH 0x361294 _ZN23CBasePositionableObject14UpdateVerticesEv
// MATCH 0x361298 _ZN23CBasePositionableObject16OnDeleteChildrenEv
// MATCH 0x5600cc _ZN11CWeaponTask12SetDirectionE4Vec2
// MATCH 0x5600d0 _ZNK11CWeaponTask12GetDirectionEv
// MATCH 0x5600dc _ZN11CWeaponTask7SetTimeEf
// MATCH 0x5600e0 _ZN11CWeaponTask6FinishEv
// MATCH 0x5600ec _ZN11CWeaponTask6ArriveEv
// MATCH 0x5600f0 _ZN11CWeaponTask9GetTargetEv
// MATCH 0x560794 _ZN23CBasePositionableObject6UpdateERKf
// MATCH 0x560824 _ZN11CWeaponTask4DrawEv
// MATCH 0x573b70 _GLOBAL__sub_I_LaunchAircraftTask.cpp
// MATCH 0x5740b4 _ZN19CLaunchAircraftTaskC2EP14CWeaponFactory
// MATCH 0x574108 _ZN19CLaunchAircraftTaskD2Ev
// MATCH 0x574148 _ZN19CLaunchAircraftTaskD0Ev
// MATCH 0x574190 _ZNK19CLaunchAircraftTask5CloneEv
// MATCH 0x5741d4 _ZN19CLaunchAircraftTaskC2ERKS_
// MATCH 0x574310 _ZN19CLaunchAircraftTask4FireEP6CBloon4Vec2S2_
// MATCH 0x574650 _ZN19CLaunchAircraftTask6LaunchEP9CAircraft
// MATCH 0x574a14 _ZN19CLaunchAircraftTask12FireChildrenEP6CBloon4Vec2S2_
// MATCH 0x574b1c _ZN19CLaunchAircraftTask8MakePathER10SGraphNode
// Puts an aircraft (or another tower that this tower makes) on the map.
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "launch_aircraft_task.h"
#include "math_helper.h"

CLaunchAircraftTask::CLaunchAircraftTask(CWeaponFactory *w)
    : CWeaponTask(w), place(0, 0), atPlace(false), path(0), spreads(false), reloads(false), ownPath(false), most(-1),
      homing(false) {}

CWeaponTask *CLaunchAircraftTask::Clone() const { return new CLaunchAircraftTask(*this); }

inline void CLaunchAircraftTask::End() {
  if (reloads) weapon->StartReload();
  Finish();
}

void CLaunchAircraftTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (atPlace) MoveTo(place);
  else MoveTo(at);
  if (most == -1 || (int)tower->made.size() < most) {
    CCrashLog::Get()->Set("Construct Aircraft", type);
    CCrashLog::Get()->Set("From Tower", StringHelper::Format("%llu", tower->type));
    CAircraft *a = static_cast<CAircraft *>(systems->towerTypes->Make(type, tower->side));
    if (tower) random.seed(tower->NextRandom());
    a->seed = random();
    a->random.seed(a->seed);
    if (tower && tower->CanTargetCamo()) a->canTargetCamo = true;
    Launch(a);
    FireChildren(bloon, at, direction);
  }
  End();
}

void CLaunchAircraftTask::Launch(CAircraft *a) {
  if (!a || !tower) return;
  tower->AddMade(a);
  a->SetBase(tower);
  a->SetSystems(systems);
  systems->aircraft->Add(a);
  if (ownPath) {
    SGraphNode p;
    MakePath(p);
    a->FlyAlong(p);
  } else if (homing) {
    a->homing = true;
  } else {
    a->FlyAround(GetPosition());
  }
  a->TakeOff();
  if (!ownPath && !homing) a->SetPath(path, true);
  if (most > 0 && spreads && tower->made.size() > 1) {
    float step = a->GetPathLength() / most;
    unsigned others = tower->made.size() - 1;
    std::vector<float> places;
    places.reserve(others);
    for (unsigned i = 0; i < others; ++i) places.push_back(static_cast<CAircraft *>(tower->made[i])->GetAlong());
    std::sort(places.begin(), places.end());
    unsigned i = 0;
    for (;;) {
      if (i >= places.size() - 1) {
        a->along = step + places.back();
        break;
      }
      if (places[i + 1] - places[i] > step * 1.2f) {
        a->along = step + places[i];
        break;
      }
      ++i;
    }
  }
}

void CLaunchAircraftTask::FireChildren(CBloon *bloon, Vec2 at, Vec2 direction) {
  CWeaponFactory *factory = weapons;
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end(); i != end; ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(bloon, at, direction);
  }
}

void CLaunchAircraftTask::MakePath(SGraphNode &p) {
  CBaseTower *t = tower;
  for (unsigned i = 0; i < points.size(); ++i) {
    Vec2 v;
    v.x = Lerp(points[i].x.x, points[i].x.y, t->NextRandomUnit());
    v.y = Lerp(points[i].y.x, points[i].y.y, t->NextRandomUnit());
    p.points.push_back(v);
  }
}
