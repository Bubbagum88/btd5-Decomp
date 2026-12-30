// Changes to a tower's numbers from Monkey Knowledge and buffs. Field names follow the
// keys of the JSON files, see monkey-city/docs/knowledge.md.
#pragma once
#include <vector>
#include "mc_min.h"

struct Tower;

struct StatChange {
  float Apply(float v) const { return v * scale + add; }
  float scale, add;
};
struct OptionalBool {
  bool present, value;
};

// Subtasks that a modifier turns on or off.
struct SubtaskChange {
  char pad0[0x10];
  std::vector<int> subtasks;
};

struct TowerModifier {
  ~TowerModifier();                   // 0x87d534
  bool Matches(int slot) const;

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
  char padc4[0x70];
  int selfTargetMode;                 // +0x134, 0 = no change
  OptionalBool canTargetCamo;         // +0x138
  OptionalBool canPopAllBloons;       // +0x13a
  StatChange range;                   // +0x13c, of the tower
  char pad144[8];
  unsigned upgradeMask;               // +0x14c
  unsigned long slotMask;             // +0x150
  char pad158[0x38];
  std::vector<SubtaskChange> subtaskChanges;  // +0x190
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
  float TimerDelay(float v) const;                 // 0x880a48
  float TimerRepeats(float v) const;               // 0x8810e8
  float ProjectileSpread(float v) const;           // 0x880974
  float StatusChance(float v) const;               // 0x8807cc
  float CashPerPop(const float &v) const;
  float PoppingPower(const float &v, int slot) const;
  float MaxTargets(const float &v, int slot) const;
  float Damage(const float &v) const;
  int MotionCurveLoops(const float &v) const;
  float FireCount(const float &v, int slot) const;
  unsigned Pierce(const float &v) const;
  int SelfTargetMode(const int &mode) const;
  bool CanTargetCamo(const bool &v) const;
  bool CanPopAllBloons(const bool &v) const;
  float Range(const float &v) const;  // 0x880608

  TowerModifiers();                   // 0x87e230

  std::vector<std::vector<TowerModifier> > lists;
  void *unknown18;
};
