// MATCH 0xa48220 _ZN20CMotionCurveMovementC2Ev
// MATCH 0xa48280 _ZN20CMotionCurveMovementD2Ev
// MATCH 0xa48338 _ZN20CMotionCurveMovementD0Ev
// MATCH 0xa483f8 _ZN20CMotionCurveMovement3AddERK12CBezierCurve
// MATCH 0xa48548 _ZN20CMotionCurveMovement5ClearEv
// MATCH 0xa485d8 _ZNK20CMotionCurveMovement5CloneEv
// MATCH 0xa48660 _ZN20CMotionCurveMovement5StartEP11CWeaponTaskP6CBloonR5CVec2S5_
// MATCH 0xa48798 _ZN20CMotionCurveMovement6UpdateERKf
// MATCH 0xa4899c _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0xa48a9c _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEE18__construct_at_endIPS1_EENS_9enable_ifIXsr21__is_forward_iteratorIT_EE5valueEvE4typeES8_S8_m
// MATCH 0x878090 _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "movement.h"

unsigned NextHitId();                              // 0xa3be8c

CMotionCurveMovement::CMotionCurveMovement()
    : CWeaponTaskMovement(kMotionCurveMovement), current(0), loops(0), angle(0), speed(0), distance(0), mostDelay(0),
      delay(0), time(0), ends(false), rotates(true), scales(true), finished(false) {}
CWeaponTaskMovement *CMotionCurveMovement::Clone() const { return new CMotionCurveMovement(*this); }

void CMotionCurveMovement::Add(const CBezierCurve &curve) { curves.push_back(curve); }
void CMotionCurveMovement::Clear() { curves.clear(); }

void CMotionCurveMovement::Start(CWeaponTask *t, CBloon *bloon, CVec2 &at, CVec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  from = at;
  t->MoveTo(at);
  finished = false;
  for (std::vector<CBezierCurve>::iterator i = curves.begin(); i != curves.end(); ++i) {
    if (rotates) i->Rotate(dir.Angle() + angle);
    if (scales) i->Scale(dir.Length());
  }
  if (mostDelay != 0) delay = t->tower->NextRandomUnit() * mostDelay;
}

void CMotionCurveMovement::Update(const float &dt) {
  if (!task || task->done) return;
  if (time < delay) {
    time += dt;
    return;
  }
  if (current < curves.size()) {
    float s = task->modifiers.ProjectileSpeed(speed);
    distance += s * dt;
    float length = curves[current].GetLength();
    if (distance / length < 1) {
      float ahead = distance + s * dt;
      CVec2 at = curves[current].GetPoint(distance / length);
      task->MoveTo(at + from);
      task->SetDirection((curves[current].GetPoint(ahead / length) - at).Normalised());
    } else {
      distance = 0;
      ++current;
    }
  } else if (!finished) {
    ++loops;
    unsigned most = task->modifiers.MotionCurveLoops(1);
    if (loops < most) {
      if (task->kind == kProjectileTask) {
        CProjectile *p = static_cast<CProjectile *>(task);
        p->hitId = NextHitId();
      }
      distance = 0;
      current = 0;
    } else {
      task->Arrive();
      finished = true;
      if (ends) task->Finish();
    }
  }
}
