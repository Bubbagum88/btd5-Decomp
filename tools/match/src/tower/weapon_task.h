// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours.
#pragma once
#include "path.h"
#include "map.h"
#include "status_effect.h"
#include "../loaders/projectile_skin.h"
#include <boost/random/linear_congruential.hpp>
#include <boost/shared_ptr.hpp>
#include <list>
#include <map>
#include <set>
#include <vector>

class CWeaponTaskMovement;
enum {
  kProjectileTask = 0, kDamageTask = 2, kStatusEffectTask = 3, kEffectTask = 8, kTextEffectTask = 9, kCollectableTask = 0xd,
  kTowerModifierTask = 0xf, kSacrificeTask = 0x11, kAddChildSpriteTask = 0x12, kRBEProjectileTask = 0x1f
};

unsigned NextHitId();                 // 0xa3be8c, for CBloon::WasHitBy

class CWeaponTask : public CBasePositionableObject {
public:
  explicit CWeaponTask(CWeaponFactory *f);            // 0x586528
  CWeaponTask(const CWeaponTask &o);               // 0x586600
  virtual ~CWeaponTask();                          // 0x586828
  virtual void Update(const float &dt) {}
  virtual CWeaponTask *Clone() const = 0;          // slot 48
  virtual void SetDirection(Vec2 d) {}
  virtual Vec2 GetDirection() const { return Vec2(1, 0); }
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction) = 0;
  virtual void SetTime(float t) {}
  virtual void Finish() { done = true; }
  virtual void Arrive() {}
  virtual void Draw() {}
  virtual CBloon **GetTarget() { return 0; }
  virtual void SetUp(CWeaponTask *child);          // slot 57, 0x586934

  void SetWeapon(CWeapon *w);                      // 0x5867d0
  void SetTower(CBaseTower *t);                    // 0x5867d8
  bool CanTargetCamo() const;                      // 0x5869c8
  void SetSystems(BattleSystems *s) { systems = s; }
  SubtaskPath GetPath() const { return path; }
  // Calls through this one go through the vtable.
  const CModifierStack &GetModifiers() const { return modifiers; }

  CWeapon *weapon;                    // +0xc8
  CBaseTower *tower;                  // +0xd0
  bool done;                          // +0xd8
  CEnabledSubtaskFilter enabled;      // +0xe0
  int kind;                           // +0x118
  unsigned layer;                     // +0x11c, a bit: when it is drawn
  // Where the task is from.
  struct Source {
    struct Type {
      Type() : tower(0), weapon(0), slot(-1) {}
      Type(unsigned long t, unsigned w) : tower(t), weapon(w), slot(-1) {}
      unsigned long tower;
      unsigned weapon;                // +0x8
      int slot;
    };
    Source() {}
    Source(unsigned long t, unsigned w) : type(t, w) {}
    UpgradeCounts upgrades;
    Type type;                        // +0x8
  } source;                           // +0x120
  SubtaskPath path;                   // +0x138, where it sits in the weapon's file
  BattleSystems *systems;             // +0x158
  CWeaponFactory *factory;            // +0x160, of the player of the tower
  CWeaponTaskMovement *movement;      // +0x168
  CModifierStack modifiers;           // +0x170
  bool canTargetCamo;                 // +0x198
};

// Puts an effect on a bloon.
class CApplyStatusEffectTask : public CWeaponTask {
public:
  explicit CApplyStatusEffectTask(CWeaponFactory *f);
  virtual ~CApplyStatusEffectTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  long flag;                          // +0x1a0, of the effect
  float duration;                     // +0x1a8
  float interval;                     // +0x1ac
  float glueTime;                     // +0x1b0, since its last damage
  int layers;                         // +0x1b4
  float speed;                        // +0x1b8
  float bossSpeed;                    // +0x1bc
  int spreads;                        // +0x1c0, of viral frost
  float chance;                       // +0x1c4, of the way back to the start of the track
  int unknown1b8;
  bool flag1bc, flag1bd;
  int when;                           // +0x1d0, the weapon of the effect fires
  int weaponDelay;                    // +0x1d4
  float mostAge;                      // +0x1d8, of a bloon that can be sabotaged, below 0 = any
  float range;                        // +0x1dc
  unsigned damage;                    // +0x1e0, of the shredder
  bool allLayers;                     // +0x1e4
  CBloonTargetingFilter targets;      // +0x1e8
  bool force;                         // +0x220
};

