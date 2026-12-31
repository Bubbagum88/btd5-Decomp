// What weapons do: a weapon has a tree of tasks, and firing makes copies of them. Class names are
// in the binary, member names are ours.
#pragma once
#include "path.h"
#include "map.h"
#include "status_effect.h"
#include <boost/random/linear_congruential.hpp>
#include <boost/shared_ptr.hpp>
#include <list>
#include <map>
#include <set>
#include <vector>

class CWeaponTaskMovement;
enum { kProjectileTask = 0, kDamageTask = 2, kStatusEffectTask = 3, kTextEffectTask = 9, kCollectableTask = 0xd };

unsigned NextHitId();                 // 0xa3be8c, for CBloon::WasHitBy

class CWeaponTask : public CBasePositionableObject {
public:
  CWeaponTask();                                   // 0xa42294
  CWeaponTask(const CWeaponTask &o);               // 0xa423f8
  virtual ~CWeaponTask();                          // 0xa428ac
  virtual void Update(const float &dt) {}
  virtual CWeaponTask *Clone() const = 0;          // slot 48
  virtual void SetDirection(CVec2 d) {}
  virtual CVec2 GetDirection() const { return CVec2(1, 0); }
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction) = 0;
  virtual void SetTime(float t) {}
  virtual void Finish() { done = true; }
  virtual void Arrive() {}
  virtual void Draw() {}
  virtual CBloon **GetTarget() { return 0; }
  virtual void SetUp(CWeaponTask *child);          // slot 57, 0xa42ba8

  void SetWeapon(CWeapon *w);                      // 0xa42860
  void SetTower(CBaseTower *t);                    // 0xa42868
  bool CanTargetCamo() const;                      // 0xa42c38
  void SetSystems(BattleSystems *s) { systems = s; }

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
      unsigned long tower;
      unsigned weapon;                // +0x8
      int slot;
    };
    UpgradeCounts upgrades;
    Type type;                        // +0x8
  } source;                           // +0x120
  SubtaskPath path;                   // +0x138, where it sits in the weapon's file
  BattleSystems *systems;             // +0x158
  CWeaponTaskMovement *movement;              // +0x160
  TowerModifiers modifiers;           // +0x168
  bool canTargetCamo;                 // +0x188
};

// Puts an effect on a bloon.
class CApplyStatusEffectTask : public CWeaponTask {
public:
  CApplyStatusEffectTask();                        // 0xa2d29c
  virtual ~CApplyStatusEffectTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  long flag;                          // +0x190, of the effect
  float duration;                     // +0x198
  float interval;                     // +0x19c
  float glueTime;                     // +0x1a0, since its last damage
  int layers;                         // +0x1a4
  float speed;                        // +0x1a8
  float bossSpeed;                    // +0x1ac
  int spreads;                        // +0x1b0, of viral frost
  float chance;                       // +0x1b4, of the way back to the start of the track
  int unknown1b8;
  bool flag1bc, flag1bd;
  int when;                           // +0x1c0, the weapon of the effect fires
  int weaponDelay;                    // +0x1c4
  float mostAge;                      // +0x1c8, of a bloon that can be sabotaged, below 0 = any
  float range;                        // +0x1cc
  unsigned damage;                    // +0x1d0, of the shredder
  bool allLayers;                     // +0x1d4
  CBloonTargetingFilter targets;      // +0x1d8
  bool force;                         // +0x210
};

class CApplyDamageTask : public CWeaponTask {
public:
  CApplyDamageTask();                              // 0xa2cc74
  virtual ~CApplyDamageTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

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
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual CBloon **GetTarget();
  void Shoot(CBloon *bloon, CVec2 at, CVec2 direction, unsigned shots);              // 0xa3ae3c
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
  CVec2 direction;                     // +0x1b8
  std::vector<CVec2> muzzles;          // +0x1c0
  std::vector<float> muzzleAngles;    // +0x1d8
  bool muzzlesAim;                    // +0x1f0
  std::set<CBloon *> targeted;        // +0x1f8
  std::vector<CWeaponTask *> children;  // +0x210
};

class CAddChildSprite : public CWeaponTask {
public:
  CAddChildSprite();
  virtual ~CAddChildSprite();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  void SetSprite(SCompoundSpriteDef *def);         // 0xa2cb8c

