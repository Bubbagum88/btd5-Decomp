// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours. Offsets are from the disassembly.
#pragma once
#include "bloon.h"
#include "events.h"
#include "positionable.h"
#include "sprite.h"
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
class CWeaponTask;
class CProjectile;
class CWeaponTaskManager {
public:
  virtual ~CWeaponTaskManager();
  virtual void Add(CWeaponTask *task);
};
class CBloonEffects {
public:
  void AddSpark(const Vec2 &at, float degrees);    // 0x42c0f0
};
class CBloonManager {
public:
  void Collide(CProjectile *projectile);           // 0x402fb0
  void GetBloonsInRange(Vec2 at, float range, std::vector<CBloon *> &out);  // 0x400bf4
  char pad0[0x30];
  CBloonTargetingFilter *filter;  // +0x30, of the next search
  CBloonTargetingFilter noFilter; // +0x38
  char pad70[0x3060];
  CBloonEffects *effects;         // +0x30d0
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
  const SWeaponInfo *GetInfo(const unsigned long &tower, const unsigned &weapon);  // 0x3eed8c
  // Copies of the subtasks of `task` that the filter takes.
  void GetChildren(const CWeaponTask *task, std::vector<CWeaponTask *> &out, CTargetingFilter *filter);  // 0x3eebdc
};

struct SBattleMode {
  char pad0[0x80];
  int kind;                    // +0x80
};
struct BattleSystems {
  char pad0[0x38];
  CScreenManager *screens;     // +0x38
  char pad40[0x88];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  char padf0[0x50];
  CWeaponFactory *weapons[2];  // +0x140, one for each side
  char pad150[0x38];
  SBattleMode *mode;           // +0x188
  char pad190[0x20];
  CTrackScreen *track;         // +0x1b0
};

struct UpgradeCounts {
  UpgradeCounts() : first(0), second(0) {}
  UpgradeCounts &operator=(const UpgradeCounts &o) {
    first = o.first;
    second = o.second;
    return *this;
  }
  unsigned first, second;
};
// Where a subtask sits in the weapon's file.
struct SubtaskPath {
  SubtaskPath &operator=(const SubtaskPath &o) {
    depth = o.depth;
    ids = o.ids;
    return *this;
  }
  int depth;
  std::vector<int> ids;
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
  int PoppingPower(const float &v) const;          // 0x4bcc94
  int Pierce(const float &v) const;                // 0x4bcd50
  float ProjectileLifetime(const float &v) const;  // 0x4bc714
  float ProjectileCutOff(const float &v) const;    // 0x4bc7c4
  std::vector<std::map<int, int> > levels;         // +0x8
  void *unknown20;
};

class CWeapon;
class CWeaponSlot {
public:
  CWeapon *GetWeapon() const;                      // 0x4befc4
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
  char pad148[0x98];
  std::vector<CWeaponSlot *> weapons;  // +0x1e0
  char pad1f8[0x24];
  Vec2 aim;                   // +0x21c, where the player points
  char pad224[0xd0];
  int GetSide() const { return side; }
  int side;                   // +0x2f4
};
class CWeapon {
public:
  char pad0[0x5c];
  int type;                   // +0x5c
  char pad60[0x60];
  CBloon *target;             // +0xc0
  char padc8[0x58];
  int shotsOut;               // +0x120
};

class CWeaponTaskMovement;
enum { kProjectileTask = 0, kDamageTask = 2 };
class CWeaponTask : public CBasePositionableObject {
public:
  CWeaponTask(CWeaponFactory *w);                  // 0x586528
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
  SubtaskPath path;                   // +0x138
  BattleSystems *systems;             // +0x158
  CWeaponFactory *weapons;            // +0x160, of this side
  CModifierStack &GetModifiers() { return modifiers; }
  CWeaponTaskMovement *movement;      // +0x168
  CModifierStack modifiers;           // +0x170
  bool canTargetCamo;                 // +0x198
};