class CApplyDamageTask : public CWeaponTask {
public:
  explicit CApplyDamageTask(CWeaponFactory *f);
  virtual ~CApplyDamageTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  unsigned damageTypes;               // +0x19c
  unsigned damage;                    // +0x1a0
  CBloonTargetingFilter targets;      // +0x1a8
};

class CMultiFireTask : public CWeaponTask {
public:
  explicit CMultiFireTask(CWeaponFactory *f);
  virtual ~CMultiFireTask();
  virtual CWeaponTask *Clone() const;
  virtual void Update(const float &dt);
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual CBloon **GetTarget() { return &target; }
  void Shoot(CBloon *bloon, Vec2 at, Vec2 direction, unsigned shots);
  CBloon *NextTarget();

  float angle;                        // +0x19c, degrees
  float step;                         // +0x1a0, from one shot to the next
  unsigned count;                     // +0x1a4, shots left
  float interval;                     // +0x1a8, between two shots, 0 or less = all at once
  bool aims;                          // +0x1ac, `angle` is from the direction of fire
  bool retargets;                     // +0x1ad, each shot has another target
  bool sharesHits;                    // +0x1ae, one bloon takes one of the shots
  unsigned hitId;                     // +0x1b0
  float time;                         // +0x1b4, since the last shot
  CBloon *target;                     // +0x1b8
  Vec2 direction;                     // +0x1c0
  std::vector<Vec2> muzzles;          // +0x1c8
  std::vector<float> muzzleAngles;    // +0x1e0
  bool muzzlesAim;                    // +0x1f8
  std::set<CBloon *> targeted;        // +0x200
  std::vector<CWeaponTask *> children;  // +0x218
};

class CAddChildSprite : public CWeaponTask {
public:
  explicit CAddChildSprite(CWeaponFactory *f);
  virtual ~CAddChildSprite();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void SetSprite(SCompoundSpriteDef *def);

  CCompoundSprite *sprite;            // +0x1a0
};

class CChangeSubtaskEnabledTask : public CWeaponTask {
public:
  explicit CChangeSubtaskEnabledTask(CWeaponFactory *f);
  virtual ~CChangeSubtaskEnabledTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  std::vector<int> enable;            // +0x1a0
  std::vector<int> disable;           // +0x1b8
};

// Moves on to the tower's next weapon.
class CEnableNextWeaponSlotTask : public CWeaponTask {
public:
  explicit CEnableNextWeaponSlotTask(CWeaponFactory *f);
  virtual ~CEnableNextWeaponSlotTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  bool wraps;                         // +0x199, from the last weapon to the first
  bool disablesThis;                  // +0x19a
  int unknown18c;
};

class CEnableWeaponSlotTask : public CWeaponTask {
public:
  explicit CEnableWeaponSlotTask(CWeaponFactory *f);
  virtual ~CEnableWeaponSlotTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  bool enable;                        // +0x199
  unsigned slot;                      // +0x19c
};

class CRedeployTowerTask : public CWeaponTask {
public:
  explicit CRedeployTowerTask(CWeaponFactory *f);
  virtual ~CRedeployTowerTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
};

// Money or lives that lie on the map until someone takes them: bananas.
class CCollectableTask : public CWeaponTask {
public:
  CCollectableTask(SSpriteInfo *info, CWeaponFactory *f);          // 0x56b3c4
  CCollectableTask(SCompoundSpriteDef *def, CWeaponFactory *f);    // 0x56b4a4
  CCollectableTask(SCompoundSpriteDef *def, const CCollectableTask &o);  // 0x56b5b4
  CCollectableTask(const CCollectableTask &o);                     // 0x56b73c
  virtual ~CCollectableTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
  bool CanCollect() const;                         // 0x56b948
  bool IsOwn() const;                              // 0x56b968, of this player
  void SetSprite(SSpriteInfo *info);               // 0x56b994
  void SetSprite(SCompoundSpriteDef *def);         // 0x56b9a8
  void Collect();                                  // 0x56bdfc
  void ShowGain();                                 // 0x56bfc8