  CCompoundSprite *sprite;            // +0x190
};

class CChangeSubtaskEnabledTask : public CWeaponTask {
public:
  CChangeSubtaskEnabledTask();
  virtual ~CChangeSubtaskEnabledTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  std::vector<int> enable;            // +0x190
  std::vector<int> disable;           // +0x1a8
};

// Moves on to the tower's next weapon.
class CEnableNextWeaponSlotTask : public CWeaponTask {
public:
  CEnableNextWeaponSlotTask();
  virtual ~CEnableNextWeaponSlotTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  bool wraps;                         // +0x189, from the last weapon to the first
  bool disablesThis;                  // +0x18a
  int unknown18c;
};

class CEnableWeaponSlotTask : public CWeaponTask {
public:
  CEnableWeaponSlotTask();
  virtual ~CEnableWeaponSlotTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  bool enable;                        // +0x189
  unsigned slot;                      // +0x18c
};

class CRedeployTowerTask : public CWeaponTask {
public:
  CRedeployTowerTask();
  virtual ~CRedeployTowerTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
};

// Money or lives that lie on the map until someone takes them: bananas.
class CCollectableTask : public CWeaponTask {
public:
  CCollectableTask(SSpriteInfo *info);             // 0xa3375c
  CCollectableTask(SCompoundSpriteDef *def);       // 0xa33a20
  CCollectableTask(SCompoundSpriteDef *def, const CCollectableTask &o);  // 0xa33d10
  CCollectableTask(const CCollectableTask &o);     // 0xa34068
  virtual ~CCollectableTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Draw();
  bool CanCollect() const;                         // 0xa3445c
  bool IsOwn() const;                              // 0xa3447c, of this player
  void SetSprite(SSpriteInfo *info);               // 0xa344a8
  void SetSprite(SCompoundSpriteDef *def);         // 0xa344bc
  void Collect();                                  // 0xa34a18
  void ShowGain();                                 // 0xa34cc8

  CSprite *sprite;                    // +0x190
  CSprite *unknown198;
  ObfuscatedUInt money;               // +0x1a0
  struct Range {
    Range(float l, float m) : least(l), most(m) {}
    float least, most;
  };
  Range moneyRange;                   // +0x1b0
  ObfuscatedFloat moneyScale;         // +0x1b8
  unsigned lives;                     // +0x1c8
  Range livesRange;                   // +0x1cc
  float livesScale;                   // +0x1d4
  float lifetime;                     // +0x1d8, 0 or less = no limit
  float time;                         // +0x1dc
  float unknown1e0;
  bool toBank;                        // +0x1e4, the money goes to the weapon at once
  bool unknown1e5;                    // nothing may fetch it
  float levelMoney;                   // +0x1e8, times city level * 100 + 250
  bool moves;                         // +0x1ec
  bool ready;                         // +0x1ed, can be taken
  bool takesItself;                   // +0x1ee, at the end of its life
  float growth;                       // +0x1f0, added to `moneyScale` when it is taken in time
  bool loops;                         // +0x1f4, the animation
};

// Fetches the nearest collectable in range, for the tower or for the player's finger.
class CCollectCollectableTask : public CWeaponTask {
public:
  CCollectCollectableTask();                       // 0xa33080
  virtual ~CCollectCollectableTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Finish();
  CCollectableTask *Find();                        // 0xa333b4
  bool Pull(const float &dt);                      // 0xa33614, true = it is here

  CCollectableTask *target;           // +0x190
  CVec2 to;                            // +0x198
  float speed;                        // +0x1a0
  float radius;                       // +0x1a4
  std::vector<int> enable;            // +0x1a8, weapons of the tower
  bool addsPop;                       // +0x1c0
  float delay;                        // +0x1c4
  float time;                         // +0x1c8
  bool followsTouch;                  // +0x1cc
};

