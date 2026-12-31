// The stat helpers of Monkey Knowledge. Names are ours, after the JSON keys.
// MATCH 0x87e5ac _ZNK14TowerModifiers4CostERKf
// MATCH 0x87e6a8 _ZNK14TowerModifiers11TargetRangeERKfi
// MATCH 0x87e7ac _ZNK14TowerModifiers9FireDelayERKf
// MATCH 0x87e8a8 _ZNK14TowerModifiers8CooldownERKfi
// MATCH 0x87e9ac _ZNK14TowerModifiers18BaseWeaponCooldownERKf
// MATCH 0x87eaa8 _ZNK14TowerModifiers15AbilityCooldownERKf
// MATCH 0x87eba4 _ZNK14TowerModifiers18ProjectileLifetimeERKf
// MATCH 0x87eca0 _ZNK14TowerModifiers16ProjectileCutOffERKf
// MATCH 0x87ed9c _ZNK14TowerModifiers16ProjectileRadiusERKf
// MATCH 0x87ee8c _ZNK14TowerModifiers12CeramicScaleEfi
// MATCH 0x87ef68 _ZNK14TowerModifiers13CeramicDamageEfi
// MATCH 0x87f044 _ZNK14TowerModifiers9MoabScaleERKfi
// MATCH 0x87f13c _ZNK14TowerModifiers14StatusDurationERKfi
// MATCH 0x87f234 _ZNK14TowerModifiers16StatusSpeedScaleERKfi
// MATCH 0x87f32c _ZNK14TowerModifiers18WeaponTargetingArcERKf
// MATCH 0x87f41c _ZNK14TowerModifiers13AircraftSpeedERKf
// MATCH 0x87f50c _ZNK14TowerModifiers15ProjectileSpeedERKf
// MATCH 0x87f5fc _ZNK14TowerModifiers10CashPerPopERKf
// MATCH 0x87f6f8 _ZNK14TowerModifiers12PoppingPowerERKfi
// MATCH 0x87f7f0 _ZNK14TowerModifiers10MaxTargetsERKfi
// MATCH 0x87fa5c _ZNK14TowerModifiers6DamageERKf
// MATCH 0x87fb4c _ZNK14TowerModifiers16MotionCurveLoopsERKf
// MATCH 0x87fc40 _ZNK14TowerModifiers9FireCountERKfi
// MATCH 0x87f8e8 _ZNK14TowerModifiers6PierceERKf
// MATCH 0x87fd38 _ZNK14TowerModifiers14SelfTargetModeERKi
// MATCH 0x87fe08 _ZNK14TowerModifiers13CanTargetCamoERKb
// MATCH 0x87ff20 _ZNK14TowerModifiers15CanPopAllBloonsERKb
// MATCH 0x880038 _ZNK14TowerModifiers9GetSpriteEP15CCompoundSprite
// MATCH 0x880110 _ZNK14TowerModifiers7GetBaseEP15CCompoundSprite
// NEAR  0x8801e8 _ZNK14TowerModifiers15SkipsFirstFrameERKb
// MATCH 0x8802d4 _ZNK14TowerModifiers11SlotEnabledERKbjPK11CWeaponSlot
// MATCH 0x880608 _ZNK14TowerModifiers9FootprintERKf
// MATCH 0x8806f8 _ZNK14TowerModifiers13TowerDurationEf
// MATCH 0x8807cc _ZNK14TowerModifiers18RemoveStatusChanceEf
// MATCH 0x8808a0 _ZNK14TowerModifiers14SacrificeScaleEf
// MATCH 0x880974 _ZNK14TowerModifiers14AngleVariationEf
// MATCH 0x880a48 _ZNK14TowerModifiers13TimerFireTimeEf
// MATCH 0x880b1c _ZNK14TowerModifiers16CollectableMoneyEf
// MATCH 0x880bf0 _ZNK14TowerModifiers17CollectableHealthEf
// MATCH 0x880cc4 _ZNK14TowerModifiers9TotalAmmoEf
// MATCH 0x880d98 _ZNK14TowerModifiers18InterestMultiplierEf
// MATCH 0x880e6c _ZNK14TowerModifiers9CostScaleEf
// MATCH 0x880f40 _ZNK14TowerModifiers13CooldownScaleEf
// MATCH 0x881014 _ZNK14TowerModifiers15CashPerPopScaleEf
// MATCH 0x8810e8 _ZNK14TowerModifiers8NumLoopsEf
// MATCH 0x8811bc _ZNK14TowerModifiers14AnimationLoopsEf
// MATCH 0x87dcb0 _ZNK13TowerModifier4CostERKf
// MATCH 0x87dd18 _ZNK13TowerModifier11TargetRangeERKfi
// MATCH 0x87dd8c _ZNK13TowerModifier9FireDelayERKf
// MATCH 0x87ddf4 _ZNK13TowerModifier8CooldownERKfi
// MATCH 0x87de68 _ZNK13TowerModifier15AbilityCooldownERKf
// MATCH 0x87ded0 _ZNK13TowerModifier12PoppingPowerERKfi
// MATCH 0x87df44 _ZNK13TowerModifier10CashPerPopERKf
// MATCH 0x87dfac _ZNK13TowerModifier14SubtaskEnabledERKbiRK11SubtaskPath
// MATCH 0x880508 _ZNK14TowerModifiers14SubtaskEnabledERKbiRK11SubtaskPath
// MATCH 0x881294 _ZNK14TowerModifiers15EnablesSubtasksEv
// MATCH 0x881324 _ZNK14TowerModifiers16DisablesSubtasksEv
#include "tower_modifiers.h"
#include "tower.h"