  CSprite *sprite;                    // +0x1a0
  CSprite *unknown1a8;
  unsigned money;                     // +0x1b0
  struct Range {
    Range(float l, float m) : least(l), most(m) {}
    float least, most;
  };
  Range moneyRange;                   // +0x1b4
  float moneyScale;                   // +0x1bc
  unsigned lives;                     // +0x1c0
  Range livesRange;                   // +0x1c4
  float livesScale;                   // +0x1cc
  unsigned monkeyMoney;               // +0x1d0
  Range monkeyMoneyRange;             // +0x1d4
  float monkeyMoneyScale;             // +0x1dc
  float lifetime;                     // +0x1e0, 0 or less = no limit
  float time;                         // +0x1e4
  float unknown1e8;
  bool toBank;                        // +0x1ec, the money goes to the weapon at once
  bool monkeyMoneyOfWeapon;           // +0x1ed, how much, the weapon says
  bool givesAgent;                    // +0x1ee
  bool unknown1ef;                    // no task may fetch it
  bool touchFetches;                  // +0x1f0, though: a task that follows the finger
  bool moves;                         // +0x1f1
  bool ready;                         // +0x1f2, can be taken
  bool takesItself;                   // +0x1f3, at the end of its life
  float growth;                       // +0x1f4, added to `moneyScale` when it is taken in time
  bool loops;                         // +0x1f8, the animation
};

// Fetches the nearest collectable in range, for the tower or for the player's finger.
class CCollectCollectableTask : public CWeaponTask {
public:
  explicit CCollectCollectableTask(CWeaponFactory *f);
  virtual ~CCollectCollectableTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Finish();
  CCollectableTask *Find();
  bool Pull(const float &dt);  // true = it is here

  CCollectableTask *target;           // +0x1a0
  Vec2 to;                            // +0x1a8
  float speed;                        // +0x1b0
  float radius;                       // +0x1b4
  std::vector<int> enable;            // +0x1b8, weapons of the tower
  bool addsPop;                       // +0x1d0
  float delay;                        // +0x1d4
  float time;                         // +0x1d8
  bool followsTouch;                  // +0x1dc
};

class CFont;
class CTextObject;
// A text that goes up from what was collected.
class CTextEffectTask : public CWeaponTask {
public:
  explicit CTextEffectTask(CWeaponFactory *f);
  CTextEffectTask(const CTextEffectTask &o);
  virtual ~CTextEffectTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void SetTime(float t);
  virtual void Draw();
  std::string FillIn(const std::string &s) const;
  void SetUpText(boost::shared_ptr<CFont> font, const std::string &s, const CColour &colour);
  void SetIcon(const std::string &texture, const std::string &sprite);
  void SetText(const std::string &s);
  void SetFade(bool on, float time, bool eases, float delay);

  CTextObject *text;                  // +0x1a0
  boost::shared_ptr<CFont> font;      // +0x1a8
  CSprite *icon;                      // +0x1b8
  std::string format;                 // +0x1c0, %time% = the time
  float time;                         // +0x1d8
  bool fades;                         // +0x1dc
  bool easesOut;                      // +0x1dd
  float fadeTime;                     // +0x1e0
  float faded;                        // +0x1e4, seconds
  float untilFade;                    // +0x1e8
  float fadeDelay;                    // +0x1ec
};

// Shows an animation, at a place or on a tower, and can fire when it ends.
class CEffectTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  CEffectTask(SCompoundSpriteDef *def, CWeaponFactory *f);
  CEffectTask(SSpriteInfo *info, CWeaponFactory *f);
  virtual ~CEffectTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Finish();
  virtual void Draw();
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  void SetPlace(Vec2 p);
  void SetSprite(SCompoundSpriteDef *def);
  void SetSprite(SSpriteInfo *info);
  void SetSprite(SCompoundSpriteDef *def, Vec2 topLeft, Vec2 bottomRight);

  CSprite *sprite;                    // +0x1b0
  float duration;                     // +0x1b8
  Vec2 place;                         // +0x1bc
  float size;                         // +0x1c4
  float start;                        // +0x1c8, time in the animation
  int times;                          // +0x1cc, that it is shown
  bool loops;                         // +0x1d0
  bool turns;                         // +0x1d1, to the direction of the shot
  bool atPlace;                       // +0x1d2
  bool onTower;                       // +0x1d3
  CBaseTower *target;                 // +0x1d8
  short sound;                        // +0x1e0
};

class CChangeTerrainTask : public CWeaponTask,
                           public CObserver<CTowerRemovedEvent>,
                           public CObserver<CTowerSpawnedEvent> {
public:
  explicit CChangeTerrainTask(CWeaponFactory *f);
  virtual ~CChangeTerrainTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Finish();
  virtual void Draw();
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  virtual void On(CTowerSpawnedEvent *event, bool *stop);
  void Change(const Vec2 &at);
  void FireAt(CBaseTower *t);

  float radius;                       // +0x1c0
  int terrain;                        // +0x1c4
  Vec2 size;                          // +0x1c8
  bool isArea;                        // +0x1d0, `size`, else `radius`
  CMap *map;                          // +0x1d8
  CMapMaskModifier *modifier;         // +0x1e0
  bool unknown1d8;
};

