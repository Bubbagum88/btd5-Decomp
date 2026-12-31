// The modifiers of a tower's numbers and the stack that applies them one after the other.
// MATCH 0x4bafc4 _GLOBAL__sub_I_TowerStatModifier.cpp
// MATCH 0x4bb510 _Z15UpgradeStateBithh
// MATCH 0x4bb528 _ZN18CTowerStatModifierC2Ev
// MATCH 0x4bb5b0 _ZN18CTowerStatModifierD2Ev
// MATCH 0x4bb684 _ZN18CTowerStatModifierD0Ev
// MATCH 0x4bb69c _ZN18CTowerStatModifier7OnAddedEP10CBaseTower
// MATCH 0x4bb774 _ZN18CTowerStatModifier10SetSubtaskERK13SubtaskChangeb
// MATCH 0x4bbbdc _ZN18CTowerStatModifier13DeleteSpritesEv
// MATCH 0x4bbc1c _ZNK18CTowerStatModifier7GetCostERKf
// MATCH 0x4bbc2c _ZNK18CTowerStatModifier14GetTargetRangeERKf
// MATCH 0x4bbc3c _ZNK18CTowerStatModifier12GetFireDelayERKf
// MATCH 0x4bbc4c _ZNK18CTowerStatModifier11GetCooldownERKf
// MATCH 0x4bbc5c _ZNK18CTowerStatModifier18GetAbilityCooldownERKf
// MATCH 0x4bbc6c _ZNK18CTowerStatModifier21GetProjectileLifetimeERKf
// MATCH 0x4bbc7c _ZNK18CTowerStatModifier17GetStatusDurationERKf
// MATCH 0x4bbc8c _ZNK18CTowerStatModifier19GetStatusSpeedScaleERKf
// MATCH 0x4bbc9c _ZNK18CTowerStatModifier21GetWeaponTargetingArcERKf
// MATCH 0x4bbcac _ZNK18CTowerStatModifier16GetAircraftSpeedERKf
// MATCH 0x4bbcbc _ZNK18CTowerStatModifier18GetProjectileSpeedERKf
// MATCH 0x4bbccc _ZNK18CTowerStatModifier15GetPoppingPowerERKf
// MATCH 0x4bbce0 _ZNK18CTowerStatModifier9GetPierceERKf
// MATCH 0x4bbd4c _ZNK18CTowerStatModifier9GetDamageERKf
// MATCH 0x4bbd60 _ZNK18CTowerStatModifier13GetCashPerPopERKf
// MATCH 0x4bbd70 _ZNK18CTowerStatModifier19GetMotionCurveLoopsERKf
// MATCH 0x4bbd84 _ZNK18CTowerStatModifier12GetFireCountERKj
// MATCH 0x4bbd9c _ZNK18CTowerStatModifier13GetTargetModeERKi
// MATCH 0x4bbdb0 _ZNK18CTowerStatModifier13CanTargetCamoERKb
// MATCH 0x4bbdd0 _ZNK18CTowerStatModifier15CanPopAllBloonsERKb
// MATCH 0x4bbdf0 _ZNK18CTowerStatModifier10GetDisplayEP15CCompoundSprite
// MATCH 0x4bbe00 _ZNK18CTowerStatModifier14GetBaseDisplayEP15CCompoundSprite
// MATCH 0x4bbe10 _ZNK18CTowerStatModifier10HasDisplayERKb
// MATCH 0x4bbe30 _ZNK18CTowerStatModifier14IsWeaponActiveERKbiPK11CWeaponSlot
// MATCH 0x4bbeb8 _ZNK18CTowerStatModifier16IsSubtaskEnabledERKbiRK11SubtaskPath
// MATCH 0x4bc0b4 _ZNK18CTowerStatModifier17GetPlacementWidthERKf
// MATCH 0x4bc0c4 _ZNK18CTowerStatModifier18GetPlacementHeightERKf
// MATCH 0x4bc0d4 _ZN14CModifierStackC2Ev
// MATCH 0x4bc0f0 _ZN14CModifierStack3AddERK18CTowerStatModifierj
// MATCH 0x4bc210 _ZN14CModifierStack6RemoveEjj
// MATCH 0x4bc348 _ZN14CModifierStack5ClearEj
// MATCH 0x4bc3a4 _ZNK14CModifierStack7GetCostERKf
// MATCH 0x4bc454 _ZNK14CModifierStack14GetTargetRangeERKf
// MATCH 0x4bc504 _ZNK14CModifierStack12GetFireDelayERKf
// MATCH 0x4bc5b4 _ZNK14CModifierStack11GetCooldownERKf
// MATCH 0x4bc664 _ZNK14CModifierStack18GetAbilityCooldownERKf
// MATCH 0x4bc714 _ZNK14CModifierStack21GetProjectileLifetimeERKf
// MATCH 0x4bc7c4 _ZNK14CModifierStack19GetProjectileCutOffERKf
// MATCH 0x4bc874 _ZNK14CModifierStack17GetStatusDurationERKf
// MATCH 0x4bc924 _ZNK14CModifierStack19GetStatusSpeedScaleERKf
// MATCH 0x4bc9d4 _ZNK14CModifierStack21GetWeaponTargetingArcERKf
// MATCH 0x4bca84 _ZNK14CModifierStack16GetAircraftSpeedERKf
// MATCH 0x4bcb34 _ZNK14CModifierStack18GetProjectileSpeedERKf
// MATCH 0x4bcbe4 _ZNK14CModifierStack13GetCashPerPopERKf
// MATCH 0x4bcc94 _ZNK14CModifierStack15GetPoppingPowerERKf
// MATCH 0x4bcd50 _ZNK14CModifierStack9GetPierceERKf
// MATCH 0x4bce60 _ZNK14CModifierStack9GetDamageERKf
// MATCH 0x4bcf1c _ZNK14CModifierStack19GetMotionCurveLoopsERKf
// MATCH 0x4bcfd8 _ZNK14CModifierStack12GetFireCountERKj
// MATCH 0x4bd090 _ZNK14CModifierStack13GetTargetModeERKi
// MATCH 0x4bd13c _ZNK14CModifierStack13CanTargetCamoERKb
// MATCH 0x4bd1fc _ZNK14CModifierStack15CanPopAllBloonsERKb
// MATCH 0x4bd2bc _ZNK14CModifierStack10GetDisplayEP15CCompoundSprite
// MATCH 0x4bd368 _ZNK14CModifierStack14GetBaseDisplayEP15CCompoundSprite
// MATCH 0x4bd4ec _ZNK14CModifierStack14IsWeaponActiveERKbiPK11CWeaponSlot
// NEAR  0x4bd414 _ZNK14CModifierStack10HasDisplayERKb
// NEAR  0x4bd764 _ZNK14CModifierStack16IsSubtaskEnabledERKbiRK11SubtaskPath
// MATCH 0x4bda84 _ZNK14CModifierStack17GetPlacementWidthERKf
// MATCH 0x4bdb34 _ZNK14CModifierStack18GetPlacementHeightERKf
// MATCH 0x4bdbe4 _ZNK14CModifierStack18HasEnabledSubtasksEv
// MATCH 0x4bdc98 _ZNK18CTowerStatModifier18HasEnabledSubtasksEv
// MATCH 0x4bdca8 _ZNK14CModifierStack19HasDisabledSubtasksEv
// MATCH 0x4bdd5c _ZNK18CTowerStatModifier19HasDisabledSubtasksEv
// MATCH 0x4bdd6c _ZN14CModifierStack7PrepareEv
// MATCH 0x4bdd70 _ZN14CModifierStackD0Ev
// MATCH 0x4bdddc _ZN14CModifierStack7OnAddedEP10CBaseTower
// MATCH 0x4bdde0 _ZN14CModifierStack13DeleteSpritesEv
// MATCH 0x4bdde4 _ZNSt6__ndk16vectorI13SubtaskChangeNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x4be07c _ZNSt6__ndk114__split_bufferI13SubtaskChangeRNS_9allocatorIS1_EEED2Ev
// MATCH 0x4be0e8 _ZNSt6__ndk16vectorINS_3mapIj18CTowerStatModifierNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEEENS5_ISA_EEE8__appendEm
// MATCH 0x4be310 _ZNSt6__ndk16__treeINS_12__value_typeIj18CTowerStatModifierEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE25__emplace_unique_key_argsIjJRKNS_21piecewise_construct_tENS_5tupleIJRKjEEENSF_IJEEEEEENS_4pairINS_15__tree_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEEbEERKT_DpOT0_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include "status_effect.h"
#include "sprite.h"

