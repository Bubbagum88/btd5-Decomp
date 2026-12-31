// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours. Offsets are from the disassembly.
#pragma once
#include "bloon.h"
#include "events.h"
#include "geometry.h"
#include "object_manager.h"
#include "positionable.h"
#include "sprite.h"
#include "targeting_filter.h"
#include <map>
#include <boost/random/linear_congruential.hpp>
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
class CWeaponTaskManager : public ObjectManager<CWeaponTask *> {
public:
  CWeaponTaskManager();
  virtual ~CWeaponTaskManager() {}
  virtual void Add(CWeaponTask *task);
  virtual void Remove(CWeaponTask *task);
  virtual void Clear();
  virtual void Update(const float &dt);
  void DrawLayers(unsigned layers);
  void ForgetGoneTargets();
  void GetInRange(int kind, const Vec2 &at, float radius, std::vector<CWeaponTask *> &out) const;

  std::vector<CWeaponTask *> added;   // +0x28, while the others are updated
  bool updating;                      // +0x40
};
class CBloonEffects {
public:
  void AddSpark(const Vec2 &at, float degrees);    // 0x42c0f0
};
class CBloonManager {
public:
  static void ForgetGone(CBloon **bloon);          // 0x403450, no bloon when it is gone
  void Collide(CProjectile *projectile);           // 0x402fb0
  void GetBloonsInRange(Vec2 at, float range, std::vector<CBloon *> &out);  // 0x400bf4
  char pad0[0x30];
  CBloon *FindFirst();                             // 0x40069c
  CBloon *FindLast(const Vec2 &at, float range);   // 0x3ffe5c
  CBloon *FindClosest(Vec2 at, float range);       // 0x4008a4
  CBloon *FindStrongest();                         // 0x4011b4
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

class CPath;
class CBaseTower;
class CAircraftManager;
class CTowerManager;
class CTowerFactory;
// Ground that something stands on, or is about to.
class CMapMaskModifier {
public:
  virtual ~CMapMaskModifier();
  char pad8[0x28];
};
class CCircleMapMaskModifier : public CMapMaskModifier {
public:
  CCircleMapMaskModifier(const Vec2 &at, float radius, int ground);        // 0x555aa0
  float radius;                       // +0x30
};
class CAreaMapMaskModifier : public CMapMaskModifier {
public:
  CAreaMapMaskModifier(const Vec2 &at, const Vec2 &size, int ground);      // 0x555d10
  Vec2 size;                          // +0x30
};
class CMap {
public:
  Vec2 KeepInside(const Vec2 &at) const;           // 0x456b70
  void AddModifier(CMapMaskModifier *m);           // 0x4563a0
  void RemoveModifier(CMapMaskModifier *m);        // 0x4574cc
  bool IsOutside(const Vec2 &at, float radius) const;  // 0x4569b4
};

class CInput {
public:
  bool Has(unsigned finger, unsigned what) const;  // 0x7af2d0
  Vec2 GetPoint(unsigned finger, unsigned which) const;  // 0x7af2e8, at most 5 fingers
  bool unknown7afd58() const;                      // +0x54 is 1
};
struct SBattleMode {
  char pad0[0x80];
  int kind;                    // +0x80
  char pad84[0x124];
  int side;                    // +0x1a8, of this player
};
struct BattleSystems {
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[8];
  CInput *input;               // +0x18
  char pad20[0x18];
  CScreenManager *screens;     // +0x38
  char pad40[0x88];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  CTowerManager *towers;       // +0xf0
  char padf8[0x10];
  CAircraftManager *aircraft;  // +0x108
  char pad110[0x28];
  CTowerFactory *towerTypes;   // +0x138
  CWeaponFactory *weapons[2];  // +0x140, one for each side
  char pad150[0x38];
  SBattleMode *mode;           // +0x188
  char pad190[8];
  CMap *map;                   // +0x198
  char pad1a0[0x10];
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
  std::vector<unsigned> ids;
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
  virtual float TargetRange(const float &v) const;         // slot 5
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual float AircraftSpeed(const float &v) const;       // slot 13
  virtual float ProjectileSpeed(const float &v) const;     // slot 14
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual unsigned MotionCurveLoops(const float &v) const; // slot 19
  bool CanTargetCamo(const bool &v) const;         // 0x4bd13c
  float PlacementSize(const float &v) const;       // 0x4bda84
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

struct AimList {
  struct Aim {
    Aim(int i, Vec2 o) : id(i), offset(o) {}
    int id;
    Vec2 offset;
  };
  char pad0[0x18];
  std::vector<Aim> aims;              // +0x18
  std::vector<Aim> homes;             // +0x30, where aircraft stay
};
class CBaseTower : public CBasePositionableObject,
                   public CObserver<CBloonEscapedEvent>,
                   public CObserver<CTowerRemovedEvent> {
public:
  CBaseTower();                                    // 0x4b67e8
  virtual ~CBaseTower();                           // 0x4b6b50
  virtual void Update(const float &dt);            // 0x4b7da0
  virtual void OnRemoved();                        // slot 48
  virtual int GetPops() const;                     // 0x4b77f0, slot 49
  virtual void SetPops(int n) { pops = n; }        // slot 50
  virtual void AddPops(int n, CBloon *bloon);      // 0x4b718c, slot 51
  virtual void On(CBloonEscapedEvent *event, bool *stop);  // 0x4b9594
  virtual void On(CTowerRemovedEvent *event, bool *stop);  // 0x4b77f8
  virtual void SendAim(AimList &out);              // 0x4b976c, slot 54

  void Start();                                    // 0x4b74f4
  void Finish();                                   // 0x4b6e84
  void Draw();                                // 0x4b8f20
  void ShowRange(bool show);                       // 0x4b793c
  void AddMade(CBaseTower *t);                     // 0x4b9238
  void SetSystems(BattleSystems *s);               // 0x4b7840
  PlaceRect GetPlace() const;                      // 0x4b9190
  void RemoveMade(CBaseTower *t);                  // 0x4b934c
  Vec2 GetMuzzle() const;                          // 0x4b7cec
  unsigned NextRandom();                           // 0x4b98c4
  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }
  void AddUser();                                  // 0x4b67c8
  void RemoveUser();                               // 0x4b67d8
  float GetWeaponRange();                          // 0x4b8b58
  const CModifierStack &GetModifiers() const { return modifiers; }
  Vec2 GetAim() const { return aim; }
  bool CanTargetCamo() const { return modifiers.CanTargetCamo(canTargetCamo); }
  float GetWidth() const { return modifiers.PlacementSize(width); }
  float GetHeight() const { return modifiers.PlacementSize(height); }