class CFont;
class CTextObject;
// A text that goes up from what was collected.
class CTextEffectTask : public CWeaponTask {
public:
  CTextEffectTask();                               // 0xa40e18
  CTextEffectTask(const CTextEffectTask &o);       // 0xa40e64
  virtual ~CTextEffectTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void SetTime(float t);
  virtual void Draw();
  std::string FillIn(const std::string &s) const;  // 0xa411c8
  void SetUpText(const boost::shared_ptr<CFont> &font, const std::string &s, const CColour &colour);  // 0xa413b4
  void SetIcon(const std::string &texture, const std::string &sprite);  // 0xa415a8
  void SetText(const std::string &s);              // 0xa4168c

  CTextObject *text;                  // +0x190
  boost::shared_ptr<CFont> font;      // +0x198
  CSprite *icon;                      // +0x1a8
  std::string format;                 // +0x1b0, %time% = the time
  float time;                         // +0x1c8
};

// Shows an animation, at a place or on a tower, and can fire when it ends.
class CEffectTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  CEffectTask(SCompoundSpriteDef *def);            // 0xa3760c
  CEffectTask(SSpriteInfo *info);                  // 0xa37720
  virtual ~CEffectTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Finish();
  virtual void Draw();
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  void SetPlace(CVec2 p);                           // 0xa37a4c
  void SetSprite(SCompoundSpriteDef *def);         // 0xa37f08
  void SetSprite(SSpriteInfo *info);               // 0xa37f5c
  void SetSprite(SCompoundSpriteDef *def, CVec2 topLeft, CVec2 bottomRight);

  CSprite *sprite;                    // +0x1a0
  float duration;                     // +0x1a8
  CVec2 place;                         // +0x1ac
  float size;                         // +0x1b4
  float start;                        // +0x1b8, time in the animation
  int times;                          // +0x1bc, that it is shown
  bool loops;                         // +0x1c0
  bool hasDuration;                   // +0x1c1
  bool turns;                         // +0x1c2, to the direction of the shot
  bool atPlace;                       // +0x1c3
  bool fires;                         // +0x1c4, its subtasks at the end
  bool onTower;                       // +0x1c5
  CBaseTower *target;                 // +0x1c8
  short sound;                        // +0x1d0
};

class CChangeTerrainTask : public CWeaponTask,
                           public CObserver<CTowerRemovedEvent>,
                           public CObserver<CTowerSpawnedEvent> {
public:
  CChangeTerrainTask();
  virtual ~CChangeTerrainTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Finish();
  virtual void Draw();
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerSpawnedEvent *event, bool &stop);
  void Change(const CVec2 &at);                     // 0xa32b9c
  void FireAt(CBaseTower *t);                      // 0xa32e80

  float radius;                       // +0x1b0
  int terrain;                        // +0x1b4
  CVec2 size;                          // +0x1b8
  bool isArea;                        // +0x1c0, `size`, else `radius`
  CMap *map;                          // +0x1c8
  CMapMaskModifier *modifier;         // +0x1d0
  bool unknown1d8;
};

struct FlightPath : public SGraphNode {
  FlightPath() { flags = 0; }
};
class CLaunchAircraftTask : public CWeaponTask {
public:
  CLaunchAircraftTask();                           // 0xa39090
  virtual ~CLaunchAircraftTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  void End();
  void Launch(CAircraft *a);                       // 0xa39610
  void FireChildren(CBloon *bloon, CVec2 at, CVec2 direction);  // 0xa399f0
  void MakePath(FlightPath &p);                    // 0xa39b48

  std::string type;                   // +0x190
  float duration;                     // +0x1a8, below 0 = the tower's own
  CVec2 place;                         // +0x1ac
  bool atPlace;                       // +0x1b4, else where the shot starts
  int path;                           // +0x1b8
  bool spreads;                       // +0x1bc, evenly on the path with those that fly already
  bool reloads;                       // +0x1bd
  struct Area {
    Area(const CVec2 &x, const CVec2 &y) : x(x), y(y) {}
    CVec2 x, y;                        // from, to
  };
  std::vector<Area> points;           // +0x1c0, a path through a random point of each
  bool ownPath;                       // +0x1d8
  int most;                           // +0x1dc, at once, -1 = no limit
  bool homing;                        // +0x1e0
};

class CGameScreen;
class COverclockTowerTask : public CWeaponTask {
public:
  COverclockTowerTask();
  virtual ~COverclockTowerTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  CGameScreen *screen;                // +0x190
  bool picked;                        // +0x198
  CVec2 at;                            // +0x19c, of the picked tower
};