unsigned UpgradeStateBit(unsigned char first, unsigned char second) { return 1 << (first * 5 + second); }

CTowerStatModifier::CTowerStatModifier()
    : cost(1, 0), targetRange(1, 0), fireDelay(1, 0), cooldown(1, 0), cashPerPop(1, 0), abilityCooldown(1, 0),
      projectileLifetime(1, 0), projectileCutOff(1, 0), statusDuration(1, 0), statusSpeedScale(1, 0),
      poppingPower(1, 0), doublePierceChance(0, 0), damage(1, 0), motionCurveLoops(1, 0), fireCount(1, 0),
      weaponTargetingArc(1, 0), aircraftSpeed(1, 0), projectileSpeed(1, 0), targetMode(0), placement(1, 0), display(0), baseDisplay(0), tower(0) {}

CTowerStatModifier::~CTowerStatModifier() {}

void CTowerStatModifier::OnAdded(CBaseTower *t) {
  if (t) {
    tower = t;
    if (display) {
      CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), display->def, 0);
      display = s;
      for (std::vector<CSprite *>::iterator i = s->parts.begin(); i != s->parts.end(); ++i) {
        if ((*i)->kind == 2 && static_cast<CCompoundSprite *>(*i)->timeline)
          static_cast<CCompoundSprite *>(*i)->timeline->Loop(false);
      }
    }
    if (baseDisplay) baseDisplay = new CCompoundSprite(Vec2(0, 0), baseDisplay->def, 0);
  }
}

