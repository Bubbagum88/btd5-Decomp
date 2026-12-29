// The stat helpers of Monkey Knowledge. Names are ours, after the JSON keys.
// NEAR  0x87e5ac _ZNK14TowerModifiers4CostERKf
// NEAR  0x87e6a8 _ZNK14TowerModifiers11TargetRangeERKfi
// NEAR  0x87e7ac _ZNK14TowerModifiers9FireDelayERKf
// NEAR  0x87e8a8 _ZNK14TowerModifiers8CooldownERKfi
// NEAR  0x87e9ac _ZNK14TowerModifiers18BaseWeaponCooldownERKf
// NEAR  0x87eaa8 _ZNK14TowerModifiers15AbilityCooldownERKf
// NEAR  0x87eba4 _ZNK14TowerModifiers18ProjectileLifetimeERKf
// NEAR  0x87eca0 _ZNK14TowerModifiers16ProjectileCutOffERKf
// NEAR  0x87ed9c _ZNK14TowerModifiers16ProjectileRadiusERKf
// MATCH 0x87ee8c _ZNK14TowerModifiers12CeramicScaleEfi
// MATCH 0x87ef68 _ZNK14TowerModifiers13CeramicDamageEfi
// NEAR  0x87f044 _ZNK14TowerModifiers9MoabScaleERKfi
// NEAR  0x87f13c _ZNK14TowerModifiers14StatusDurationERKfi
// NEAR  0x87f234 _ZNK14TowerModifiers16StatusSpeedScaleERKfi
// NEAR  0x87f32c _ZNK14TowerModifiers18WeaponTargetingArcERKf
// NEAR  0x87f41c _ZNK14TowerModifiers13AircraftSpeedERKf
// NEAR  0x87f50c _ZNK14TowerModifiers15ProjectileSpeedERKf
// NEAR  0x87f5fc _ZNK14TowerModifiers10CashPerPopERKf
// NEAR  0x87f6f8 _ZNK14TowerModifiers12PoppingPowerERKfi
// NEAR  0x87f7f0 _ZNK14TowerModifiers10MaxTargetsERKfi
// NEAR  0x87fa5c _ZNK14TowerModifiers6DamageERKf
// NEAR  0x87fb4c _ZNK14TowerModifiers16MotionCurveLoopsERKf
// NEAR  0x87fc40 _ZNK14TowerModifiers9FireCountERKfi
// NEAR  0x87f8e8 _ZNK14TowerModifiers6PierceERKf
// MATCH 0x87fd38 _ZNK14TowerModifiers14SelfTargetModeERKi
// MATCH 0x87fe08 _ZNK14TowerModifiers13CanTargetCamoERKb
// MATCH 0x87ff20 _ZNK14TowerModifiers15CanPopAllBloonsERKb
#include "tower_modifiers.h"
#include "tower.h"

inline bool TowerModifier::Matches(int slot) const {
  if (tower) return (slotMask & 1ul << slot) && (upgradeMask & 1 << (tower->upgradeA * 5 + tower->upgradeB));
  return (slotMask & 1ul << slot) && (upgradeMask & 1);
}

// NEAR: the original keeps the running value as an int between modifiers. Several thousand
// source shapes tried; what is missing is how the value is copied.
//
// The original helpers take a lambda: they only match when the running value is captured
// by reference.
template <class F> static inline void ForEach(const std::vector<std::vector<TowerModifier> > &lists, F f) {
  for (size_t i = 0, n = lists.size(); i < n; ++i)
    for (size_t j = 0; j < lists[i].size(); ++j)
      f(lists[i][j]);
}

float TowerModifiers::Cost(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.cost.Apply(r); });
  return r;
}

float TowerModifiers::TargetRange(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.targetRange.Apply(r); });
  return r;
}

float TowerModifiers::FireDelay(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.fireDelay.Apply(r); });
  return r;
}

float TowerModifiers::Cooldown(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.cooldown.Apply(r); });
  return r;
}

