// Changes to a tower's numbers from Monkey Knowledge and buffs. Field names follow the
// keys of the JSON files, see monkey-city/docs/knowledge.md.
#pragma once
#include <vector>
#include "mc_min.h"

struct Tower;

struct StatChange {
  StatChange() {}
  StatChange(float s, float a) : scale(s), add(a) {}
  float Apply(float v) const { return v * scale + add; }
  void Set(const StatChange &o) {
    scale = o.scale;
    add = o.add;
  }
  float scale, add;
};
struct OptionalBool {
  void Set(bool p, bool v) {
    present = p;
    value = v;
  }
  bool present, value;
};

// Where a subtask sits in a weapon: the index in each level of its tasks.
struct SubtaskPath {
  SubtaskPath() : weapon(0) {}
  explicit SubtaskPath(unsigned w) : weapon(w) { indices.reserve(5); }
  void Append(const std::vector<int> &all) {
    for (std::vector<int>::const_iterator i = all.begin(), end = all.end(); i != end; ++i) indices.push_back(*i);
  }
  bool operator==(const SubtaskPath &o) const {
    size_t n = indices.size();
    if (n != o.indices.size()) return false;
    for (size_t i = 0; i < n; ++i)
      if (indices[i] != o.indices[i]) return false;
    return true;
  }
  unsigned weapon;                    // type
  std::vector<unsigned> indices;
};
// A subtask that a modifier turns on or off.
struct SubtaskChange {
  SubtaskChange() {}
  SubtaskChange(int s, const SubtaskPath &p) {
    slot = s;
    path = p;
  }
  bool operator==(const SubtaskChange &o) const { return slot == o.slot && path == o.path; }
  int slot;
  SubtaskPath path;                   // +0x8
};

// Both OptionalBools of a modifier.
struct ModifierFlags {
  char changesCamo, camo, changesPopAll, popAll;
};

struct PlacementRect {
  PlacementRect() {}
  PlacementRect(float l, float r, float b, float t) : left(l), right(r), top(t), bottom(b) {}
  float left, right, top, bottom;
};

struct TowerModifier {
  TowerModifier();                    // 0x87d4a0
  TowerModifier &operator=(const TowerModifier &o);  // 0x6f06ec
  ~TowerModifier();                   // 0x87d534
  bool Matches(int slot) const;
  bool SubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const;  // 0x87dfac
  void SetSubtask(const SubtaskChange &subtask, bool on);  // 0x87d740
  void SetSlot(int slot, bool on);    // 0x87d708
  // What the modifier makes of a value.
  float Cost(const float &v) const;                 // 0x87dcb0
  float TargetRange(const float &v, int slot) const;  // 0x87dd18
  float FireDelay(const float &v) const;            // 0x87dd8c
  float Cooldown(const float &v, int slot) const;   // 0x87ddf4
  float AbilityCooldown(const float &v) const;      // 0x87de68
  float PoppingPower(const float &v, int slot) const;  // 0x87ded0
  float CashPerPop(const float &v) const;           // 0x87df44
  ModifierFlags GetFlags() const { return reinterpret_cast<const ModifierFlags &>(canTargetCamo); }
  const ModifierFlags &Flags() const { return reinterpret_cast<const ModifierFlags &>(canTargetCamo); }
  ModifierFlags &Flags() { return reinterpret_cast<ModifierFlags &>(canTargetCamo); }