struct FlightPath : public SGraphNode {
  FlightPath() { flags = 0; }
};
class CLaunchAircraftTask : public CWeaponTask {
public:
  explicit CLaunchAircraftTask(CWeaponFactory *f);
  virtual ~CLaunchAircraftTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void End();
  void Launch(CAircraft *a);
  void FireChildren(CBloon *bloon, Vec2 at, Vec2 direction);
  void MakePath(FlightPath &p);

  std::string type;                   // +0x1a0
  Vec2 place;                         // +0x1b8
  bool atPlace;                       // +0x1c0, else where the shot starts
  int path;                           // +0x1c4
  bool spreads;                       // +0x1c8, evenly on the path with those that fly already
  bool reloads;                       // +0x1c9
  struct Area {
    Area(const Vec2 &x, const Vec2 &y) : x(x), y(y) {}
    Vec2 x, y;                        // from, to
  };
  std::vector<Area> points;           // +0x1d0, a path through a random point of each
  bool ownPath;                       // +0x1e8
  int most;                           // +0x1ec, at once, -1 = no limit
  bool homing;                        // +0x1f0
  boost::random::minstd_rand0 random;  // +0x1f4, seeds the aircraft
};

class CGameScreen;
class COverclockTowerTask : public CWeaponTask {
public:
  explicit COverclockTowerTask(CWeaponFactory *f);
  virtual ~COverclockTowerTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  CGameScreen *screen;                // +0x1a0
  bool picked;                        // +0x1a8
  Vec2 at;                            // +0x1ac, of the picked tower
};

class CRestoreAmmoTask : public CWeaponTask {
public:
  explicit CRestoreAmmoTask(CWeaponFactory *f);
  virtual ~CRestoreAmmoTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void Restore(CBaseTower *t);

  bool ofCarrier;                     // +0x199, the tower that an aircraft came from
  int amount;                         // +0x19c
  bool spreads;                       // +0x1a0, one by one over the weapons that aren't full
  bool oneSlot;                       // +0x1a1, only `slot`
  unsigned slot;                      // +0x1a4
};

class CRemoveStatusEffectTask : public CWeaponTask {
public:
  explicit CRemoveStatusEffectTask(CWeaponFactory *f);
  virtual ~CRemoveStatusEffectTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  unsigned flags;                     // +0x19c
};

class CResetPopCountTask : public CWeaponTask {
public:
  explicit CResetPopCountTask(CWeaponFactory *f);
  virtual ~CResetPopCountTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
};

class CTowerBoostTask : public CWeaponTask {
public:
  explicit CTowerBoostTask(CWeaponFactory *f);
  virtual ~CTowerBoostTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
};

// The Bloon Trap.
class CTrapBloonTask : public CWeaponTask {
public:
  explicit CTrapBloonTask(CWeaponFactory *f);
  virtual ~CTrapBloonTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  bool traps;                         // +0x199
};

class CAreaOfEffectTask : public CWeaponTask {
public:
  explicit CAreaOfEffectTask(CWeaponFactory *f);
  virtual ~CAreaOfEffectTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);

  float radius;                       // +0x19c
  float duration;                     // +0x1a0
  float time;                         // +0x1a4, until the task ends
  unsigned maxTargets;                // +0x1a8, 0 = no limit, not set by the constructor
  bool rangeModifiers;                // +0x1ac
  bool hitsHidden;                    // +0x1ad
};

// Damage that goes from bloon to bloon until none is left.
class CDamageSpreadTask : public CWeaponTask {
public:
  explicit CDamageSpreadTask(CWeaponFactory *f);
  virtual ~CDamageSpreadTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  void Spread(std::vector<CBloon *> &bloons);

  float radius;                       // +0x19c
  unsigned most;                      // +0x1a0, of targets, unused
  unsigned damageTypes;               // +0x1a4
  unsigned damage;                    // +0x1a8
  float bossScale;                    // +0x1ac
};

class CRayIntersectionTask : public CWeaponTask {
public:
  explicit CRayIntersectionTask(CWeaponFactory *f);
  virtual ~CRayIntersectionTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
};