class CWeapon;
class CWeaponSlot {
public:
  CWeapon *GetWeapon() const;  // 0x881dbc
};

inline bool TowerModifier::Matches(int slot) const {
  if (tower) return (slotMask & 1ul << slot) && (upgradeMask & 1 << (tower->upgradeA * 5 + tower->upgradeB));
  return (slotMask & 1ul << slot) && (upgradeMask & 1);
}

float TowerModifier::Cost(const float &v) const {
  bool matches = Matches(0);
  float r = v;
  if (matches) r = cost.Apply(r);
  return r;
}
float TowerModifier::TargetRange(const float &v, int slot) const {
  bool matches = Matches(slot);
  float r = v;
  if (matches) r = targetRange.Apply(r);
  return r;
}
float TowerModifier::FireDelay(const float &v) const {
  bool matches = Matches(0);
  float r = v;
  if (matches) r = fireDelay.Apply(r);
  return r;
}
float TowerModifier::Cooldown(const float &v, int slot) const {
  bool matches = Matches(slot);
  float r = v;
  if (matches) r = cooldown.Apply(r);
  return r;
}
float TowerModifier::AbilityCooldown(const float &v) const {
  bool matches = Matches(0);
  float r = v;
  if (matches) r = abilityCooldown.Apply(r);
  return r;
}
float TowerModifier::PoppingPower(const float &v, int slot) const {
  bool matches = Matches(slot);
  float r = v;
  if (matches) r = poppingPower.Apply(r);
  return r;
}
float TowerModifier::CashPerPop(const float &v) const {
  bool matches = Matches(0);
  float r = v;
  if (matches) r = cashPerPop.Apply(r);
  return r;
}

// The original helpers take a lambda: they only match when the running value is captured
// by reference.
template <class F> static inline void ForEach(const std::vector<std::vector<TowerModifier> > &lists, F f) {
  for (size_t i = 0, n = lists.size(); i < n; ++i)
    for (size_t j = 0; j < lists[i].size(); ++j)
      f(lists[i][j]);
}

// One modifier's change to a value. It is called through a function pointer: the loop is
// compiled on its own first, where `r` is only copied, so the compiler keeps the running
// value as an integer. That is still visible after everything is inlined.
template <StatChange TowerModifier::*Stat> static float Change(const TowerModifier &m, const float &v, int slot) {
  bool matches = m.Matches(slot);
  float r = v;
  if (matches) r = (m.*Stat).Apply(r);
  return r;
}

template <class T> T Fold(const std::vector<std::vector<TowerModifier> > &lists, const T &v, int slot,
                          T (*change)(const TowerModifier &, const T &, int)) {
  T r = v;
  for (size_t i = 0, n = lists.size(); i < n; ++i)
    for (size_t j = 0; j < lists[i].size(); ++j)
      r = change(lists[i][j], r, slot);
  return r;
}

float TowerModifiers::Cost(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::cost>);
}

float TowerModifiers::TargetRange(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::targetRange>);
}

float TowerModifiers::FireDelay(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::fireDelay>);
}

float TowerModifiers::Cooldown(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::cooldown>);
}

float TowerModifiers::BaseWeaponCooldown(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::baseWeaponCooldown>);
}

float TowerModifiers::AbilityCooldown(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::abilityCooldown>);
}

float TowerModifiers::ProjectileLifetime(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::projectileLifetime>);
}

float TowerModifiers::ProjectileCutOff(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::projectileCutOff>);
}

float TowerModifiers::ProjectileRadius(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::projectileRadius>);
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
  return Fold<float>(lists, v, slot, Change<&TowerModifier::moabScale>);
}

float TowerModifiers::StatusDuration(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::statusDuration>);
}

float TowerModifiers::StatusSpeedScale(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::statusSpeedScale>);
}

float TowerModifiers::WeaponTargetingArc(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::weaponTargetingArc>);
}

float TowerModifiers::AircraftSpeed(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::aircraftSpeed>);
}

float TowerModifiers::ProjectileSpeed(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::projectileSpeed>);
}

float TowerModifiers::CashPerPop(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::cashPerPop>);
}

float TowerModifiers::PoppingPower(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::poppingPower>);
}

float TowerModifiers::MaxTargets(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::maxTargets>);
}

float TowerModifiers::Damage(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::damage>);
}

int TowerModifiers::MotionCurveLoops(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::motionCurveLoops>);
}

