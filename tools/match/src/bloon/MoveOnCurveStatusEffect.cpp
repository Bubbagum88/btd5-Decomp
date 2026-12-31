// The Bloonchipper spits a bloon out.
// MATCH 0x548d9c _GLOBAL__sub_I_MoveOnCurveStatusEffect.cpp
// MATCH 0x5492e0 _ZN24CMoveOnCurveStatusEffectC2Ef
// MATCH 0x54933c _ZN24CMoveOnCurveStatusEffectD2Ev
// MATCH 0x54936c _ZN24CMoveOnCurveStatusEffectD0Ev
// MATCH 0x5493a4 _ZN24CMoveOnCurveStatusEffect7OnApplyEv
// MATCH 0x5495fc _ZNK24CMoveOnCurveStatusEffect5CloneEv
// MATCH 0x54969c _ZNK24CMoveOnCurveStatusEffect7GetFlagEv
// MATCH 0x5496a4 _ZN24CMoveOnCurveStatusEffect6UpdateERKf
// MATCH 0x549708 _ZN24CMoveOnCurveStatusEffect4DrawEv
// MATCH 0x54970c _ZN24CMoveOnCurveStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

const float kFlightTime = 0.8f;

CMoveOnCurveStatusEffect::CMoveOnCurveStatusEffect(float d) : CStatusEffect(-1), layer(0), time(0) {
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
    Vec2 far(5, Lerp(60, 100, tower->NextRandomUnit()));
    float spread = Lerp(-40, 40, tower->NextRandomUnit());
    float degrees = spread + (tower->angle + 180 - 90);
    far.SetAngle(ToRadians(degrees));
    Vec2 mouth(30, 0);
    float mouthDegrees = tower->angle + 180 - 90;
    mouth.SetAngle(ToRadians(mouthDegrees));
    curve = CBezierCurve(mouth + tower->GetWorldPosition(), far + tower->GetWorldPosition(), end, end);
    bloon->MoveTo(curve.GetPoint(time / kFlightTime));
  }
  bloon->offTrack = true;
  layer = bloon->layer;
  bloon->SetLayer(4);
}

void CMoveOnCurveStatusEffect::OnRemove() {
  if (bloon && !bloon->popped && expired) {
    bloon->RemoveStatus(kBloonChipperSuck);
    bloon->SetLayer(layer);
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