  unsigned seed;              // +0xe8, of `random`
  char padec[4];
  BattleSystems *systems;     // +0xf0
  char padf8[4];
  int users;                  // +0xfc
  int towerId;                // +0x100
  char pad104[4];
  unsigned long type;         // +0x108
  char pad110[4];
  bool active;                // +0x114
  std::vector<CBaseTower *> made;  // +0x118, aircraft that it sent out
  int pops;                   // +0x130
  bool unknown134;            // +0x134
  char pad135[2];
  bool unknown137;            // +0x137, off while a Chinook carries it
  char pad138[8];
  CBaseTower *spotter;        // +0x140, what an aircraft came from
  char pad148[0x3c];
  bool removed;               // +0x184
  char pad185[0x1b];
  CModifierStack modifiers;   // +0x1a0
  char pad1c8[6];
  bool isRound;               // +0x1ce
  float radius;               // +0x1d0
  float width, height;        // +0x1d4
  std::vector<CWeaponSlot *> weapons;  // +0x1e0
  char pad1f8[4];
  int targetMode;             // +0x1fc
  char pad200[0x18];
  bool canTargetCamo;         // +0x218
  bool turns;                 // +0x219, points where it flies or shoots
  Vec2 aim;                   // +0x21c, where the player points
  char pad224[0xc4];
  boost::random::minstd_rand random;    // +0x2e8
  char pad2ec[8];
  int GetSide() const { return side; }
  int side;                   // +0x2f4
};
class CWeapon {
public:
  void StartReload();         // 0x531730
  void AddTask(CWeaponTask *task);     // 0x531f48
  void RemoveTask(CWeaponTask *task);  // 0x5320c8
  float GetTargetRange() const { return tower->GetModifiers().TargetRange(range); }
  char pad0[0x50];
  CBaseTower *tower;          // +0x50
  char pad58[4];
  int type;                   // +0x5c
  char pad60[0x60];
  CBloon *target;             // +0xc0
  char padc8[0x58];
  int shotsOut;               // +0x120
  char pad124[0x4c];
  float range;                // +0x170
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
  CProjectile(Vec2 at, SCompoundSprite *def, CWeaponFactory *w);   // 0x578d14
  CProjectile(Vec2 at, SCompoundSprite *def, const Vec2 &topLeft, const Vec2 &bottomRight, CWeaponFactory *w);  // 0x578f2c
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

  void GetSubtasks(const std::vector<unsigned> &ids, std::vector<CWeaponTask *> &out);  // 0x579aa4
  void SetSprite(SSpriteInfo *info);               // 0x579c08
  void SetSprite(SCompoundSprite *def);         // 0x579cd0
  void CheckImmunity(CWeaponTask *task, CBloon *bloon, bool &canPop, bool &notFrozen);  // 0x57a380
  bool HasHit(CBloon *bloon) const;                // 0x57a428
  void AddHit(int id);                             // 0x57632c, in another file

  unsigned hitId;                     // +0x1c0
  std::vector<unsigned> hitBloons;         // +0x1c8, ids, with kHitsMOABsOnce
  std::vector<unsigned> subtasks;          // +0x1e0, that hits fire, empty = all
  std::vector<unsigned> endSubtasks;       // +0x1f8, that the end fires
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
  CRBELimitedProjectile(const Vec2 &at, SCompoundSprite *def, CWeaponFactory *w);  // 0x57b13c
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