class CRestoreAmmoTask : public CWeaponTask {
public:
  CRestoreAmmoTask();
  virtual ~CRestoreAmmoTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  void Restore(CBaseTower *t);                     // 0xa3ffd8

  bool ofCarrier;                     // +0x189, the tower that an aircraft came from
  int amount;                         // +0x18c
  bool spreads;                       // +0x190, one by one over the weapons that aren't full
  bool oneSlot;                       // +0x191, only `slot`
  unsigned slot;                      // +0x194
};

class CRemoveStatusEffectTask : public CWeaponTask {
public:
  CRemoveStatusEffectTask();
  virtual ~CRemoveStatusEffectTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  unsigned flags;                     // +0x18c
  float chance;                       // +0x190, below 0 = always
};

class CResetPopCountTask : public CWeaponTask {
public:
  CResetPopCountTask();
  virtual ~CResetPopCountTask();
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
};

class CTowerBoostTask : public CWeaponTask {
public:
  CTowerBoostTask();
  virtual ~CTowerBoostTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
};

// The Bloon Trap.
class CTrapBloonTask : public CWeaponTask {
public:
  CTrapBloonTask();
  virtual ~CTrapBloonTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  bool traps;                         // +0x189
};

class CAreaOfEffectTask : public CWeaponTask {
public:
  CAreaOfEffectTask();
  virtual ~CAreaOfEffectTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);

  float radius;                       // +0x18c
  float duration;                     // +0x190
  float time;                         // +0x194, until the task ends
  unsigned maxTargets;                // +0x198, 0 = no limit
  bool rangeModifiers;                // +0x19c
  bool targetModifiers;               // +0x19d
  bool hitsHidden;                    // +0x19e
};

// Damage that goes from bloon to bloon until none is left.
class CDamageSpreadTask : public CWeaponTask {
public:
  CDamageSpreadTask();
  virtual ~CDamageSpreadTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  void Spread(std::vector<CBloon *> &bloons);      // 0xa365e4

  float radius;                       // +0x18c
  unsigned most;                      // +0x190, of targets, unused
  unsigned damageTypes;               // +0x194
  unsigned damage;                    // +0x198
  float bossScale;                    // +0x19c
};

class CRayIntersectionTask : public CWeaponTask {
public:
  CRayIntersectionTask();
  virtual ~CRayIntersectionTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Draw();
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
};

// Fires its subtasks at every bloon that enters.
class CBloonSpawnedEventWeaponTask : public CWeaponTask, public CObserver<CBloonSpawnedEvent> {
public:
  CBloonSpawnedEventWeaponTask();
  virtual ~CBloonSpawnedEventWeaponTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual CBloon **GetTarget();
  virtual void HandleEvent(CBloonSpawnedEvent *event, bool &stop);

  bool active;                        // +0x1a0
  float time;                         // +0x1a4, left
  CBloon *target;                     // +0x1a8
  std::vector<CWeaponTask *> children;  // +0x1b0
};

// Makes the weapon ready again when the tower it made last goes away.
class CResetCooldownWeaponTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  CResetCooldownWeaponTask();
  virtual ~CResetCooldownWeaponTask() {}
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);

  CBaseTower *made;                   // +0x1a0
};

// Fires at a random place around a point: at the track, where a tower fits, or anywhere.
class CRandomFireTask : public CWeaponTask {
public:
  CRandomFireTask();
  virtual ~CRandomFireTask() {}
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual CBloon **GetTarget();
  CVec2 RandomOffset(float most);                   // 0xa3e958
  void Shoot();                                    // 0xa3eb80

  CBloon *target;                     // +0x190
  bool onTrack;                       // +0x198
  bool forTower;                      // +0x199, where a tower of `towerType` fits
  bool exact;                         // +0x19a, at `most` and not up to it
  unsigned long towerType;            // +0x1a0
  bool startsThere;                   // +0x1a8, the shot starts at the place and doesn't fly to it
  float radius;                       // +0x1ac
  float least;                        // +0x1b0
  float minDelay, maxDelay;           // +0x1b4
  float delay;                        // +0x1bc
  CVec2 from;                          // +0x1c0
  boost::random::minstd_rand0 random;  // +0x1c8
};