// Fires its subtasks at every bloon that enters.
class CBloonSpawnedEventWeaponTask : public CWeaponTask, public CObserver<CBloonSpawnedEvent> {
public:
  explicit CBloonSpawnedEventWeaponTask(CWeaponFactory *f);
  virtual ~CBloonSpawnedEventWeaponTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual CBloon **GetTarget();
  virtual void On(CBloonSpawnedEvent *event, bool *stop);

  bool active;                        // +0x1b0
  float time;                         // +0x1b4, left
  CBloon *target;                     // +0x1b8
  std::vector<CWeaponTask *> children;  // +0x1c0
};

// Makes the weapon ready again when the tower it made last goes away.
class CResetCooldownWeaponTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  explicit CResetCooldownWeaponTask(CWeaponFactory *f);
  virtual ~CResetCooldownWeaponTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void On(CTowerRemovedEvent *event, bool *stop);

  CBaseTower *made;                   // +0x1b0
};

// Fires at a random place around a point: at the track, where a tower fits, or anywhere.
class CRandomFireTask : public CWeaponTask {
public:
  explicit CRandomFireTask(CWeaponFactory *f);
  virtual ~CRandomFireTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual CBloon **GetTarget() { return &target; }
  Vec2 RandomOffset(float most);
  void Shoot();

  CBloon *target;                     // +0x1a0
  bool onTrack;                       // +0x1a8
  bool forTower;                      // +0x1a9, where a tower of `towerType` fits
  bool exact;                         // +0x1aa, at `most` and not up to it
  unsigned long towerType;            // +0x1b0
  bool startsThere;                   // +0x1b8, the shot starts at the place and doesn't fly to it
  float radius;                       // +0x1bc
  float least;                        // +0x1c0
  float minDelay, maxDelay;           // +0x1c4
  float delay;                        // +0x1cc
  Vec2 from;                          // +0x1d0
  boost::random::minstd_rand0 random;  // +0x1d8
};

// Fires its subtasks when the time is up.
class CTimerFireTask : public CWeaponTask {
public:
  explicit CTimerFireTask(CWeaponFactory *f);
  CTimerFireTask(const CTimerFireTask &o);
  virtual ~CTimerFireTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
  virtual CBloon **GetTarget() { return &target; }
  virtual void SetSprite(SCompoundSpriteDef *def);

  std::vector<SSpriteInfo *> frames;  // +0x1a0
  float delay;                        // +0x1b8
  float time;                         // +0x1bc, left
  Vec2 direction;                     // +0x1c0
  CBloon *target;                     // +0x1c8
  CSprite *sprite;                    // +0x1d0
  int frame;                          // +0x1d8
  int spriteKind;                     // +0x1dc, 0 = frames, 1 = compound
  bool repeats;                       // +0x1e0
  int times;                          // +0x1e4
  int timesLeft;                      // +0x1e8
};