float TowerModifiers::BaseWeaponCooldown(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.baseWeaponCooldown.Apply(r); });
  return r;
}

float TowerModifiers::AbilityCooldown(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.abilityCooldown.Apply(r); });
  return r;
}

float TowerModifiers::ProjectileLifetime(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.projectileLifetime.Apply(r); });
  return r;
}

float TowerModifiers::ProjectileCutOff(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.projectileCutOff.Apply(r); });
  return r;
}

float TowerModifiers::ProjectileRadius(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.projectileRadius.Apply(r); });
  return r;
}

float TowerModifiers::CeramicScale(float v, int slot) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) v = m.ceramicScale.Apply(v); });
  return v;
}

float TowerModifiers::CeramicDamage(float v, int slot) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) v = m.ceramicDamage.Apply(v); });
  return v;
}

float TowerModifiers::MoabScale(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.moabScale.Apply(r); });
  return r;
}

float TowerModifiers::StatusDuration(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.statusDuration.Apply(r); });
  return r;
}

float TowerModifiers::StatusSpeedScale(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.statusSpeedScale.Apply(r); });
  return r;
}

float TowerModifiers::WeaponTargetingArc(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.weaponTargetingArc.Apply(r); });
  return r;
}

float TowerModifiers::AircraftSpeed(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.aircraftSpeed.Apply(r); });
  return r;
}

float TowerModifiers::ProjectileSpeed(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.projectileSpeed.Apply(r); });
  return r;
}

float TowerModifiers::CashPerPop(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.cashPerPop.Apply(r); });
  return r;
}

float TowerModifiers::PoppingPower(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.poppingPower.Apply(r); });
  return r;
}

float TowerModifiers::MaxTargets(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.maxTargets.Apply(r); });
  return r;
}

float TowerModifiers::Damage(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.damage.Apply(r); });
  return r;
}

int TowerModifiers::MotionCurveLoops(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) r = m.motionCurveLoops.Apply(r); });
  return r;
}

float TowerModifiers::FireCount(const float &v, int slot) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(slot)) r = m.fireCount.Apply(r); });
  return r;
}

// Each matching modifier has a chance to double the pierce.
int TowerModifiers::Pierce(const float &v) const {
  float r = v;
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) if (m.doublePierceChance.scale != 0 && const_cast<Tower *>(m.tower)->NextRandom() * 4.656613e-10f < m.doublePierceChance.scale) r += r; });
  return r;
}

int TowerModifiers::SelfTargetMode(const int &mode) const {
  int r = mode;
  for (size_t i = 0, n = lists.size(); i < n; ++i)
    for (size_t j = 0; j < lists[i].size(); ++j) {
      const TowerModifier &m = lists[i][j];
      if (m.Matches(0)) r = m.selfTargetMode ? m.selfTargetMode : r;
    }
  return r;
}

static inline bool ValueOr(const OptionalBool &o, const bool &v) { return o.present ? o.value : v; }

static inline bool CanTargetCamoOf(const TowerModifier &m, const bool &v, int slot) {
  bool r = v;
  if (m.Matches(slot)) r = ValueOr(m.canTargetCamo, v);
  return r;
}
bool TowerModifiers::CanTargetCamo(const bool &v) const {
  int slot = 0;
  bool r = v;
  ForEach(lists, [&](const TowerModifier &m) { r = CanTargetCamoOf(m, r, slot); });
  return r;
}

static inline bool CanPopAllBloonsOf(const TowerModifier &m, const bool &v, int slot) {
  bool r = v;
  if (m.Matches(slot)) r = ValueOr(m.canPopAllBloons, v);
  return r;
}
bool TowerModifiers::CanPopAllBloons(const bool &v) const {
  int slot = 0;
  bool r = v;
  ForEach(lists, [&](const TowerModifier &m) { r = CanPopAllBloonsOf(m, r, slot); });
  return r;
}