unsigned NextHitId();                 // 0x578b18
class CProjectile : public CWeaponTask, public CObserver<CRoundEndedEvent>, public CObserver<CTowerRemovedEvent> {
public:
  CProjectile(Vec2 at, SSpriteInfo *info, CWeaponFactory *w);         // 0x578b2c
  CProjectile(Vec2 at, SCompoundSpriteDef *def, CWeaponFactory *w);   // 0x578d14
  CProjectile(Vec2 at, SCompoundSpriteDef *def, const Vec2 &topLeft, const Vec2 &bottomRight, CWeaponFactory *w);  // 0x578f2c
  virtual ~CProjectile();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void SetDirection(Vec2 d) {
    d.Normalise();
    direction = d;
  }
  virtual Vec2 GetDirection() const { return direction; }
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Finish();
  virtual void Arrive();
  virtual void Draw();
  virtual CBloon **GetTarget() { return &target; }
  virtual void On(CRoundEndedEvent *event, bool *stop);
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  virtual void Hit(CBloon *bloon);                 // slot 60

  void GetSubtasks(const std::vector<int> &ids, std::vector<CWeaponTask *> &out);  // 0x579aa4
  void SetSprite(SSpriteInfo *info);               // 0x579c08
  void SetSprite(SCompoundSpriteDef *def);         // 0x579cd0
  void CheckImmunity(CWeaponTask *task, CBloon *bloon, bool &canPop, bool &notFrozen);  // 0x57a380
  bool HasHit(CBloon *bloon) const;                // 0x57a428
  void AddHit(int id);                             // 0x57632c, in another file

  unsigned hitId;                     // +0x1c0
  std::vector<int> hitBloons;         // +0x1c8, ids, with kHitsMOABsOnce
  std::vector<int> subtasks;          // +0x1e0, that hits fire, empty = all
  std::vector<int> endSubtasks;       // +0x1f8, that the end fires
  std::map<int, float> timesByPierce;  // +0x210, place in the animation by pierce left
  int pierce;                         // +0x228, -1 = no limit
  int hitMode;                        // +0x22c
  int passes;                         // +0x230, statuses of bloons that it does not touch
  bool endsUsedUp;                    // +0x234, when no pierce is left
  bool endsWithRound;                 // +0x235
  bool refills;                       // +0x236, at the end of a round
  bool endsWithTower;                 // +0x237
  bool endNeedsUsedUp;                // +0x238, for `endSubtasks`
  int refill;                         // +0x23c
  unsigned mostPierce;                // +0x240
  float radius;                       // +0x244
  bool spreads;                       // +0x248, random direction
  float spread;                       // +0x24c, degrees
  float turn;                         // +0x250, degrees a second, of the picture
  bool hasLifetime;                   // +0x254
  bool randomAngle;                   // +0x255, of the picture
  float lifetime;                     // +0x258
  float time;                         // +0x25c, since it was fired
  bool fixedAngle;                    // +0x260
  Vec2 last;                          // +0x264, position
  Vec2 direction;                     // +0x26c
  CSprite *sprite;                    // +0x278
  CBloon *target;                     // +0x280
  bool fixedPierce;                   // +0x288
  bool onlyTarget;                    // +0x289, passes the others
  bool hitsAfterArrival;              // +0x28a, not before
  bool arrived;                       // +0x28b
  bool loops;                         // +0x28c, the animation
  std::vector<CWeaponTask *> children;  // +0x290, for a hit
};
enum { kHitsMOABsOnce = 1, kHitsOnArrival = 4 };

// Takes bloons until it has had `most` RBE, then gives that to its collectable subtask. Boss bloons and MOABs pass.
class CRBELimitedProjectile : public CProjectile {
public:
  CRBELimitedProjectile(const Vec2 &at, SSpriteInfo *info, CWeaponFactory *w);        // 0x57b0fc
  CRBELimitedProjectile(const Vec2 &at, SCompoundSpriteDef *def, CWeaponFactory *w);  // 0x57b13c
  virtual ~CRBELimitedProjectile();
  virtual CWeaponTask *Clone() const;
  virtual void Finish();
  virtual void Hit(CBloon *bloon);

  unsigned most;                      // +0x2a8, RBE
  unsigned taken;                     // +0x2ac
};

class CApplyDamageTask : public CWeaponTask {
public:
  virtual ~CApplyDamageTask();
  unsigned damageTypes;               // +0x19c
};
class CCollectableTask : public CWeaponTask {
public:
  virtual ~CCollectableTask();
  char pad19c[0x18];
  struct Range {
    Range(float l, float m) : least(l), most(m) {}
    float least, most;
  };
  Range moneyRange;                   // +0x1b4
};