  int pad0;
  StatChange cost;                  // +0x4
  StatChange targetRange;           // +0xc
  StatChange fireDelay;             // +0x14
  StatChange cooldown;              // +0x1c
  StatChange baseWeaponCooldown;    // +0x24
  StatChange cashPerPop;            // +0x2c
  StatChange abilityCooldown;       // +0x34
  StatChange projectileLifetime;    // +0x3c
  StatChange projectileCutOff;      // +0x44
  StatChange projectileRadius;      // +0x4c
  StatChange ceramicScale;          // +0x54
  StatChange ceramicDamage;         // +0x5c
  StatChange moabScale;             // +0x64
  StatChange statusDuration;        // +0x6c
  StatChange statusSpeedScale;      // +0x74
  StatChange poppingPower;          // +0x7c
  StatChange maxTargets;            // +0x84
  StatChange doublePierceChance;    // +0x8c
  StatChange damage;                // +0x94
  StatChange motionCurveLoops;      // +0x9c
  StatChange fireCount;             // +0xa4
  StatChange weaponTargetingArc;    // +0xac
  StatChange aircraftSpeed;         // +0xb4
  StatChange projectileSpeed;       // +0xbc
  StatChange towerDuration;         // +0xc4
  StatChange removeStatusChance;    // +0xcc
  StatChange sacrificeScale;        // +0xd4
  StatChange angleVariation;        // +0xdc
  StatChange timerFireTime;         // +0xe4
  StatChange costScale;             // +0xec
  StatChange cooldownScale;         // +0xf4
  StatChange cashPerPopScale;       // +0xfc
  StatChange collectableMoney;      // +0x104
  StatChange collectableHealth;     // +0x10c
  StatChange totalAmmo;             // +0x114
  StatChange interestMultiplier;    // +0x11c
  StatChange numLoops;              // +0x124
  StatChange animationLoops;        // +0x12c
  int selfTargetMode;                 // +0x134, 0 = no change
  OptionalBool canTargetCamo;         // +0x138
  OptionalBool canPopAllBloons;       // +0x13a
  union {
    StatChange range;                 // +0x13c, 0x880608 changes a tower's footprint with it
    PlacementRect placement;          // +0x13c, what the JSON files set
  };
  unsigned upgradeMask;               // +0x14c
  unsigned long slotMask;             // +0x150
  class CCompoundSprite *sprite;      // +0x158, on the tower
  class CCompoundSprite *base;        // +0x160, below the tower
  unsigned long slotsOn;              // +0x168, bit per weapon slot
  unsigned long slotsOff;             // +0x170
  std::vector<SubtaskChange> enabledSubtasks;   // +0x178
  std::vector<SubtaskChange> disabledSubtasks;  // +0x190
  const Tower *tower;                 // +0x1a8, null = any tower
};

// One list per source.
class TowerModifiers {
public:
  float Cost(const float &v) const;
  float TargetRange(const float &v, int slot) const;
  float FireDelay(const float &v) const;
  float Cooldown(const float &v, int slot) const;
  float BaseWeaponCooldown(const float &v) const;
  float AbilityCooldown(const float &v) const;
  float ProjectileLifetime(const float &v) const;
  float ProjectileCutOff(const float &v) const;
  float ProjectileRadius(const float &v) const;
  float CeramicScale(float v, int slot) const;
  float CeramicDamage(float v, int slot) const;
  float MoabScale(const float &v, int slot) const;
  float StatusDuration(const float &v, int slot) const;
  float StatusSpeedScale(const float &v, int slot) const;
  float WeaponTargetingArc(const float &v) const;
  float AircraftSpeed(const float &v) const;
  float ProjectileSpeed(const float &v) const;
  float CashPerPop(const float &v) const;
  float TowerDuration(float v) const;
  float RemoveStatusChance(float v) const;
  float SacrificeScale(float v) const;
  float AngleVariation(float v) const;
  float TimerFireTime(float v) const;
  float CollectableMoney(float v) const;
  float CollectableHealth(float v) const;
  float TotalAmmo(float v) const;
  float InterestMultiplier(float v) const;
  float CostScale(float v) const;
  float CooldownScale(float v) const;
  float CashPerPopScale(float v) const;
  float NumLoops(float v) const;
  int AnimationLoops(float v) const;
  bool SubtaskEnabled(const bool &v, int slot, const SubtaskPath &path) const;
  bool SlotEnabled(const bool &v, unsigned index, const class CWeaponSlot *slot) const;  // 0x8802d4
  int Add(const TowerModifier &m, unsigned list);   // 0x87e23c, returns its id
  void Remove(unsigned list, int id);               // 0x87e440
  void Clear(unsigned list);                        // 0x87e540
  bool EnablesSubtasks() const;
  bool DisablesSubtasks() const;
  float PoppingPower(const float &v, int slot) const;
  float MaxTargets(const float &v, int slot) const;
  float Damage(const float &v) const;
  int MotionCurveLoops(const float &v) const;
  float FireCount(const float &v, int slot) const;
  unsigned Pierce(const float &v) const;
  int SelfTargetMode(const int &mode) const;
  bool CanTargetCamo(const bool &v) const;
  bool CanPopAllBloons(const bool &v) const;
  float Footprint(const float &v) const;  // 0x880608

  // The last list and modifier that has one wins.
  class CCompoundSprite *GetSprite(class CCompoundSprite *s) const;  // 0x880038
  class CCompoundSprite *GetBase(class CCompoundSprite *s) const;    // 0x880110, drawn below the tower
  bool SkipsFirstFrame(const bool &v) const;         // 0x8801e8
  void Prepare();                     // 0x8813b4, empty
  TowerModifiers();                   // 0x87e230

  std::vector<std::vector<TowerModifier> > lists;
  class CBaseTower *tower;            // +0x18
};