// Class of the functions that all shots share; hits what is in its way.
class CProjectile : public CWeaponTask,
                    public CObserver<CRoundEndedEvent>,
                    public CObserver<CTowerRemovedEvent> {
public:
  CProjectile(Vec2 at, SSpriteInfo *info, CWeaponFactory *f);
  CProjectile(Vec2 at, SCompoundSpriteDef *def, CWeaponFactory *f);
  CProjectile(Vec2 at, SCompoundSpriteDef *def, const Vec2 &topLeft, const Vec2 &bottomRight, CWeaponFactory *f);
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
  virtual void Hit(CBloon *bloon);

  void GetSubtasks(const std::vector<unsigned> &ids, std::vector<CWeaponTask *> &out);
  void SetSprite(SSpriteInfo *info);
  void SetSprite(SCompoundSpriteDef *def);
  void CheckImmunity(CWeaponTask *task, CBloon *bloon, bool &canPop, bool &notFrozen);
  bool HasHit(CBloon *bloon) const;
  float GetRadius() const { return radius; }
  Vec2 GetLast() const { return last; }

  unsigned hitId;                     // +0x1c0
  void AddHitBloon(unsigned id) { hitBloons.push_back(id); }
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
  unsigned mostPierce;                     // +0x240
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

// Takes whole bloons and what is in them until it has had enough of them, then gives the cash they were worth
// through its subtasks. MOABs pass.
class CRBELimitedProjectile : public CProjectile {
public:
  CRBELimitedProjectile(const Vec2 &at, SSpriteInfo *info, CWeaponFactory *f);
  CRBELimitedProjectile(const Vec2 &at, SCompoundSpriteDef *def, CWeaponFactory *f);
  virtual ~CRBELimitedProjectile();
  virtual CWeaponTask *Clone() const;
  virtual void Finish();
  virtual void Hit(CBloon *bloon);

  unsigned most;                      // +0x2a8, RBE
  unsigned taken;                     // +0x2ac

};

// A line through points, each with a width.
class CThickLines : public CBasePositionableObject {
public:
  CThickLines(const Vec2 &at, const CColour &colour);  // 0xc8e8b0
  virtual ~CThickLines();                              // 0xc8eaac
  virtual void Draw(int pass);                         // 0xc8f844
  virtual void lines48();
  virtual void lines49();
  virtual void lines50();
  virtual void lines51();
  virtual void lines52();
  virtual void lines53();
  virtual void lines54();
  virtual void SetTexture(CTexture *t) { texture = t; }
  void Add(const Vec2 &at, const float &width);        // 0xc8eb94
  void Clear();                                        // 0xc8ebf4
  void Build();                                        // 0xc8e97c
  void SetInfo(SSpriteInfo *i) { info = i; }
  void SetColour(const CColour &colour);               // 0xc8ec1c, of the built line

  struct Point {
    Vec2 at;
    unsigned colour;
    float width;
  };
  char padc8[0x20];
  CTexture *texture;                  // +0xe8
  char padf0[0x18];
  unsigned colour;                    // +0x108
  int unknown10c;
  std::vector<Point> points;          // +0x110
  void *unknown128, *unknown130;
  SSpriteInfo *info;                  // +0x148
};

// Lightning that jumps from bloon to bloon.
class CChainWeaponTask : public CWeaponTask {
public:
  // An end of the lightning that can still jump.
  struct Link {
    Link() : time(0), jumps(0), at(0, 0), bloon(0), line(0) {}
    float time;
    int jumps;                        // +0x14, left
    Vec2 at;                          // +0x18
    CBloon *bloon;                    // +0x20, unused
    CThickLines *line;                // +0x28
  };

  explicit CChainWeaponTask(CWeaponFactory *f);
  virtual ~CChainWeaponTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Finish();
  virtual void Draw();

  void Jump(Link *from);
  void AddLine(Vec2 from, Vec2 to, CBloon *bloon, CThickLines *line);
  void Hit(CBloon *bloon, Link *from, Vec2 at);
  bool HasHit(const CBloon *bloon) const {
    unsigned n = hitBloons.size();
    for (unsigned i = 0; i < n; ++i)
      if (hitBloons[i] == bloon->id) return true;
    return false;
  }

  std::list<Link *> links;            // +0x1a0
  std::list<CThickLines *> lines;     // +0x1b8
  int chains;                         // +0x1d0, that start at the first bloon
  int jumps;                          // +0x1d4
  float range;                        // +0x1d8, of a jump
  int unknown1cc, unknown1d0;
  unsigned hitId;                     // +0x1e4
  CSprite *sprite;                    // +0x1e8
  float unknown1e0, unknown1e4;
  float fade;                         // +0x1f8, seconds left
  std::vector<unsigned> hitBloons;         // +0x200, ids
  std::vector<CWeaponTask *> children;  // +0x218
  int state;                          // +0x230, 0 = jumps, 1 = fades
};

// A projectile on a line. It holds on to one bloon and fires its subtasks at that one when it arrives.
class CHarpoon : public CProjectile {
public:
  CHarpoon(const Vec2 &at, SSpriteInfo *info, CWeaponFactory *f);
  CHarpoon(const Vec2 &at, SCompoundSpriteDef *def, CWeaponFactory *f);
  CHarpoon(const Vec2 &at, SCompoundSpriteDef *def, const Vec2 &topLeft, const Vec2 &bottomRight, CWeaponFactory *f);
  virtual ~CHarpoon();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Arrive();
  virtual void Draw();
  virtual void Hit(CBloon *bloon);

  Vec2 start;                         // +0x2a8, where the line begins
  CBloon *caught;                     // +0x2b0
  CThickLines line;                   // +0x2b8
};

// Takes the towers around and turns on weapons of its own tower by what they cost.
class CSacrificeTask : public CWeaponTask {
public:
  explicit CSacrificeTask(CWeaponFactory *f);
  virtual ~CSacrificeTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
  void DisableWeapons();
  void RestartSprite();
  void EnableWeapons();
  void SetSprite(SCompoundSpriteDef *def) {
    if (sprite) {
      delete sprite;
      sprite = 0;
    }
    sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
  }

  unsigned worth[5];                  // +0x19c, of the towers taken, by group
  CCompoundSprite *sprite;            // +0x1b0
};

// Makes a tower next to its own, or gives the player one to place.
class CCreateTowerTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  explicit CCreateTowerTask(CWeaponFactory *f);
  virtual ~CCreateTowerTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  void FireAt(const Vec2 &at);

  unsigned long towerType;            // +0x1b0
  CBaseTower *made;                   // +0x1b8
  bool hasDuration;                   // +0x1c0
  float duration;                     // +0x1c4, seconds left
  bool hasSource;                     // +0x1c8, goes when its tower goes
  bool copiesUpgrades;                // +0x1c9
  CColour colour;                     // +0x1cc
};

