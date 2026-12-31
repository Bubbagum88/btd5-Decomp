// Changes to a tower's numbers: villages, specialty buildings, the lab, premiums, abilities.
// Class names are in the binary, member names follow the keys of the JSON files.
// Rules: btd5/docs/mechanics/modifiers.md.
#pragma once
#include <map>
#include <vector>
#include "mc_min.h"

class CBaseTower;
class CWeaponSlot;
class CCompoundSprite;

struct StatChange {
  StatChange() {}
  StatChange(float s, float a) : scale(s), add(a) {}
  StatChange &operator=(const StatChange &o) {
    scale = o.scale;
    add = o.add;
    return *this;
  }
  float Apply(float v) const { return v * scale + add; }
  float scale, add;
};
struct PlacementChange {
  PlacementChange(float s, float a) : width(s, a), height(s, a) {}
  PlacementChange(float ws, float wa, float hs, float ha) : width(ws, wa), height(hs, ha) {}
  StatChange width, height;
};
struct OptionalBool {
  OptionalBool() : present(false), value(false) {}
  OptionalBool(bool p, bool v) : present(p), value(v) {}
  OptionalBool &operator=(const OptionalBool &o) {
    present = o.present;
    value = o.value;
    return *this;
  }
  bool present, value;
};

// Where a subtask sits in a weapon: the index in each level of its tasks.
struct SubtaskPath {
  SubtaskPath() : weapon(0) {}
  explicit SubtaskPath(unsigned w) : weapon(w) { indices.reserve(5); }
  bool operator==(const SubtaskPath &o) const {
    if (indices.size() != o.indices.size()) return false;
    for (size_t i = 0; i < indices.size(); ++i)
      if (indices[i] != o.indices[i]) return false;
    return true;
  }
  unsigned weapon;                    // type
  std::vector<unsigned> indices;      // +0x8
};
// A subtask that a modifier turns on or off.
struct SubtaskChange {
  SubtaskChange(int s, const SubtaskPath &p) : slot(s) { path = p; }
  bool operator==(const SubtaskChange &o) const { return slot == o.slot && path == o.path; }
  int slot;
  SubtaskPath path;                   // +0x8
};
typedef std::pair<int, bool> SlotChange;

// What a modifier and a list of modifiers have in common.
class IStatModifier {
public:
  virtual ~IStatModifier() {}
  virtual void OnAdded(CBaseTower *t) = 0;
  virtual void DeleteSprites() = 0;
  virtual float GetCost(const float &v) const = 0;
  virtual float GetTargetRange(const float &v) const = 0;
  virtual float GetFireDelay(const float &v) const = 0;
  virtual float GetCooldown(const float &v) const = 0;
  virtual float GetProjectileLifetime(const float &v) const = 0;
  virtual float GetAbilityCooldown(const float &v) const = 0;
  virtual float GetStatusDuration(const float &v) const = 0;
  virtual float GetStatusSpeedScale(const float &v) const = 0;
  virtual float GetWeaponTargetingArc(const float &v) const = 0;
  virtual float GetAircraftSpeed(const float &v) const = 0;
  virtual float GetProjectileSpeed(const float &v) const = 0;
  virtual float GetCashPerPop(const float &v) const = 0;
  virtual unsigned GetPoppingPower(const float &v) const = 0;
  virtual unsigned GetPierce(const float &v) const = 0;
  virtual unsigned GetDamage(const float &v) const = 0;
  virtual unsigned GetMotionCurveLoops(const float &v) const = 0;
  virtual unsigned GetFireCount(const unsigned &v) const = 0;
  virtual int GetTargetMode(const int &mode) const = 0;
  virtual bool CanTargetCamo(const bool &v) const = 0;
  virtual bool CanPopAllBloons(const bool &v) const = 0;
  virtual CCompoundSprite *GetDisplay(CCompoundSprite *s) const = 0;
  virtual CCompoundSprite *GetBaseDisplay(CCompoundSprite *s) const = 0;
  virtual bool HasDisplay(const bool &v) const = 0;
  virtual bool IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const = 0;
  virtual bool IsSubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const = 0;
  virtual float GetPlacementWidth(const float &v) const = 0;
  virtual float GetPlacementHeight(const float &v) const = 0;
  virtual bool HasEnabledSubtasks() const = 0;
  virtual bool HasDisabledSubtasks() const = 0;
};

class CTowerStatModifier : public IStatModifier {
public:
  CTowerStatModifier();                            // 0x4bb528
  virtual ~CTowerStatModifier();                   // 0x4bb5b0
  virtual void OnAdded(CBaseTower *t);             // copies its sprites
  virtual void DeleteSprites();
  virtual float GetCost(const float &v) const;
  virtual float GetTargetRange(const float &v) const;
  virtual float GetFireDelay(const float &v) const;
  virtual float GetCooldown(const float &v) const;
  virtual float GetProjectileLifetime(const float &v) const;
  virtual float GetAbilityCooldown(const float &v) const;
  virtual float GetStatusDuration(const float &v) const;
  virtual float GetStatusSpeedScale(const float &v) const;
  virtual float GetWeaponTargetingArc(const float &v) const;
  virtual float GetAircraftSpeed(const float &v) const;
  virtual float GetProjectileSpeed(const float &v) const;
  virtual float GetCashPerPop(const float &v) const;
  virtual unsigned GetPoppingPower(const float &v) const;
  virtual unsigned GetPierce(const float &v) const;
  virtual unsigned GetDamage(const float &v) const;
  virtual unsigned GetMotionCurveLoops(const float &v) const;
  virtual unsigned GetFireCount(const unsigned &v) const;
  virtual int GetTargetMode(const int &mode) const;
  virtual bool CanTargetCamo(const bool &v) const;
  virtual bool CanPopAllBloons(const bool &v) const;
  virtual CCompoundSprite *GetDisplay(CCompoundSprite *s) const;
  virtual CCompoundSprite *GetBaseDisplay(CCompoundSprite *s) const;
  virtual bool HasDisplay(const bool &v) const;
  virtual bool IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const;
  virtual bool IsSubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const;
  virtual float GetPlacementWidth(const float &v) const;
  virtual float GetPlacementHeight(const float &v) const;
  virtual bool HasEnabledSubtasks() const { return !enabledSubtasks.empty(); }
  virtual bool HasDisabledSubtasks() const { return !disabledSubtasks.empty(); }

