// The vacuum's pull.
// MATCH 0x907c64 _ZN16CVacStatusEffectC2Efi
// MATCH 0x907cc8 _ZN16CVacStatusEffectD2Ev
// MATCH 0x907d48 _ZThn56_N16CVacStatusEffectD1Ev
// MATCH 0x907dcc _ZThn72_N16CVacStatusEffectD1Ev
// MATCH 0x907e50 _ZN16CVacStatusEffectD0Ev
// MATCH 0x907ed8 _ZThn56_N16CVacStatusEffectD0Ev
// MATCH 0x907ee0 _ZThn72_N16CVacStatusEffectD0Ev
// MATCH 0x907ee8 _ZN16CVacStatusEffect7OnApplyEv
// MATCH 0x90809c _ZN16CVacStatusEffect4DrawEv
// MATCH 0x9080a0 _ZNK16CVacStatusEffect5CloneEv
// MATCH 0x908150 _ZNK16CVacStatusEffect7GetFlagEv
// MATCH 0x908158 _ZN16CVacStatusEffect6UpdateERKf
// MATCH 0x908358 _ZN16CVacStatusEffect11HandleEventEP17CBloonPoppedEventRb
// MATCH 0x9083e4 _ZThn56_N16CVacStatusEffect11HandleEventEP17CBloonPoppedEventRb
// MATCH 0x908470 _ZN16CVacStatusEffect11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x90850c _ZThn72_N16CVacStatusEffect11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x9085a8 _ZN16CVacStatusEffect8OnRemoveEv
// MATCH 0x7b3044 _ZN9CObserverI17CBloonPoppedEventE7ReceiveEP6IEventRb
// MATCH 0x7b3080 _ZN9CObserverI17CBloonPoppedEventE11ManagerGoneEv
// MATCH 0x877c28 _ZN9CObserverI18CTowerRemovedEventE7ReceiveEP6IEventRb
// MATCH 0x877c64 _ZN9CObserverI18CTowerRemovedEventE11ManagerGoneEv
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
  float k = 2 * tower->modifiers.Footprint(tower->radius);
  offset = CVec2(k * offset.x, k * offset.y);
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
  CVec2 to = CVec2(offset.x, offset.y) + tower->GetPosition();
  if (arrived) {
    float shake = Lerp(-1, 1, tower->NextRandomUnit());
    bloon->MoveTo(to + CVec2(shake, shake) * 50 * dt);
  } else {
    CVec2 d = to - bloon->GetPosition();
    if (d.Dot(d) > 5) {
      d.Normalise();
      CVec2 p = bloon->GetPosition() + d * 50 * dt;
      bloon->MoveTo(p);
    } else {
      arrived = true;
    }
  }
}

void CVacStatusEffect::HandleEvent(CBloonPoppedEvent *event, bool &) {
  if (event->bloon == bloon) Release(1);
}

void CVacStatusEffect::HandleEvent(CTowerRemovedEvent *event, bool &) {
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