void CTowerStatModifier::SetSubtask(const SubtaskChange &c, bool on) {
  std::vector<SubtaskChange>::iterator i = std::find(disabledSubtasks.begin(), disabledSubtasks.end(), c);
  if (i != disabledSubtasks.end()) {
    if (on) disabledSubtasks.erase(i);
  } else if (!on) {
    disabledSubtasks.push_back(c);
  }
  i = std::find(enabledSubtasks.begin(), enabledSubtasks.end(), c);
  if (i != enabledSubtasks.end()) {
    if (!on) enabledSubtasks.erase(i);
  } else if (on) {
    enabledSubtasks.push_back(c);
  }
}

void CTowerStatModifier::DeleteSprites() {
  if (display) {
    delete display;
    display = 0;
  }
  if (baseDisplay) {
    delete baseDisplay;
    baseDisplay = 0;
  }
}

float CTowerStatModifier::GetCost(const float &v) const { return cost.Apply(v); }
float CTowerStatModifier::GetTargetRange(const float &v) const { return targetRange.Apply(v); }
float CTowerStatModifier::GetFireDelay(const float &v) const { return fireDelay.Apply(v); }
float CTowerStatModifier::GetCooldown(const float &v) const { return cooldown.Apply(v); }
float CTowerStatModifier::GetAbilityCooldown(const float &v) const { return abilityCooldown.Apply(v); }
float CTowerStatModifier::GetProjectileLifetime(const float &v) const { return projectileLifetime.Apply(v); }
float CTowerStatModifier::GetStatusDuration(const float &v) const { return statusDuration.Apply(v); }
float CTowerStatModifier::GetStatusSpeedScale(const float &v) const { return statusSpeedScale.Apply(v); }
float CTowerStatModifier::GetWeaponTargetingArc(const float &v) const { return weaponTargetingArc.Apply(v); }
float CTowerStatModifier::GetAircraftSpeed(const float &v) const { return aircraftSpeed.Apply(v); }
float CTowerStatModifier::GetProjectileSpeed(const float &v) const { return projectileSpeed.Apply(v); }
unsigned CTowerStatModifier::GetPoppingPower(const float &v) const { return poppingPower.Apply(v); }
unsigned CTowerStatModifier::GetPierce(const float &v) const {
  if (doublePierceChance.scale == 0) return v;
  if (!(tower->NextRandomUnit() < doublePierceChance.scale)) return v;
  return v * 2;
}
unsigned CTowerStatModifier::GetDamage(const float &v) const { return damage.Apply(v); }
float CTowerStatModifier::GetCashPerPop(const float &v) const { return cashPerPop.Apply(v); }
unsigned CTowerStatModifier::GetMotionCurveLoops(const float &v) const { return motionCurveLoops.Apply(v); }
unsigned CTowerStatModifier::GetFireCount(const unsigned &v) const { return fireCount.Apply(v); }
int CTowerStatModifier::GetTargetMode(const int &mode) const { return targetMode ? targetMode : mode; }
bool CTowerStatModifier::CanTargetCamo(const bool &v) const { return canTargetCamo.present ? canTargetCamo.value : v; }
bool CTowerStatModifier::CanPopAllBloons(const bool &v) const {
  return canPopAllBloons.present ? canPopAllBloons.value : v;
}
CCompoundSprite *CTowerStatModifier::GetDisplay(CCompoundSprite *s) const { return display ? display : s; }
CCompoundSprite *CTowerStatModifier::GetBaseDisplay(CCompoundSprite *s) const { return baseDisplay ? baseDisplay : s; }
bool CTowerStatModifier::HasDisplay(const bool &v) const { return display ? true : v; }

