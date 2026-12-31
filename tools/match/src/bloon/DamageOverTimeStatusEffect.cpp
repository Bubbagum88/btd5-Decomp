// CDamageOverTimeStatusEffect.
// MATCH 0x5424c0 _GLOBAL__sub_I_DamageOverTimeStatusEffect.cpp
// MATCH 0x542a04 _ZN27CDamageOverTimeStatusEffectC2Eiff
// MATCH 0x542a40 _ZN27CDamageOverTimeStatusEffect7OnApplyEv
// MATCH 0x542a44 _ZN27CDamageOverTimeStatusEffect4DrawEv
// MATCH 0x542a48 _ZNK27CDamageOverTimeStatusEffect5CloneEv
// MATCH 0x542ad0 _ZNK27CDamageOverTimeStatusEffect7GetFlagEv
// MATCH 0x542ad8 _ZN27CDamageOverTimeStatusEffect6UpdateERKf
// MATCH 0x542bc8 _ZN27CDamageOverTimeStatusEffect8OnRemoveEv
// MATCH 0x542bcc _ZN27CDamageOverTimeStatusEffectD0Ev
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CDamageOverTimeStatusEffect::CDamageOverTimeStatusEffect(int n, float i, float r)
    : CStatusEffect(n), interval(i), time(0), range(r) {}
CStatusEffect *CDamageOverTimeStatusEffect::Clone() const {
  CDamageOverTimeStatusEffect *e = new CDamageOverTimeStatusEffect(layersLeft, interval, range);
  e->SetTower(tower);
  e->SetLayers(layers);
  e->layersLeft = layersLeft;
  e->time = time;
  return e;
}
void CDamageOverTimeStatusEffect::Update(const float &dt) {
  if (tower && range >= 0) {
    Vec2 d = tower->GetPosition() - bloon->GetPosition();
    if (d.x * d.x + d.y * d.y > range * range) expired = true;
  }
  if (interval >= 0) {
    time += dt;
    if (time >= interval) {
      time -= interval;
      bloon->TakeDamage(1, 0, false);
      if (bloon->popped && tower) tower->AddPops(1, bloon);
    }
  }
}
