// Moves a bloon back.
// MATCH 0x904da4 _ZN23CMoveToPathStatusEffectC2Ejff
// MATCH 0x904e0c _ZN23CMoveToPathStatusEffectD2Ev
// MATCH 0x904e10 _ZN23CMoveToPathStatusEffectD0Ev
// MATCH 0x904e34 _ZN23CMoveToPathStatusEffect7OnApplyEv
// MATCH 0x904eb0 _ZN23CMoveToPathStatusEffect12ChooseTargetEv
// MATCH 0x904f98 _ZN23CMoveToPathStatusEffect4DrawEv
// MATCH 0x904f9c _ZNK23CMoveToPathStatusEffect5CloneEv
// MATCH 0x905058 _ZNK23CMoveToPathStatusEffect7GetFlagEv
// MATCH 0x905060 _ZN23CMoveToPathStatusEffect6UpdateERKf
// MATCH 0x9050fc _ZN23CMoveToPathStatusEffect8OnRemoveEv
#include "status_effect.h"

CMoveToPathStatusEffect::CMoveToPathStatusEffect(unsigned r, float f, float t)
    : CStatusEffect(-1), hasTarget(false), moveState(0), removes(r), from(f), to(t) {
  stopsBloon = true;
}

CMoveToPathStatusEffect::~CMoveToPathStatusEffect() {}

void CMoveToPathStatusEffect::OnApply() {
  if (!hasTarget) {
    position = bloon->GetPosition();
    ChooseTarget();
    bloon->RemoveStatus(removes);
  }
  moveState = bloon->moveState;
  bloon->SetMoveState(2);
  bloon->MoveTo(position);
}

void CMoveToPathStatusEffect::ChooseTarget() {
  float part = Lerp(from, to, tower->NextRandomUnit());
  float distance = part * bloon->distance;
  bloon->distance = distance;
  CPathPosition p = bloon->path->GetPosition(distance);
  target = p.position;
  direction = target - position;
  direction.Normalise();
  hasTarget = true;
}

void CMoveToPathStatusEffect::OnRemove() {
  if (!bloon->popped) bloon->SetMoveState(moveState);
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