struct IsSlot {
  static int slot;
  static bool Test(const SlotChange &c) { return c.first == slot; }
};
int IsSlot::slot;

bool CTowerStatModifier::IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const {
  if (!weapon || !weapon->GetWeapon()) return false;
  IsSlot::slot = slot;
  std::vector<SlotChange>::const_iterator i = std::find_if(activeWeapons.begin(), activeWeapons.end(), IsSlot::Test);
  return i != activeWeapons.end() ? i->second : v;
}

bool CTowerStatModifier::IsSubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const {
  SubtaskChange c(slot, path);
  if (std::find(disabledSubtasks.begin(), disabledSubtasks.end(), c) != disabledSubtasks.end()) return false;
  if (std::find(enabledSubtasks.begin(), enabledSubtasks.end(), c) != enabledSubtasks.end()) return true;
  return v;
}

float CTowerStatModifier::GetPlacementWidth(const float &v) const { return placement.width.Apply(v); }
float CTowerStatModifier::GetPlacementHeight(const float &v) const { return placement.height.Apply(v); }

CModifierStack::CModifierStack() : tower(0) {}

static unsigned lastId;

int CModifierStack::Add(const CTowerStatModifier &m, unsigned group) {
  if (group >= groups.size()) groups.resize(group + 1);
  ++lastId;
  groups[group][lastId] = m;
  groups[group][lastId].OnAdded(tower);
  return lastId;
}

void CModifierStack::Remove(unsigned group, unsigned id) {
  if (group < groups.size()) {
    Group &g = groups[group];
    Group::iterator i = g.find(id);
    if (i != g.end()) {
      i->second.CTowerStatModifier::DeleteSprites();
      g.erase(i);
    }
  }
}

void CModifierStack::Clear(unsigned group) {
  if (group < groups.size()) groups[group].clear();
}

#define FOLD(T, Name, Var)                                                                   \
  for (unsigned g = 0, n = groups.size(); g < n; ++g) {                                      \
    const Group &group = groups[g];                                                          \
    for (Group::const_iterator i = group.begin(); i != group.end(); ++i)                     \
      Var = i->second.Name(Var);                                                             \
  }
