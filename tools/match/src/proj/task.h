// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours. Offsets are from the disassembly.
#pragma once
#include "bloon.h"
#include "events.h"
#include "positionable.h"
#include "targeting_filter.h"
#include <map>
#include <string>
#include <vector>

struct TrackBounds {
  float left, right, top, bottom;
};
class CTrackScreen {
public:
  TrackBounds GetBounds(const int &side);          // 0x5c4968
};
class CGameHudScreen {
public:
  void ChangeTouchCount(int by) {
    int n = touches + by;
    touches = n > 0 ? n : 0;
  }
  char pad0[0x24c];
  int touches;                // +0x24c
};
class CScreenManager {
public:
  CGameHudScreen *Find(const std::string &name);   // 0x75d7c8
};
class CWeaponTaskManager;
class CBloonManager {
public:
  void GetBloonsInRange(Vec2 at, float range, std::vector<CBloon *> &out);  // 0x400bf4
  char pad0[0x30];
  CBloonTargetingFilter *filter;  // +0x30, of the next search
  CBloonTargetingFilter noFilter; // +0x38
};
class CScreen {
public:
  static CScreen *Get();                           // 0x7a4e2c
  static int Width() { return Get()->width; }
  static int Height() { return Get()->height; }
  static float HalfWidth() { return Get()->width / 2; }
  static float HalfHeight() { return Get()->height / 2; }
  static Vec2 Centre() { return Vec2(Width() / 2, Height() / 2); }
  static Vec2 Size() { return Vec2(Get()->width, Get()->height); }
  int width, height;
};
struct SWeaponInfo {
  char pad0[0x10];
  CBloonTargetingFilter filter;
};
class CWeaponFactory {
public:
  const SWeaponInfo *GetInfo(const unsigned long &tower, const unsigned &weapon);
};

struct BattleSystems {
  char pad0[0x38];
  CScreenManager *screens;     // +0x38
  char pad40[0x88];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  char pade8[0x58];
  CWeaponFactory *weapons[2];  // +0x140, one for each side
  char pad150[0x60];
  CTrackScreen *track;         // +0x1b0
};

struct UpgradeCounts {
  int a, b;
};
// Changes to a tower and its shots.
class CModifierStack {
public:
  CModifierStack();                                // 0x4bc0d4
  CModifierStack(const CModifierStack &o);
  virtual ~CModifierStack();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual float ProjectileSpeed(const float &v) const;     // slot 14
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual unsigned MotionCurveLoops(const float &v) const; // slot 19
  float ProjectileCutOff(const float &v) const;    // 0x4bc7c4
  std::vector<std::map<int, int> > levels;         // +0x8
  void *unknown20;
};

class CBaseTower : public CBasePositionableObject {
public:
  unsigned NextRandom();                           // 0x4b98c4
  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }
  void AddUser() { ++users; }                      // 0x4b67c8
  float GetWeaponRange();                          // 0x4b8b58
  Vec2 GetAim() const { return aim; }
  char padc8[0x34];
  int users;                  // +0xfc
  char pad100[0x40];
  CBaseTower *spotter;        // +0x140, what an aircraft came from
  char pad148[0xd4];
  Vec2 aim;                   // +0x21c, where the player points
  char pad224[0xd0];
  int GetSide() const { return side; }
  int side;                   // +0x2f4
};
class CWeapon {
public:
  char pad0[0x120];
  int shotsOut;               // +0x120
};

class CWeaponTaskMovement;
enum { kProjectileTask = 0 };
class CWeaponTask : public CBasePositionableObject {
public:
  CWeaponTask(BattleSystems *s);
  CWeaponTask(const CWeaponTask &o);
  virtual ~CWeaponTask();
  virtual CWeaponTask *Clone() const = 0;          // slot 48
  virtual void SetDirection(Vec2 d) {}
  virtual Vec2 GetDirection() const { return Vec2(1, 0); }
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction) = 0;
  virtual void SetTime(float t) {}
  virtual void Finish() { done = true; }
  virtual void Arrive() {}
  virtual void Draw() {}
  virtual CBloon **GetTarget() { return 0; }
  virtual void SetUp(CWeaponTask *child);          // slot 57
  bool CanTargetCamo() const;                      // 0x5869c8

  CWeapon *weapon;                    // +0xc8
  CBaseTower *tower;                  // +0xd0
  bool done;                          // +0xd8
  CEnabledSubtaskFilter enabled;      // +0xe0
  int kind;                           // +0x118
  unsigned layer;                     // +0x11c
  struct Source {
    struct Type {
      Type() : tower(0), weapon(0), slot(-1) {}
      unsigned long tower;
      unsigned weapon;                // +0x8
      int slot;
    };
    UpgradeCounts upgrades;
    Type type;                        // +0x8
  } source;                           // +0x120
  int pathDepth;                      // +0x138
  std::vector<int> path;              // +0x140
  BattleSystems *systems;             // +0x158
  CWeaponFactory *weapons;            // +0x160, of this side
  CModifierStack &GetModifiers() { return modifiers; }
  CWeaponTaskMovement *movement;      // +0x168
  CModifierStack modifiers;           // +0x170
  bool canTargetCamo;                 // +0x198
};

unsigned NextHitId();                 // 0x578b18
class CProjectile : public CWeaponTask, public CObserver<CTowerRemovedEvent>, public CObserver<CRoundEndedEvent> {
public:
  virtual void vf58();
  virtual void vf59();
  virtual void Hit(CBloon *bloon);                 // slot 60
  unsigned hitId;                     // +0x1c0
  char pad1c4[0x64];
  int pierce;                         // +0x228
  char pad22c[0x54];
  CBloon *target;                     // +0x280
};