// Changes the numbers of the towers around as long as its own tower stands.
class CApplyTowerModifierTask : public CWeaponTask,
                                public CObserver<CTowerUpgradedEvent>,
                                public CObserver<CTowerSpawnedEvent>,
                                public CObserver<CTowerRemovedEvent>,
                                public CObserver<CTowerMovedEvent> {
public:
  explicit CApplyTowerModifierTask(CWeaponFactory *f);
  CApplyTowerModifierTask(const CApplyTowerModifierTask &o);
  virtual ~CApplyTowerModifierTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, Vec2 at, Vec2 direction);
  virtual void Draw();
  virtual void On(CTowerUpgradedEvent *event, bool *stop);
  virtual void On(CTowerSpawnedEvent *event, bool *stop);
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  virtual void On(CTowerMovedEvent *event, bool *stop);

  void Apply(CBaseTower *t);
  void FireAt(const Vec2 &at);
  void RemoveAll();
  bool Reaches(CBaseTower *t);
  void RemoveFrom(CBaseTower *t);

  float duration;                     // +0x1e0, 0 or less = no limit
  float time;                         // +0x1e4
  int towersLeft;                     // +0x1e8, -1 = no limit
  bool ownTower;                      // +0x1ec
  bool newTowers;                     // +0x1ed, that are placed later
  bool movedTowers;                   // +0x1ee
  float range;                        // +0x1f0
  float width, height;                // +0x1f4
  bool isArea;                        // +0x1fc
  bool endsWithUpgrade;               // +0x1fd, of its tower
  bool endsWithTargetMode;            // +0x1fe, when it changes
  int targetMode;                     // +0x200
  CTowerStatModifier modifier;             // +0x208
  int list;                           // +0x318, 0 = the towers only work out their numbers again
  CTowerTargetingFilter filter;       // +0x320
  // What was added to which tower: list and id.
  std::map<CBaseTower *, std::vector<std::pair<int, int> > > applied;  // +0x358
  bool atPlace;                       // +0x370, around where it was fired and not around its tower
  bool notOwnTower;                   // +0x371
  bool replaces;                      // +0x372, all others of the list
};

class CWeaponTaskManager : public ObjectManager<CWeaponTask *> {
public:
  CWeaponTaskManager();                            // 0x7758d4
  virtual void Add(CWeaponTask *task);
  virtual void Remove(CWeaponTask *task);
  virtual void Clear();
  virtual void Update(const float &dt);
  void DrawLayers(unsigned layers);                // 0x775e04
  void ForgetGoneTargets();                        // 0x775e60
  void GetInRange(int kind, const Vec2 &at, float radius, std::vector<CWeaponTask *> &out) const;  // 0x775eb4

  std::vector<CWeaponTask *> added;                // +0x38, during an update
  bool updating;                                   // +0x50
};

// The weapon of the Bloonchipper: it keeps the bloons it takes in.
class CBloonStore : public CWeapon,
                    public CObserver<CBloonEscapedEvent>,
                    public CObserver<CBloonPoppedEvent>,
                    public CObserver<CBloonLeftStoreEvent> {
public:
  CBloonStore(BattleSystems *s, CWeaponFactory *f);          // 0x8e6828
  virtual ~CBloonStore();
  virtual CWeapon *Clone() const;                  // 0x8e7678
  virtual void SetTower(CBaseTower *t, bool observe);
  virtual bool Update(const float &dt);
  virtual void Draw();
  virtual void DrawRange();
  virtual void Fire();
  virtual bool CanFire(CBloon *b);
  virtual void On(CBloonEscapedEvent *event, bool *stop);
  virtual void On(CBloonPoppedEvent *event, bool *stop);
  virtual void On(CBloonLeftStoreEvent *event, bool *stop);
  char pad1d8[0x18];
  unsigned size;                      // +0x200, BloonStoreCap
};

