// Moves a bloon back.
// MATCH 0x549c30 _GLOBAL__sub_I_MoveToPathStatusEffect.cpp
// MATCH 0x54a174 _ZN23CMoveToPathStatusEffectC2Ejff
// MATCH 0x54a1d8 _ZN23CMoveToPathStatusEffectD2Ev
// MATCH 0x54a1dc _ZN23CMoveToPathStatusEffectD0Ev
// MATCH 0x54a1f4 _ZN23CMoveToPathStatusEffect7OnApplyEv
// MATCH 0x54a264 _ZN23CMoveToPathStatusEffect12ChooseTargetEv
// MATCH 0x54a32c _ZN23CMoveToPathStatusEffect4DrawEv
// MATCH 0x54a330 _ZNK23CMoveToPathStatusEffect5CloneEv
// MATCH 0x54a3c8 _ZNK23CMoveToPathStatusEffect7GetFlagEv
// MATCH 0x54a3d0 _ZN23CMoveToPathStatusEffect6UpdateERKf
// MATCH 0x54a464 _ZN23CMoveToPathStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CMoveToPathStatusEffect::CMoveToPathStatusEffect(unsigned r, float f, float t)
    : CStatusEffect(-1), hasTarget(false), layer(0), removes(r), from(f), to(t) {
  stopsBloon = true;
}

CMoveToPathStatusEffect::~CMoveToPathStatusEffect() {}

void CMoveToPathStatusEffect::OnApply() {
  if (!hasTarget) {
    position = bloon->GetPosition();
    ChooseTarget();
    bloon->RemoveStatus(removes);
  }
  layer = bloon->layer;
  bloon->SetLayer(2);
  bloon->MoveTo(position);
}

void CMoveToPathStatusEffect::ChooseTarget() {
  float part = Lerp(from, to, tower->NextRandomUnit());
  float distance = part * bloon->distance;
  bloon->distance = distance;
  target = bloon->path->GetPosition(distance).position;
  direction = target - position;
  direction.Normalise();
  hasTarget = true;
}

void CMoveToPathStatusEffect::OnRemove() {
  if (!bloon->popped) bloon->SetLayer(layer);
  bloon->offTrack = false;
  bloon->flag297 = false;
}

void CMoveToPathStatusEffect::Update(const float &dt) {
  position = position + direction * bloon->GetSpeed() * dt;
  bloon->MoveTo(position);
  if ((target - position).Dot(direction) <= 0) {
    bloon->MoveTo(target);
    expired = true;
  }
}

// The range is not copied. A clone that has no target yet goes anywhere from 0 to the bloon's distance.
CStatusEffect *CMoveToPathStatusEffect::Clone() const {
  CMoveToPathStatusEffect *e = new CMoveToPathStatusEffect;
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->position = position;
  e->target = target;
  e->direction = direction;
  e->hasTarget = hasTarget;
  e->removes = removes;
  e->SetTower(tower);
  return e;
}