// Fires its subtasks when the time is up.
class CTimerFireTask : public CWeaponTask {
public:
  CTimerFireTask();                                // 0xa4173c
  CTimerFireTask(const CTimerFireTask &o);         // 0xa41838
  virtual ~CTimerFireTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Draw();
  virtual CBloon **GetTarget();
  virtual void SetSprite(SCompoundSpriteDef *def);

  std::vector<SSpriteInfo *> frames;  // +0x190
  float delay;                        // +0x1a8
  float time;                         // +0x1ac, left
  CVec2 direction;                     // +0x1b0
  CBloon *target;                     // +0x1b8
  CSprite *sprite;                    // +0x1c0
  int frame;                          // +0x1c8
  int spriteKind;                     // +0x1cc, 0 = frames, 1 = compound
  bool repeats;                       // +0x1d0
  int times;                          // +0x1d4
  int timesLeft;                      // +0x1d8
};

// Class of the functions that all shots share; hits what is in its way.
struct CTexture;
class CProjectile : public CWeaponTask,
                    public CObserver<CRoundEndedEvent>,
                    public CObserver<CTowerRemovedEvent> {
public:
  CProjectile(CVec2 at, SSpriteInfo *info);         // 0xa3bea0
  CProjectile(CVec2 at, SCompoundSpriteDef *def);   // 0xa3c134
  CProjectile(CVec2 at, SCompoundSpriteDef *def, const CVec2 &topLeft, const CVec2 &bottomRight);  // 0xa3c3f0
  virtual ~CProjectile();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void SetDirection(CVec2 d);
  virtual CVec2 GetDirection() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Finish();
  virtual void Arrive();
  virtual void Draw();
  virtual CBloon **GetTarget();
  virtual void HandleEvent(CRoundEndedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  virtual void Hit(CBloon *bloon);

  void GetSubtasks(const std::vector<int> &ids, std::vector<CWeaponTask *> &out);  // 0xa3d124
  void SetSprite(SSpriteInfo *info);               // 0xa3d4dc
  void SetSprite(SCompoundSpriteDef *def);         // 0xa3d5bc
  void CheckImmunity(CWeaponTask *task, CBloon *bloon, bool &canPop, bool &notFrozen);  // 0xa3dc5c
  bool HasHit(CBloon *bloon) const;                // 0xa3dcf8
  float GetRadius() const { return radius; }
  CVec2 GetLast() const { return last; }

  unsigned hitId;                     // +0x1b0
  std::vector<int> hitBloons;         // +0x1b8, ids, with kHitsMOABsOnce
  std::vector<int> subtasks;          // +0x1d0, that hits fire, empty = all
  std::vector<int> endSubtasks;       // +0x1e8, that the end fires
  std::map<int, float> timesByPierce;  // +0x200, place in the animation by pierce left
  int pierce;                         // +0x218, -1 = no limit
  int hitMode;                        // +0x21c
  int passes;                         // +0x220, statuses of bloons that it does not touch
  bool endsUsedUp;                    // +0x224, when no pierce is left
  bool endsWithRound;                 // +0x225
  bool refills;                       // +0x226, at the end of a round
  bool endsWithTower;                 // +0x227
  bool endNeedsUsedUp;                // +0x228, for `endSubtasks`
  int refill;                         // +0x22c
  int mostPierce;                     // +0x230
  float radius;                       // +0x234
  bool spreads;                       // +0x238, random direction
  float spread;                       // +0x23c, degrees
  float turn;                         // +0x240, degrees a second, of the picture
  bool hasLifetime;                   // +0x244
  bool randomAngle;                   // +0x245, of the picture
  float lifetime;                     // +0x248
  float time;                         // +0x24c, since it was fired
  bool fixedAngle;                    // +0x250
  CVec2 last;                          // +0x254, position
  CVec2 direction;                     // +0x25c
  CSprite *sprite;                    // +0x268
  CBloon *target;                     // +0x270
  bool fixedPierce;                   // +0x278
  bool onlyTarget;                    // +0x279, passes the others
  bool hitsAfterArrival;              // +0x27a, not before
  bool arrived;                       // +0x27b
  bool loops;                         // +0x27c, the animation
  std::vector<CWeaponTask *> children;  // +0x280, for a hit
};
enum { kHitsMOABsOnce = 1, kHitsOnArrival = 4 };

// Takes whole bloons and what is in them until it has had enough of them, then gives the cash they were worth
// through its subtasks. MOABs pass.
class CRBELimitedProjectile : public CProjectile {
public:
  CRBELimitedProjectile(const CVec2 &at, SSpriteInfo *info);        // 0xa3e030
  CRBELimitedProjectile(const CVec2 &at, SCompoundSpriteDef *def);  // 0xa3e080
  virtual ~CRBELimitedProjectile();
  virtual CWeaponTask *Clone() const;
  virtual void Finish();
  virtual void Hit(CBloon *bloon);

  unsigned most;                      // +0x298, RBE
  unsigned taken;                     // +0x29c
  float cash;                         // +0x2a0
};

// A line through points, each with a width.
class CThickLines : public CBasePositionableObject {
public:
  CThickLines(const CVec2 &at, const CColour &colour);  // 0xc8e8b0
  virtual ~CThickLines();                              // 0xc8eaac
  virtual void Draw(int pass);                         // 0xc8f844
  virtual void lines48();
  virtual void lines49();
  virtual void lines50();
  virtual void lines51();
  virtual void lines52();
  virtual void lines53();
  virtual void lines54();
  virtual void SetTexture(CTexture *texture);
  void Add(const CVec2 &at, const float &width);        // 0xc8eb94
  void Clear();                                        // 0xc8ebf4
  void Build();                                        // 0xc8e97c
  void SetInfo(SSpriteInfo *i) { info = i; }
  void SetColour(const CColour &colour);               // 0xc8ec1c, of the built line

  struct Point {
    CVec2 at;
    unsigned colour;
    float width;
  };
  char padc8[0x40];
  unsigned colour;                    // +0x108
  int unknown10c;
  std::vector<Point> points;          // +0x110
  void *unknown128, *unknown130;
  SSpriteInfo *info;                  // +0x138
};

// Lightning that jumps from bloon to bloon.
class CChainWeaponTask : public CWeaponTask {
public:
  // An end of the lightning that can still jump.
  struct Link {
    Link() : time(0), jumps(0), at(0, 0), bloon(0), line(0) {}
    float time;
    int jumps;                        // +0x4, left
    CVec2 at;                          // +0x8
    CBloon *bloon;                    // +0x10, unused
    CThickLines *line;                // +0x18
  };

  CChainWeaponTask();                              // 0xa31040
  virtual ~CChainWeaponTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Finish();
  virtual void Draw();

  void Jump(Link *from);                                  // 0xa31284
  void AddLine(CVec2 from, CVec2 to, CBloon *bloon, CThickLines *line);  // 0xa317a0
  void Hit(CBloon *bloon, Link *from, CVec2 at);           // 0xa3192c
  bool HasHit(const CBloon *bloon) const {
    for (unsigned i = 0; i < hitBloons.size(); ++i)
      if (hitBloons[i] == bloon->id) return true;
    return false;
  }

  std::list<Link *> links;            // +0x190
  std::list<CThickLines *> lines;     // +0x1a8
  int chains;                         // +0x1c0, that start at the first bloon
  int jumps;                          // +0x1c4
  float range;                        // +0x1c8, of a jump
  int unknown1cc, unknown1d0;
  unsigned hitId;                     // +0x1d4
  CSprite *sprite;                    // +0x1d8
  float unknown1e0, unknown1e4;
  float fade;                         // +0x1e8, seconds left
  std::vector<int> hitBloons;         // +0x1f0, ids
  std::vector<CWeaponTask *> children;  // +0x208
  int state;                          // +0x220, 0 = jumps, 1 = fades
};

// A projectile on a line. It holds on to one bloon and fires its subtasks at that one when it arrives.
class CHarpoon : public CProjectile {
public:
  CHarpoon(const CVec2 &at, SSpriteInfo *info);
  CHarpoon(const CVec2 &at, SCompoundSpriteDef *def);
  CHarpoon(const CVec2 &at, SCompoundSpriteDef *def, const CVec2 &topLeft, const CVec2 &bottomRight);
  virtual ~CHarpoon();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Arrive();
  virtual void Draw();
  virtual CBloon **GetTarget();
  virtual void Hit(CBloon *bloon);

  CVec2 start;                         // +0x298, where the line begins
  CBloon *caught;                     // +0x2a0
  CThickLines line;                   // +0x2a8
};

// Takes the towers around and turns on weapons of its own tower by what they cost.
class CSacrificeTask : public CWeaponTask {
public:
  CSacrificeTask();                                // 0xa402b0
  virtual ~CSacrificeTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Draw();
  void DisableWeapons();                           // 0xa40844
  void RestartSprite();                            // 0xa40934
  void EnableWeapons();                            // 0xa40a04
  void SetSprite(SCompoundSpriteDef *def) {
    if (sprite) {
      delete sprite;
      sprite = 0;
    }
    sprite = new CCompoundSprite(CVec2(0, 0), def, 0);
  }

  unsigned worth[5];                  // +0x18c, of the towers taken, by group
  CCompoundSprite *sprite;            // +0x1a0
};

// Makes a tower next to its own, or gives the player one to place.
class CCreateTowerTask : public CWeaponTask, public CObserver<CTowerRemovedEvent> {
public:
  CCreateTowerTask();                              // 0xa35300
  virtual ~CCreateTowerTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Draw();
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  void FireAt(const CVec2 &at);                     // 0xa35e68

  unsigned long towerType;            // +0x1a0
  CBaseTower *made;                   // +0x1a8
  bool hasDuration;                   // +0x1b0
  float duration;                     // +0x1b4, seconds left
  bool hasSource;                     // +0x1b8, goes when its tower goes
  bool copiesUpgrades;                // +0x1b9
  bool removesTower;                  // +0x1ba, that fired
  bool playerPlaces;                  // +0x1bb
  size_t leftUpgrades, rightUpgrades;  // +0x1c0
  CColour colour;                     // +0x1d0
};

// Changes the numbers of the towers around as long as its own tower stands.
class CApplyTowerModifierTask : public CWeaponTask,
                                public CObserver<CTowerUpgradedEvent>,
                                public CObserver<CTowerSpawnedEvent>,
                                public CObserver<CTowerRemovedEvent>,
                                public CObserver<CTowerMovedEvent> {
public:
  CApplyTowerModifierTask();                       // 0xa2e18c
  CApplyTowerModifierTask(const CApplyTowerModifierTask &o);  // 0xa2fbe8
  virtual ~CApplyTowerModifierTask();
  virtual void Update(const float &dt);
  virtual CWeaponTask *Clone() const;
  virtual void Fire(CBloon *bloon, CVec2 at, CVec2 direction);
  virtual void Draw();
  virtual void HandleEvent(CTowerUpgradedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerSpawnedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerMovedEvent *event, bool &stop);

  void Apply(CBaseTower *t);                       // 0xa2e5dc
  void FireAt(const CVec2 &at);                     // 0xa2e96c
  void RemoveAll();                                // 0xa2eb08
  bool Reaches(CBaseTower *t);                     // 0xa2ece0
  void RemoveFrom(CBaseTower *t);                  // 0xa2ee2c

  float duration;                     // +0x1d0, 0 or less = no limit
  float time;                         // +0x1d4
  int towersLeft;                     // +0x1d8, -1 = no limit
  bool ownTower;                      // +0x1dc
  bool newTowers;                     // +0x1dd, that are placed later
  bool movedTowers;                   // +0x1de
  float range;                        // +0x1e0
  float width, height;                // +0x1e4
  bool isArea;                        // +0x1ec
  bool endsWithUpgrade;               // +0x1ed, of its tower
  bool endsWithTargetMode;            // +0x1ee, when it changes
  int targetMode;                     // +0x1f0
  TowerModifier modifier;             // +0x1f8
  int list;                           // +0x3a8, 0 = the towers only work out their numbers again
  CTowerTargetingFilter filter;       // +0x3b0
  // What was added to which tower: list and id.
  std::map<CBaseTower *, std::vector<std::pair<int, int> > > applied;  // +0x3e8
  bool atPlace;                       // +0x400, around where it was fired and not around its tower
  bool unknown401;
  bool firesSubtasks;                 // +0x402, at the towers
  bool replaces;                      // +0x403, all others of the list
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
  void GetInRange(int kind, const CVec2 &at, float radius, std::vector<CWeaponTask *> &out) const;  // 0x775eb4

  std::vector<CWeaponTask *> added;                // +0x28, during an update
  bool updating;                                   // +0x40
};

// The weapon of the Bloonchipper: it keeps the bloons it takes in.
class CBloonStore : public CWeapon,
                    public CObserver<CBloonEscapedEvent>,
                    public CObserver<CBloonPoppedEvent>,
                    public CObserver<CBloonLeftStoreEvent> {
public:
  explicit CBloonStore(BattleSystems *s);          // 0x8e6828
  virtual ~CBloonStore();
  virtual CWeapon *Clone() const;                  // 0x8e7678
  virtual void SetTower(CBaseTower *t, bool observe);
  virtual bool Update(const float &dt);
  virtual void Draw();
  virtual void DrawRange();
  virtual void Fire();
  virtual bool CanFire(CBloon *b);
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonLeftStoreEvent *event, bool &stop);
  char pad1d8[0x18];
  unsigned size;                      // +0x1f0, BloonStoreCap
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
  CWeaponTask *task;                  // +0x20
  WeaponTaskNode *parent;             // +0x28
  std::vector<WeaponTaskNode *> children;  // +0x30
};
// What a weapon's file holds.
struct SWeaponInfo {
  SWeaponInfo() : weapon(0), tasks(0) {}
  CWeapon *weapon;                    // the weapons of towers are copies of it
  WeaponTaskNode *tasks;              // +0x8
  CBloonTargetingFilter filter;       // +0x10
  WeaponTaskNode *upgraded[5][5];     // +0x48, the tasks after so many upgrades of each path, made when first needed
  std::vector<json_spirit::mArray> upgrades[2];  // +0x110, of the tasks
};