float TowerModifiers::FireCount(const float &v, int slot) const {
  return Fold<float>(lists, v, slot, Change<&TowerModifier::fireCount>);
}

// Each matching modifier has a chance to double the pierce.
static float ChangePierce(const TowerModifier &m, const float &v, int slot) {
  if (m.Matches(slot)) {
    if (m.doublePierceChance.scale == 0) return v;
    if (!(const_cast<Tower *>(m.tower)->NextRandom() * 4.656613e-10f < m.doublePierceChance.scale)) return v;
    return v + v;
  }
  return v;
}
unsigned TowerModifiers::Pierce(const float &v) const { return Fold<float>(lists, v, 0, ChangePierce); }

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

CCompoundSprite *TowerModifiers::GetSprite(CCompoundSprite *s) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) s = m.sprite ? m.sprite : s; });
  return s;
}
CCompoundSprite *TowerModifiers::GetBase(CCompoundSprite *s) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) s = m.base ? m.base : s; });
  return s;
}
static inline bool SkipsFirstFrameOf(const TowerModifier &m, const bool &v) {
  if (m.Matches(0) && m.sprite) return true;
  return v;
}
bool TowerModifiers::SkipsFirstFrame(const bool &v) const {
  bool r = v;
  ForEach(lists, [&](const TowerModifier &m) { r = SkipsFirstFrameOf(m, r); });
  return r;
}
static inline bool SlotEnabledOf(const TowerModifier &m, const bool &v, unsigned index, const CWeaponSlot *slot) {
  if (m.Matches(0)) {
    if (!slot) return false;
    if (!slot->GetWeapon()) return false;
    if (m.slotsOff & 1 << index) return false;
    if (m.slotsOn & 1 << index) return true;
  }
  return v;
}
bool TowerModifiers::SlotEnabled(const bool &v, unsigned index, const CWeaponSlot *slot) const {
  bool r = v;
  for (size_t i = 0, n = lists.size(); i < n; ++i) {
    for (size_t j = 0; j < lists[i].size(); ++j) {
      const TowerModifier &m = lists[i][j];
      r = SlotEnabledOf(m, r, index, slot);
    }
  }
  return r;
}

float TowerModifiers::Footprint(const float &v) const {
  return Fold<float>(lists, v, 0, Change<&TowerModifier::range>);
}

float TowerModifiers::TowerDuration(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.towerDuration.Apply(v); });
  return v;
}
float TowerModifiers::RemoveStatusChance(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.removeStatusChance.Apply(v); });
  return v;
}
float TowerModifiers::SacrificeScale(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.sacrificeScale.Apply(v); });
  return v;
}
float TowerModifiers::AngleVariation(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.angleVariation.Apply(v); });
  return v;
}
float TowerModifiers::TimerFireTime(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.timerFireTime.Apply(v); });
  return v;
}
float TowerModifiers::CollectableMoney(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.collectableMoney.Apply(v); });
  return v;
}
float TowerModifiers::CollectableHealth(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.collectableHealth.Apply(v); });
  return v;
}
float TowerModifiers::TotalAmmo(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.totalAmmo.Apply(v); });
  return v;
}
float TowerModifiers::InterestMultiplier(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.interestMultiplier.Apply(v); });
  return v;
}
float TowerModifiers::CostScale(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.costScale.Apply(v); });
  return v;
}
float TowerModifiers::CooldownScale(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.cooldownScale.Apply(v); });
  return v;
}
float TowerModifiers::CashPerPopScale(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.cashPerPopScale.Apply(v); });
  return v;
}
float TowerModifiers::NumLoops(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.numLoops.Apply(v); });
  return v;
}
int TowerModifiers::AnimationLoops(float v) const {
  ForEach(lists, [&](const TowerModifier &m) { if (m.Matches(0)) v = m.animationLoops.Apply(v); });
  return v;
}

bool TowerModifier::SubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const {
  if (Matches(0)) {
    SubtaskChange change;
    change.slot = slot;
    change.path = path;
    if (std::find(disabledSubtasks.begin(), disabledSubtasks.end(), change) != disabledSubtasks.end()) return false;
    if (std::find(enabledSubtasks.begin(), enabledSubtasks.end(), change) != enabledSubtasks.end()) return true;
  }
  return v;
}

bool TowerModifiers::SubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const {
  bool r = v;
  ForEach(lists, [&](const TowerModifier &m) { r = m.SubtaskEnabled(r, slot, path); });
  return r;
}

bool TowerModifiers::EnablesSubtasks() const {
  for (size_t i = 0, n = lists.size(); i < n; ++i) {
    const std::vector<TowerModifier> &list = lists[i];
    for (size_t j = 0; j < list.size(); ++j)
      if (!list[j].enabledSubtasks.empty()) return true;
  }
  return false;
}
bool TowerModifiers::DisablesSubtasks() const {
  for (size_t i = 0, n = lists.size(); i < n; ++i) {
    const std::vector<TowerModifier> &list = lists[i];
    for (size_t j = 0; j < list.size(); ++j)
      if (!list[j].disabledSubtasks.empty()) return true;
  }
  return false;
}
