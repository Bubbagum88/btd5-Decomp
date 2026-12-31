// The vacuum's pull.
// MATCH 0x5522c8 _GLOBAL__sub_I_VacStatusEffect.cpp
// MATCH 0x55280c _ZN16CVacStatusEffectC2Efi
// MATCH 0x552860 _ZN16CVacStatusEffectD2Ev
// MATCH 0x5528cc _ZThn56_N16CVacStatusEffectD1Ev
// MATCH 0x552938 _ZThn72_N16CVacStatusEffectD1Ev
// MATCH 0x5529a4 _ZN16CVacStatusEffectD0Ev
// MATCH 0x552a18 _ZThn56_N16CVacStatusEffectD0Ev
// MATCH 0x552a20 _ZThn72_N16CVacStatusEffectD0Ev
// MATCH 0x552a28 _ZN16CVacStatusEffect7OnApplyEv
// MATCH 0x552bd4 _ZN16CVacStatusEffect4DrawEv
// MATCH 0x552bd8 _ZNK16CVacStatusEffect5CloneEv
// MATCH 0x552c74 _ZNK16CVacStatusEffect7GetFlagEv
// MATCH 0x552c7c _ZN16CVacStatusEffect6UpdateERKf
// MATCH 0x552e90 _ZN16CVacStatusEffect2OnEP17CBloonPoppedEventPb
// MATCH 0x552f1c _ZThn56_N16CVacStatusEffect2OnEP17CBloonPoppedEventPb
// MATCH 0x552fa8 _ZN16CVacStatusEffect2OnEP18CTowerRemovedEventPb
// MATCH 0x553044 _ZThn72_N16CVacStatusEffect2OnEP18CTowerRemovedEventPb
// MATCH 0x5530e0 _ZN16CVacStatusEffect8OnRemoveEv
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CVacStatusEffect::CVacStatusEffect(float d, int l) : CStatusEffect(l) {
  duration = d;
  left = d;
  unknown30 = 1;
  stopsBloon = true;
}

CVacStatusEffect::~CVacStatusEffect() {}

void CVacStatusEffect::OnApply() {
  if (!tower) return;
  if (tower->removed) {
    expired = true;
    return;
  }
  offset = bloon->GetPosition() - tower->GetPosition();
  offset.Normalise();
  float k = 2 * tower->radius;
  offset.x = k * offset.x;
  offset.y = k * offset.y;
  CObserver<CBloonPoppedEvent>::Observe(tower->systems->events);
  CObserver<CTowerRemovedEvent>::Observe(tower->systems->events);
  bloon->RemoveStatus(kMoveOnCurve);
  CWeapon *w = tower->weapons.back()->GetWeapon();
  if (w) {
    float t = duration - w->activeTime;
    left = t < 0 ? 0 : t;
  }
  layer = bloon->layer;
  bloon->SetLayer(4);
}

void CVacStatusEffect::OnRemove() {
  if (bloon && !bloon->popped && expired) bloon->SetLayer(layer);
}

inline void CVacStatusEffect::Release(float from) {
  CStatusEffect *e = new CMoveToPathStatusEffect(kStun | kGlue | kIce, from, 1);
  e->SetTower(tower);
  bloon->ApplyStatus(e, true);
  bloon = 0;
}

void CVacStatusEffect::Update(const float &dt) {
  if (expired) return;
  left -= dt;
  if (left < 0) {
    expired = true;
    Release(0.95f);
    return;
  }
  if (!tower) return;
  Vec2 to = Vec2(offset.x, offset.y) + tower->GetPosition();
  if (arrived) {
    float shake = Lerp(-1, 1, tower->NextRandomUnit());
    bloon->MoveTo(to + Vec2(shake, shake) * 50 * dt);
  } else {
    Vec2 d = to - bloon->GetPosition();
    if (d.Dot(d) > 5) {
      d.Normalise();
      Vec2 p = bloon->GetPosition() + d * 50 * dt;
      bloon->MoveTo(p);
    } else {
      arrived = true;
    }
  }
}

void CVacStatusEffect::On(CBloonPoppedEvent *event, bool *) {
  if (event->bloon == bloon) Release(1);
}

void CVacStatusEffect::On(CTowerRemovedEvent *event, bool *) {
  if (event->tower == tower) {
    expired = true;
    if (bloon) Release(1);
  }
}

CStatusEffect *CVacStatusEffect::Clone() const {
  CVacStatusEffect *e = new CVacStatusEffect(duration, layers);
  e->layers = layers;
  e->layersLeft = layersLeft;
  e->left = left;
  e->SetTower(tower);
  return e;
}