  void SetSubtask(const SubtaskChange &c, bool on);  // 0x4bb774
  float GetProjectileCutOff(const float &v) const { return projectileCutOff.Apply(v); }

  StatChange cost;                    // +0x8
  StatChange targetRange;             // +0x10
  StatChange fireDelay;               // +0x18
  StatChange cooldown;                // +0x20
  StatChange cashPerPop;              // +0x28
  StatChange abilityCooldown;         // +0x30
  StatChange projectileLifetime;      // +0x38
  StatChange projectileCutOff;        // +0x40
  StatChange statusDuration;          // +0x48
  StatChange statusSpeedScale;        // +0x50
  StatChange poppingPower;            // +0x58
  StatChange doublePierceChance;      // +0x60, only the first
  StatChange damage;                  // +0x68
  StatChange motionCurveLoops;        // +0x70
  StatChange fireCount;               // +0x78
  StatChange weaponTargetingArc;      // +0x80
  StatChange aircraftSpeed;           // +0x88
  StatChange projectileSpeed;         // +0x90
  int targetMode;                     // +0x98, 0 = no change
  OptionalBool canTargetCamo;         // +0x9c
  OptionalBool canPopAllBloons;       // +0x9e
  PlacementChange placement;          // +0xa0
  CCompoundSprite *display;           // +0xb0, on the tower
  CCompoundSprite *baseDisplay;       // +0xb8, below it
  std::vector<SlotChange> activeWeapons;        // +0xc0
  std::vector<SubtaskChange> enabledSubtasks;   // +0xd8
  std::vector<SubtaskChange> disabledSubtasks;  // +0xf0
  CBaseTower *tower;                  // +0x108
};

// One map per source, in the order in which they are applied.
class CModifierStack : public IStatModifier {
public:
  CModifierStack();                                // 0x4bc0d4
  virtual ~CModifierStack() {}                     // 0x4b6ab8
  virtual void OnAdded(CBaseTower *t) {}
  virtual void DeleteSprites() {}
  virtual float GetCost(const float &v) const;
  virtual float GetTargetRange(const float &v) const;
  virtual float GetFireDelay(const float &v) const;
  virtual float GetCooldown(const float &v) const;
  virtual float GetProjectileLifetime(const float &v) const;
  virtual float GetAbilityCooldown(const float &v) const;
  virtual float GetStatusDuration(const float &v) const;
  virtual float GetStatusSpeedScale(const float &v) const;
  virtual float GetWeaponTargetingArc(const float &v) const;
  virtual float GetAircraftSpeed(const float &v) const;
  virtual float GetProjectileSpeed(const float &v) const;
  virtual float GetCashPerPop(const float &v) const;
  virtual unsigned GetPoppingPower(const float &v) const;
  virtual unsigned GetPierce(const float &v) const;
  virtual unsigned GetDamage(const float &v) const;
  virtual unsigned GetMotionCurveLoops(const float &v) const;
  virtual unsigned GetFireCount(const unsigned &v) const;
  virtual int GetTargetMode(const int &mode) const;
  virtual bool CanTargetCamo(const bool &v) const;
  virtual bool CanPopAllBloons(const bool &v) const;
  virtual CCompoundSprite *GetDisplay(CCompoundSprite *s) const;
  virtual CCompoundSprite *GetBaseDisplay(CCompoundSprite *s) const;
  virtual bool HasDisplay(const bool &v) const;
  virtual bool IsWeaponActive(const bool &v, int slot, const CWeaponSlot *weapon) const;
  virtual bool IsSubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const;
  virtual float GetPlacementWidth(const float &v) const;
  virtual float GetPlacementHeight(const float &v) const;
  virtual bool HasEnabledSubtasks() const;
  virtual bool HasDisabledSubtasks() const;

  int Add(const CTowerStatModifier &m, unsigned group);  // 0x4bc0f0, returns its id
  void Remove(unsigned group, unsigned id);        // 0x4bc210
  void Prepare();                                  // 0x4bdd6c, empty
  void Clear(unsigned group);                      // 0x4bc348
  float GetProjectileCutOff(const float &v) const;  // 0x4bc7c4
  void Copied();                                   // 0x4bdd6c, empty, called after a task got its own copy

  typedef std::map<unsigned, CTowerStatModifier> Group;
  std::vector<Group> groups;          // +0x8
  CBaseTower *tower;                  // +0x20
};