#define FLOAT_STAT(Name)                                                                     \
  float CModifierStack::Name(const float &v) const {                                         \
    float r = v;                                                                             \
    FOLD(float, Name, r)                                                                     \
    return r;                                                                                \
  }
#define UINT_STAT(Name)                                                                      \
  unsigned CModifierStack::Name(const float &v) const {                                      \
    float r = v;                                                                             \
    FOLD(float, Name, r)                                                                     \
    return r;                                                                                \
  }

FLOAT_STAT(GetCost)
FLOAT_STAT(GetTargetRange)
FLOAT_STAT(GetFireDelay)
FLOAT_STAT(GetCooldown)
FLOAT_STAT(GetAbilityCooldown)
FLOAT_STAT(GetProjectileLifetime)
FLOAT_STAT(GetProjectileCutOff)
FLOAT_STAT(GetStatusDuration)
FLOAT_STAT(GetStatusSpeedScale)
FLOAT_STAT(GetWeaponTargetingArc)
FLOAT_STAT(GetAircraftSpeed)
FLOAT_STAT(GetProjectileSpeed)
FLOAT_STAT(GetCashPerPop)
UINT_STAT(GetPoppingPower)
UINT_STAT(GetPierce)
UINT_STAT(GetDamage)
UINT_STAT(GetMotionCurveLoops)

unsigned CModifierStack::GetFireCount(const unsigned &v) const {
  unsigned r = v;
  FOLD(unsigned, GetFireCount, r)
  return r;
}
int CModifierStack::GetTargetMode(const int &mode) const {
  int r = mode;
  FOLD(int, GetTargetMode, r)
  return r;
}
bool CModifierStack::CanTargetCamo(const bool &v) const {
  bool r = v;
  FOLD(bool, CanTargetCamo, r)
  return r;
}
bool CModifierStack::CanPopAllBloons(const bool &v) const {
  bool r = v;
  FOLD(bool, CanPopAllBloons, r)
  return r;
}
CCompoundSprite *CModifierStack::GetDisplay(CCompoundSprite *s) const {
  FOLD(, GetDisplay, s)
  return s;
}
CCompoundSprite *CModifierStack::GetBaseDisplay(CCompoundSprite *s) const {
  FOLD(, GetBaseDisplay, s)
  return s;
}
bool CModifierStack::HasDisplay(const bool &v) const {
  bool r = v;
  FOLD(bool, HasDisplay, r)
  return r;
}
bool CModifierStack::IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const {
  bool r = v;
  for (unsigned g = 0, n = groups.size(); g < n; ++g) {
    const Group &group = groups[g];
    for (Group::const_iterator i = group.begin(); i != group.end(); ++i)
      r = i->second.IsWeaponActive(r, slot, weapon);
  }
  return r;
}
bool CModifierStack::IsSubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const {
  bool r = v;
  for (unsigned g = 0, n = groups.size(); g < n; ++g) {
    const Group &group = groups[g];
    for (Group::const_iterator i = group.begin(); i != group.end(); ++i)
      r = i->second.IsSubtaskEnabled(r, slot, path);
  }
  return r;
}
FLOAT_STAT(GetPlacementWidth)
FLOAT_STAT(GetPlacementHeight)

bool CModifierStack::HasEnabledSubtasks() const {
  for (unsigned g = 0, n = groups.size(); g < n; ++g) {
    const Group &group = groups[g];
    for (Group::const_iterator i = group.begin(); i != group.end(); ++i)
      if (i->second.HasEnabledSubtasks()) return true;
  }
  return false;
}
bool CModifierStack::HasDisabledSubtasks() const {
  for (unsigned g = 0, n = groups.size(); g < n; ++g) {
    const Group &group = groups[g];
    for (Group::const_iterator i = group.begin(); i != group.end(); ++i)
      if (i->second.HasDisabledSubtasks()) return true;
  }
  return false;
}
void CModifierStack::Prepare() {}
