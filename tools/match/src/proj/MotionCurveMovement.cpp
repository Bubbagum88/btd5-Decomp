// BTD5
// MATCH 0x58f880 __cxx_global_array_dtor
// MATCH 0x58f9a4 __cxx_global_array_dtor.25
// MATCH 0x58fac8 __cxx_global_array_dtor.45
// MATCH 0x590aac _ZNSt6__ndk113__vector_baseI12CBezierCurveNS_9allocatorIS1_EEED2Ev
// MATCH 0x4b4f74 _ZNSt6__ndk114__split_bufferI12CBezierCurveRNS_9allocatorIS1_EEED2Ev
// MATCH 0x4b4fe0 _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x58fd54 _GLOBAL__sub_I_MotionCurveMovement.cpp
// MATCH 0x590298 _ZN20CMotionCurveMovementC2Ev
// MATCH 0x5902f0 _ZN20CMotionCurveMovementD2Ev
// MATCH 0x590364 _ZN20CMotionCurveMovementD0Ev
// MATCH 0x5903e0 _ZN20CMotionCurveMovement3AddERK12CBezierCurve
// MATCH 0x590500 _ZN20CMotionCurveMovement5ClearEv
// MATCH 0x59054c _ZNK20CMotionCurveMovement5CloneEv
// MATCH 0x59061c _ZN20CMotionCurveMovement5StartEP11CWeaponTaskP6CBloonR4Vec2S5_
// MATCH 0x590744 _ZN20CMotionCurveMovement6UpdateERKf
// MATCH 0x590964 _ZNSt6__ndk16vectorI12CBezierCurveNS_9allocatorIS1_EEE18__construct_at_endIPS1_EENS_9enable_ifIXsr27__is_cpp17_forward_iteratorIT_EE5valueEvE4typeES8_S8_m
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "movement.h"


CMotionCurveMovement::CMotionCurveMovement()
    : CWeaponTaskMovement(kMotionCurveMovement), current(0), loops(0), angle(0), speed(0), distance(0), ends(false),
      rotates(true), scales(true), mostDelay(0), delay(0), time(0) {}
CWeaponTaskMovement *CMotionCurveMovement::Clone() const { return new CMotionCurveMovement(*this); }

void CMotionCurveMovement::Add(const CBezierCurve &curve) { curves.push_back(curve); }
void CMotionCurveMovement::Clear() { curves.clear(); }

void CMotionCurveMovement::Start(CWeaponTask *t, CBloon *bloon, Vec2 &at, Vec2 &dir) {
  CWeaponTaskMovement::Start(t, bloon, at, dir);
  from = at;
  t->MoveTo(at);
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
  distance += speed * dt;
  if (current < curves.size()) {
    float length = curves[current].GetLength();
    if (distance / length < 1) {
      float ahead = distance + speed * dt;
      Vec2 at = curves[current].GetPoint(distance / length);
      Vec2 to = from + at;
      task->MoveTo(to);
      task->SetDirection((curves[current].GetPoint(ahead / length) - at).Normalised());
    } else {
      distance = 0;
      ++current;
    }
  } else {
    ++loops;
    unsigned most = task->GetModifiers().MotionCurveLoops(1);
    if (loops < most) {
      if (task->kind == kProjectileTask) {
        CProjectile *p = static_cast<CProjectile *>(task);
        p->hitId = NextHitId();
      }
      distance = 0;
      current = 0;
    } else {
      task->Arrive();
      if (ends) task->Finish();
    }
  }
}
