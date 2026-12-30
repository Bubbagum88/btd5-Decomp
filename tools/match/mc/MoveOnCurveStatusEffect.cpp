// The Bloonchipper spits a bloon out.
// MATCH 0x9047d4 _ZN24CMoveOnCurveStatusEffectC2Ef
// MATCH 0x904838 _ZN24CMoveOnCurveStatusEffectD2Ev
// MATCH 0x9048a8 _ZN24CMoveOnCurveStatusEffectD0Ev
// MATCH 0x904920 _ZN24CMoveOnCurveStatusEffect7OnApplyEv
// MATCH 0x904c14 _ZNK24CMoveOnCurveStatusEffect5CloneEv
// MATCH 0x904cc4 _ZNK24CMoveOnCurveStatusEffect7GetFlagEv
// MATCH 0x904ccc _ZN24CMoveOnCurveStatusEffect6UpdateERKf
// MATCH 0x904d48 _ZN24CMoveOnCurveStatusEffect4DrawEv
// MATCH 0x904d4c _ZN24CMoveOnCurveStatusEffect8OnRemoveEv
#include "status_effect.h"

const float kFlightTime = 0.8f;

CMoveOnCurveStatusEffect::CMoveOnCurveStatusEffect(float d) : CStatusEffect(-1), moveState(0), time(0) {
  duration = d;
  left = d;
}

CMoveOnCurveStatusEffect::~CMoveOnCurveStatusEffect() {}

void CMoveOnCurveStatusEffect::OnApply() {
  if (tower) {
    const CPath *path = bloon->path;
    float distance = bloon->distance;
    bloon->RemoveStatus(kBloonChipperSuck);
    Vec2 end = path->GetPosition(distance).position;
    Vec2 far(Lerp(60, 100, tower->NextRandomUnit()), 5);
    float spread = Lerp(-40, 40, tower->NextRandomUnit());
    float degrees = spread + (tower->angle + 180 - 90);
    float radians = ToRadians(degrees);
    far.SetAngle(radians);
    Vec2 mouth(30, 0);
    float mouthDegrees = tower->angle + 180 - 90;
    float mouthRadians = ToRadians(mouthDegrees);
    mouth.SetAngle(mouthRadians);
    curve = CBezierCurve(mouth + tower->GetWorldPosition(), far + tower->GetWorldPosition(), end, end);
    bloon->MoveTo(curve.GetPoint(time / kFlightTime));
  }
  bloon->offTrack = true;
  moveState = bloon->moveState;
  bloon->SetMoveState(4);
}

void CMoveOnCurveStatusEffect::OnRemove() {
  if (bloon && !bloon->popped && expired) {
    bloon->RemoveStatus(kBloonChipperSuck);
    bloon->SetMoveState(moveState);
    bloon->offTrack = false;
    bloon->flag297 = false;
  }
}

void CMoveOnCurveStatusEffect::Update(const float &dt) {
  left -= dt;
  time += dt;
  if (left < 0) expired = true;
  bloon->MoveTo(curve.GetPoint(time / kFlightTime));
}

CStatusEffect *CMoveOnCurveStatusEffect::Clone() const {
  CMoveOnCurveStatusEffect *e = new CMoveOnCurveStatusEffect(duration);
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->left = left;
  e->SetTower(tower);
  e->time = time;
  return e;
}
