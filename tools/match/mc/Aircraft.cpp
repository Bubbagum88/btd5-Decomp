// Planes and helicopters. CAircraft and SPursuitInfo are in the binary, the names of their members are ours.
// MATCH 0x87598c _ZN9CAircraftC2Ev
// MATCH 0x875a88 _ZN9CAircraftD2Ev
// MATCH 0x875cb0 _ZN12SPursuitInfoD2Ev
// MATCH 0x875d5c _ZThn200_N9CAircraftD1Ev
// MATCH 0x875d64 _ZN9CAircraftD0Ev
// MATCH 0x875d88 _ZThn200_N9CAircraftD0Ev
// MATCH 0x875db0 _ZN9CAircraft7SetBaseEP10CBaseTower
// MATCH 0x875df4 _ZN9CAircraft7TakeOffEv
// MATCH 0x875e3c _ZNK9CAircraft8FindPreyEv
// MATCH 0x875f0c _ZN9CAircraft10MakeCurvesEv
// MATCH 0x8762e8 _ZN9CAircraft9OnRemovedEv
// MATCH 0x876340 _ZN9CAircraft6UpdateERKf
// MATCH 0x87636c _ZN9CAircraft3FlyEf
// MATCH 0x876d1c _ZN9CAircraft9DrawTowerEv
// MATCH 0x876d7c _ZNK9CAircraft13GetPathLengthEv
// MATCH 0x876d90 _ZN9CAircraft8FlyAlongERK10SGraphNode
// MATCH 0x876edc _ZN9CAircraft9FlyAroundE5CVec2
// MATCH 0x876fec _ZN9CAircraft7SetPathEib
// MATCH 0x8770ec _ZN9CAircraft7SetModeEi
// MATCH 0x87712c _ZN9CAircraft9FlyOnPathEf
// MATCH 0x877308 _ZN9CAircraft9FlyToPathEf
// MATCH 0x877768 _ZN9CAircraft9KeepApartEf
// MATCH 0x8778e8 _ZN9CAircraft4TurnEf
// MATCH 0x877b18 _ZN9CAircraft7SendAimER7AimList
// MATCH 0x877bc8 _ZN9CAircraft7SetHomeE5CVec2
// MATCH 0x877bdc _ZNK9CAircraft7GetPopsEv
// MATCH 0x877bf4 _ZN9CAircraft7AddPopsEi
// MATCH 0x877c70 _ZN9CObserverI19CBloonUpgradedEventED2Ev
// MATCH 0x877cbc _ZN9CObserverI19CBloonUpgradedEventED0Ev
// MATCH 0x877d08 _ZN9CObserverI19CBloonUpgradedEventE7ReceiveEP6IEventRb
// MATCH 0x877d5c _ZN9CObserverI18CBloonEscapedEventED2Ev
// MATCH 0x877da8 _ZN9CObserverI18CBloonEscapedEventED0Ev
// MATCH 0x877df4 _ZN9CObserverI18CBloonEscapedEventE7ReceiveEP6IEventRb
// MATCH 0x877e4c _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x65e0c4 _ZNSt6__ndk16vectorIiNS_9allocatorIiEEE21__push_back_slow_pathIiEEvOT_
// MATCH 0x6b6568 _ZNSt6__ndk16vectorIN7AimList3AimENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x699c00 _ZN16CTargetingFilterD0Ev
// MATCH 0x69d28c _ZN6IEvent7CanWaitEv
// MATCH 0x877e48 _ZN16CTowerMovedEventD0Ev
#include "map.h"
#include "math_helper.h"
#include "path.h"
#include "status_effect.h"
#include "tower_manager.h"
#include "weapon_task.h"

CAircraft::CAircraft()
    : mode(0), modeBefore(0), unknown308(false), graph(0), path(0), kind(0), onPath(true), along(0), leaves(false),
      carriedId(0), carrying(false), waiting(false), wait(0), reserved(0), patrolTo(0), top(0), bottom(0), base(0),
      pathScale(0), speed(0), homing(false), leg(0), prey(0), homeChanged(false) {}