// A weapon has a tree of tasks: the children are what a task starts.
struct WeaponTaskNode {
  WeaponTaskNode() : task(0), parent(0) {}
  ~WeaponTaskNode();                                         // 0x7032b8
  void SetPath(const SubtaskPath &p);                        // 0x7033dc
  WeaponTaskNode *Find(const SubtaskPath &p);                // 0x7035bc
  WeaponTaskNode *FindKind(int kind);                        // 0x703718
  WeaponTaskNode *Clone(WeaponTaskNode *under) const;        // 0x703780

  SubtaskPath path;
  CWeaponTask *task;                  // +0x30
  WeaponTaskNode *parent;             // +0x38
  std::vector<WeaponTaskNode *> children;  // +0x40
};
// What a weapon's file holds.
struct SWeaponInfo {
  SWeaponInfo() : weapon(0), tasks(0) {}
  CWeapon *weapon;                    // the weapons of towers are copies of it
  WeaponTaskNode *tasks;              // +0x18
  CBloonTargetingFilter filter;       // +0x20
  WeaponTaskNode *upgraded[5][5];     // +0x58, the tasks after so many upgrades of each path, made when first needed
  std::vector<json_spirit::mArray> upgrades[2];  // +0x120, of the tasks
  SWeaponInfo *Clone() const;                                // 0x3f9f54
};

class CWeaponFactory : public CBaseFactory<SWeaponInfo, CWeapon>, public CFlagStringConvertor {
public:
  CWeaponFactory(DataPtr shared);                                                              // 0x387eb0
  virtual SWeaponInfo *Create(const json_spirit::mObject &object);
  virtual CWeapon *Instantiate(SWeaponInfo *info, int id);

  void ApplyUpgrade(CWeapon *weapon, const json_spirit::mObject &changes, unsigned path);      // 0x7018a4, in the binary
  SWeaponInfo *GetInfo(const unsigned long &tower, const unsigned &weapon);                    // 0x6f7f5c
  using CBaseFactory<SWeaponInfo, CWeapon>::GetInfo;
  // The tasks under `task` in the weapon's tree.
  void GetTasks(CWeapon *weapon, std::vector<CWeaponTask *> &out);                       // 0x3ee644
  void Prepare(CWeapon *weapon);                                                               // 0x702474, unused here
  void GetChildren(const CWeaponTask *task, std::vector<CWeaponTask *> &out,
                   const CEnabledSubtaskFilter *enabled);                                      // 0x6f7cb0
  // The tasks under `path` in the tree for `source`. Only the enabled ones, or all if null.
  void GetTasks(const CWeaponTask::Source &source, const SubtaskPath &path, std::vector<CWeaponTask *> &out,
                const CEnabledSubtaskFilter *enabled);                                         // 0x6f7a24
  // Turns subtasks on and off as the modifiers say.
  static void EnableSubtasks(const CModifierStack &modifiers, CEnabledSubtaskFilter &enabled, int slot, SubtaskPath path);  // 0x3ee370
  void ReadTasks(json_spirit::mArray tasks, WeaponTaskNode *under);                            // 0x6f6e50
  void ReadTask(const json_spirit::mObject &object, WeaponTaskNode *node, bool isUpgrade, unsigned operation);  // 0x6f8854
  CWeaponTaskMovement *ReadMovement(CWeaponTaskMovement *old, unsigned operation);             // 0x700110
  void FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet);  // 0x6fff88
  void UpgradeTasks(json_spirit::mArray &changes, WeaponTaskNode *tasks, const CWeaponTask::Source &source);  // 0x6f815c
  // What a weapon can and can't aim at.
  unsigned ReadTargetingFilter(const json_spirit::mObject &object, CTargetingFilter &filter, int mode);  // 0x3ee02c
  void UseSkin(CSprite *sprite, const SkinSprites &skins);                                     // 0x3edaa0
  void UseSkin(WeaponTaskNode *node, const SkinSprites &skins);                                // 0x3ede6c
  void SetSkin(SProjectileSkinInfo *s);                                                       // 0x3f9704
  void RemoveSkin();                                                                           // 0x3f9a80
  CWeaponFactory *Clone(CGameSystemPointers *s, bool ownInfos) const;                          // 0x3fa4d0
  // The same systems, as the towers know them.
  BattleSystems *Battle() const { return (BattleSystems *)systems; }

  bool unknowna0;                     // +0xa0
  std::map<std::string, SpriteName> replaced;  // +0xa8, what the skin took the place of, by its new name
  SProjectileSkinInfo *skin;          // +0xc0
};