class CWeaponFactory : public CBaseFactory<SWeaponInfo, CWeapon>, public CFlagStringConvertor {
public:
  CWeaponFactory();                                                                            // 0x68a330
  virtual SWeaponInfo *Create(const json_spirit::mObject &object);
  virtual CWeapon *Instantiate(SWeaponInfo *info);

  void ApplyUpgrade(CWeapon *weapon, const json_spirit::mObject &changes, unsigned path);      // 0x7018a4, in the binary
  SWeaponInfo *GetInfo(const unsigned long &tower, const unsigned &weapon);                    // 0x6f7f5c
  using CBaseFactory<SWeaponInfo, CWeapon>::GetInfo;
  // The tasks under `task` in the weapon's tree.
  void GetTasks(CWeapon *weapon, std::vector<CWeaponTask *> &out);                       // 0x6f759c
  void Prepare(CWeapon *weapon);                                                               // 0x702474, unused here
  void GetChildren(const CWeaponTask *task, std::vector<CWeaponTask *> &out,
                   const CEnabledSubtaskFilter *enabled);                                      // 0x6f7cb0
  // The tasks under `path` in the tree for `source`. Only the enabled ones, or all if null.
  void GetTasks(const CWeaponTask::Source &source, const SubtaskPath &path, std::vector<CWeaponTask *> &out,
                const CEnabledSubtaskFilter *enabled);                                         // 0x6f7a24
  // Turns subtasks on and off as the modifiers say.
  void EnableSubtasks(const TowerModifiers &modifiers, CEnabledSubtaskFilter &enabled, int slot, const SubtaskPath &path);  // 0x6f7310
  void ReadTasks(json_spirit::mArray tasks, WeaponTaskNode *under);                            // 0x6f6e50
  void ReadTask(const json_spirit::mObject &object, WeaponTaskNode *node, bool isUpgrade, unsigned operation);  // 0x6f8854
  CWeaponTaskMovement *ReadMovement(CWeaponTaskMovement *old, unsigned operation);             // 0x700110
  void FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet);  // 0x6fff88
  void UpgradeTasks(json_spirit::mArray &changes, WeaponTaskNode *tasks, const CWeaponTask::Source &source);  // 0x6f815c
};