CAircraft::~CAircraft() {
  if (base) {
    base->RemoveUser();
    base->RemoveMade(this);
  }
  if (path) {
    delete path;
    path = 0;
  }
  if (graph) {
    delete graph;
    graph = 0;
  }
  if (reserved) {
    delete reserved;
    reserved = 0;
  }
}

void CAircraft::SetBase(CBaseTower *t) {
  if (base) base->RemoveUser();
  base = t;
  if (t) t->AddUser();
}

void CAircraft::TakeOff() {
  Start();
  if (homing) {
    prey = FindPrey();
    if (prey) MakeCurves();
  }
}

CBloon *CAircraft::FindPrey() const {
  switch (base->targetMode) {
  case 1: return systems->bloons->FindFirstOnScreen();
  case 2: return systems->bloons->FindLast(base->GetPosition(), 1000);
  case 4: return systems->bloons->FindClosest(base->GetPosition(), 1000);
  case 8: return systems->bloons->FindStrongestOnScreen();
  }
  return 0;
}

// A loop from the muzzle of its base to the bloon and back.
void CAircraft::MakeCurves() {
  curves.clear();
  CVec2 start, from, to, end;
  start = base->GetMuzzle();
  from = CVec2(base->GetMuzzle().x + 200, base->GetMuzzle().y - 50);
  to = CVec2(prey->GetX() + 200, prey->GetY());
  end = prey->GetPosition();
  curves.push_back(CBezierCurve(start, from, to, end));
  start = prey->GetPosition();
  from = CVec2(prey->GetX() - 200, prey->GetY());
  to = CVec2(base->GetMuzzle().x - 200, base->GetMuzzle().y);
  end = base->GetMuzzle();
  curves.push_back(CBezierCurve(start, from, to, end));
}

void CAircraft::OnRemoved() {
  Finish();
  base->RemoveMade(this);
  if (mode == kCarries && carrying) systems->towers->Find(carriedId)->active = true;
}

void CAircraft::Update(const float &dt) {
  CBaseTower::Update(dt);
  Fly(dt);
}

inline void CAircraft::MoveInside(CVec2 to) {
  const CMap &map = *systems->map;
  MoveTo(map.KeepInside(to));
}

