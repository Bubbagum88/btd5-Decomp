// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours.
#pragma once
#include "status_effect.h"
#include <set>
#include <vector>

// Where the shots of a CMultiFireTask come from and go.
class CFirePattern {
public:
  virtual ~CFirePattern();
  virtual CFirePattern *Clone() const;
  virtual void vf3();
  virtual void vf4();
  virtual void Start(CWeaponTask *task, CBloon *bloon, Vec2 &at, Vec2 &direction);
  virtual void Update(const float &dt);
};

enum { kProjectileTask = 0, kStatusEffectTask = 3 };

class CWeaponTask : public CBasePositionableObject {
public:
  CWeaponTask();                                   // 0xa42294
  CWeaponTask(const CWeaponTask &o);               // 0xa423f8
  virtual ~CWeaponTask();                          // 0xa428ac
  virtual void Update(const float &dt) {}
  virtual CWeaponTask *Clone() const = 0;          // slot 48
  virtual void vf49() {}
  virtual Vec2 GetDirection() const { return Vec2(1, 0); }
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction) = 0;
  virtual void vf52() {}
  virtual void Finish() { done = true; }
  virtual void vf54() {}
  virtual void vf55() {}
  virtual void *vf56() { return 0; }
  virtual void SetUp(CWeaponTask *child);          // slot 57, 0xa42ba8

  void SetWeapon(CWeapon *w);                      // 0xa42860
  void SetTower(CBaseTower *t);                    // 0xa42868
  bool CanTargetCamo() const;                      // 0xa42c38

  CWeapon *weapon;                    // +0xc8
  CBaseTower *tower;                  // +0xd0
  bool done;                          // +0xd8
  CEnabledSubtaskFilter enabled;      // +0xe0
  int kind;                           // +0x118
  int unknown11c;
  struct Source {
    Source() : unknown0(0), type(0), level(0), unknown14(-1) {}
    unsigned long unknown0;
    unsigned long type;               // +0x8
    int level;                        // +0x10
    int unknown14;
  } source;                           // +0x120
  struct Unknown138 {
    Unknown138() : unknown0(0) {}
    int unknown0;
    std::vector<int> unknown8;
  } unknown138;                       // +0x138
  BattleSystems *systems;             // +0x158
  CFirePattern *pattern;              // +0x160
  TowerModifiers modifiers;           // +0x168
  bool canTargetCamo;                 // +0x188
};

class CApplyStatusEffectTask : public CWeaponTask {
public:
  unsigned long flag;                 // +0x190, of the effect
  float duration;                     // +0x198
  char pad19c[0x14];
  int spreads;                        // +0x1b0
};

class CApplyDamageTask : public CWeaponTask {
public:
  CApplyDamageTask();                              // 0xa2cc74
  virtual ~CApplyDamageTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  unsigned damageTypes;               // +0x18c
  unsigned damage;                    // +0x190
  float ceramicScale;                 // +0x194
  float moabScale;                    // +0x198
  CBloonTargetingFilter targets;      // +0x1a0
};

class CMultiFireTask : public CWeaponTask {
public:
  CMultiFireTask();                                // 0xa3a644
  virtual ~CMultiFireTask();                       // 0xa3a6cc
  virtual CWeaponTask *Clone() const;
  virtual void Update(const float &dt);
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void Shoot(CBloon *bloon, Vec2 at, Vec2 direction, unsigned shots);              // 0xa3ae3c
  CBloon *NextTarget();                            // 0xa3b4b8

  float arc;                          // +0x18c, degrees, below 0 = `angle` and `step` stay
  float angle;                        // +0x190
  float step;                         // +0x194, from one shot to the next
  unsigned count;                     // +0x198, shots left
  float interval;                     // +0x19c, between two shots, 0 or less = all at once
  bool aims;                          // +0x1a0, `angle` is from the direction of fire
  bool retargets;                     // +0x1a1, each shot has another target
  bool sharesHits;                    // +0x1a2, one bloon takes one of the shots
  unsigned hitId;                     // +0x1a4
  float time;                         // +0x1a8, since the last shot
  CBloon *target;                     // +0x1b0
  Vec2 direction;                     // +0x1b8
  std::vector<Vec2> muzzles;          // +0x1c0
  std::vector<float> muzzleAngles;    // +0x1d8
  bool muzzlesAim;                    // +0x1f0
  std::set<CBloon *> targeted;        // +0x1f8
  std::vector<CWeaponTask *> children;  // +0x210
};

class CProjectile : public CWeaponTask {
public:
  char pad18c[0x24];
  unsigned hitId;                     // +0x1b0
  std::vector<unsigned> hitBloons;    // +0x1b8
};

class CWeaponTaskManager {
public:
  virtual ~CWeaponTaskManager();
  virtual void Add(CWeaponTask *task);
};

class CWeaponFactory {
public:
  // The tasks under `task` in the weapon's tree.
  void GetChildren(const CWeaponTask *task, std::vector<CWeaponTask *> &out, void *unknown);  // 0x6f7cb0
};