void CAircraft::Fly(float dt) {
  CVec2 to(0, 0);
  switch (mode) {
  case kPath:
    if (homing) {
      along += speed * dt;
      if (leg < curves.size()) {
        float length = curves[leg].GetLength();
        float t = along / length;
        if (t < 1) {
          CVec2 p = curves[leg].GetPoint(t);
          CVec2 d = p - GetPosition();
          MoveTo(p);
          SetAngle(ToDegrees(d.Angle()) + 90);
        } else {
          along -= length;
          ++leg;
        }
      } else {
        prey = FindPrey();
        if (prey) {
          along = 0;
          leg = 0;
          MakeCurves();
        } else {
          removed = true;
        }
      }
    } else if (path) {
      if (onPath) FlyOnPath(dt);
      else FlyToPath(dt);
    } else if (base) {
      MoveTo(base->GetPosition());
      SetAngle(90);
      if (top) top->MoveTo(GetPosition() - CVec2(0, pathScale * 0.5f));
      if (bottom) bottom->MoveTo(GetPosition() + CVec2(0, pathScale * 0.5f));
    }
    break;
  case kHunts: {
    float least = 0.1f, most = 0.5f;
    if (pursuit.target) {
      to = pursuit.target->GetPosition() - GetPosition();
      float k = 1 / Clamp(40 - to.Length(), least, most) * 4.8f;
      to.x += k;
      to.y += k;
    } else {
      CBloonManager *bloons = systems->bloons;
      CBloonTargetingFilter filter;
      filter.Add(1, FilterRule(kFilterHidden, 1, 1));
      if (!CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
      bloons->filter = &filter;
      CBloon *b = systems->bloons->FindStrongestOnScreen();
      bloons->filter = &bloons->noFilter;
      if (b) pursuit.target = b;
    }
    KeepApart(dt);
    break;
  }
  case kCarries:
    if (!waiting) {
      CBaseTower *t = systems->towers->Find(carriedId);
      if (!carrying) {
        if (t) to = t->GetPosition() - GetPosition();
        if (to.LengthSquared() < 400) {
          carrying = true;
          waiting = true;
          wait = 0.3f;
          if (t) {
            if (!t->isRound) reserved = new CAreaMapMaskModifier(carriedTo, CVec2(t->GetWidth(), t->GetHeight()), 1);
            else reserved = new CCircleMapMaskModifier(carriedTo, t->GetRadius(), 1);
            systems->map->AddModifier(reserved);
            t->active = false;
          }
        }
      } else {
        to = carriedTo - GetPosition();
        if (to.LengthSquared() < 400) {
          carrying = false;
          mode = modeBefore;
          if (t) {
            systems->map->RemoveModifier(reserved);
            if (reserved) {
              delete reserved;
              reserved = 0;
            }
            t->MoveTo(carriedTo);
            t->active = true;
            t->ShowRange(false);
            if (!t->made.empty()) {
              size_t n = t->made.size();
              for (unsigned i = 0; i < n; ++i) {
                static_cast<CAircraft *>(t->made[i])->FlyAround(carriedTo);
                static_cast<CAircraft *>(t->made[i])->onPath = false;
              }
            }
          }
          systems->events->Send(new CTowerMovedEvent(t));
        }
      }
    } else {
      wait -= dt;
      if (wait <= 0) waiting = false;
    }
    KeepApart(dt);
    break;
  case kStays:
  case kFollows:
    to = home - GetPosition();
    KeepApart(dt);
    break;
  case kPatrol:
    switch (patrolTo) {
    case 0: to = patrolA - GetPosition(); break;
    case 1: to = patrolB - GetPosition(); break;
    }
    if (to.LengthSquared() < 400) patrolTo = (patrolTo + 1) % 2;
    break;
  }
  if (mode != kPath) {
    float most = mode == kHunts ? modifiers.AircraftSpeed(speed) : speed;
    float v = to.LengthSquared();
    if (!(v < most)) v = most;
    CVec2 way = to.Normalised();
    const CVec2 &at = GetPosition();
    MoveInside(v * (way * dt) + at);
    Turn(dt);
  }
}

void CAircraft::DrawTower() {
  if (!path && !homing) {
    if (top) top->Draw(1);
    if (bottom) bottom->Draw(1);
  }
  CBaseTower::DrawTower();
}

float CAircraft::GetPathLength() const { return path ? path->Length() : 0; }

void CAircraft::FlyAlong(const SGraphNode &line) {
  if (path) {
    delete path;
    path = 0;
  }
  if (graph) {
    delete graph;
    graph = 0;
  }
  graph = new CSparseGraph;
  graph->AddNode(line);
  path = new CPath(graph);
  std::vector<int> nodes;
  nodes.push_back(0);
  path->SetNodes(nodes);
}

void CAircraft::FlyAround(CVec2 at) {
  if (graph) {
    delete graph;
    graph = 0;
  }
  centre = at;
  std::vector<int> nodes;
  nodes.push_back(kind);
  if (path) {
    delete path;
    path = 0;
  }
  path = systems->aircraft->MakePath();
  path->SetNodes(nodes);
}

void CAircraft::SetPath(int k, bool restart) {
  if (graph) {
    delete graph;
    graph = 0;
  }
  kind = k;
  std::vector<int> nodes;
  nodes.push_back(kind);
  if (!path) path = systems->aircraft->MakePath();
  path->SetNodes(nodes);
  onPath = restart;
}

void CAircraft::SetMode(int m) {
  mode = m;
  switch (m) {
  case kCarries: break;
  case kHunts: pursuit.Start(systems->events, this); break;
  default: pursuit.Stop(systems->events); break;
  }
}

// Macros in the original: they work their arguments out twice.
#define AtMost(a, b) ((a) > (b) ? (b) : (a))
#define AtLeast(a, b) ((a) > (b) ? (a) : (b))

inline float WrapNear(const float &v, const float &to) {
  float a = v;
  while (a < to - 3.1415927f) a += 6.2831855f;
  while (a > to + 3.1415927f) a -= 6.2831855f;
  return a;
}

void CAircraft::FlyOnPath(float dt) {
  along += speed / pathScale * dt;
  CPathPosition p = path->GetPosition(along);
  if (along > path->Length()) {
    if (leaves) {
      removed = true;
    } else {
      along -= path->Length();
      p = path->GetPosition(along);
    }
  }
  direction = p.step;
  direction.Normalise();
  MoveTo(p.position * pathScale + centre);
  float a = WrapNear(p.step.Angle(), 0);
  SetAngle(a * 180 / 3.1415927f + 90);
}

static inline void FindOnPath(const CPath *path, CVec2 from, float degrees, CVec2 &at, CVec2 &way) {
  path->FindClosest(from, degrees, 45, at, way);
}

// Turns back to the path until it is close and flies the same way.
void CAircraft::FlyToPath(float dt) {
  float angle = direction.Angle();
  CVec2 at, way;
  float degrees = ToDegrees(angle);
  FindOnPath(path, (GetPosition() - centre) / pathScale, degrees, at, way);
  at = at * pathScale + centre;
  way.Normalise();
  float along_ = WrapNear(way.Angle(), angle);
  CVec2 d = at - GetPosition();
  float there = WrapNear(atan2f(d.y, d.x), angle);
  along_ = WrapNear(along_, there);
  float k = AtLeast(1 - AtMost(d.Length() / 75, 1), 0.6f);
  float to = there + (along_ - there) * k;
  if (to > angle) {
    float next = angle + 0.053333335f;
    angle = next < to ? next : to;
  } else if (to < angle) {
    float next = angle - 0.053333335f;
    angle = next > to ? next : to;
  }
  direction.SetAngle(angle);
  MoveTo(GetPosition() + direction * speed * dt);
  SetAngle(ToDegrees(angle) + 90);
  float off = Abs(angle - to);
  if (d.LengthSquared() < 1.5f && off < 0.05f) {
    onPath = true;
    float unused = 0;
    CVec2 step;
    path->FindClosest((at - centre) / pathScale, unused, along, step, false);
  }
}

void CAircraft::KeepApart(float dt) {
  const std::vector<CBaseTower *> &all = systems->aircraft->objects;
  if (all.size() < 2) return;
  CVec2 sum(0, 0);
  unsigned count = 0;
  for (std::vector<CBaseTower *>::const_iterator i = all.begin(), end = all.end(); i != end; ++i) {
    CBaseTower *t = *i;
    if (t == this) continue;
    CVec2 d = GetPosition() - t->GetPosition();
    if (d.LengthSquared() < 7000) {
      sum += d.Normalised() * 100 / d.Length();
      ++count;
    }
  }
  if (count) {
    sum.x /= count;
    sum.y /= count;
    MoveBy(sum * 35 * dt);
  }
}

void CAircraft::Turn(float dt) {
  if (!turns) return;
  float most = dt * 4.25f;
  CVec2 to(0, 0);
  switch (mode) {
  case kPatrol: {
    CVec2 at = patrolTo == 0 ? patrolA : patrolB;
    to = at - GetPosition();
    break;
  }
  case kStays:
  case kFollows: to = home - GetPosition(); break;
  case kHunts:
    if (pursuit.target) to = pursuit.target->GetPosition() - GetPosition();
    break;
  }
  if (to.LengthSquared() < 7000) most = 0;
  float turn = WrapNear(to.Angle() - ToRadians(angle - 90), 0);
  float t = turn < -most ? -most : turn;
  float next = WrapNear((turn > most ? most : t) + ToRadians(angle - 90), 0);
  SetAngle(ToDegrees(next) + 90);
}

void CAircraft::SendAim(AimList &out) {
  CBaseTower::SendAim(out);
  if (homeChanged) {
    homeChanged = false;
    out.homes.push_back(AimList::Aim(towerId, GetHome() - base->GetPosition()));
  }
}

void CAircraft::SetHome(CVec2 at) {
  home = at;
  homeChanged = true;
}
int CAircraft::GetPops() const { return base->GetPops(); }
void CAircraft::AddPops(int pops) {
  CBaseTower::AddPops(pops);
  base->AddPops(pops);
}
