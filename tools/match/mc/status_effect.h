// What a tower's shot leaves on a bloon. Class names are in the binary, member names are ours.
// Rules: btd5/docs/mechanics/status-effects.md, which holds for Monkey City unless
// monkey-city/docs/status-effects.md says otherwise.
#pragma once
#include "geometry.h"
#include <deque>
#include <list>
#include <map>
#include "bezier_curve.h"
#include "bezier_curve.h"
#include "bloon.h"
#include "bloon_manager.h"
#include "events.h"
#include "targeting_filter.h"
#include "tower_modifiers.h"

class CBaseTower;
struct CColour;
class CWeaponTask;
struct SWeaponInfo;

// A value that a weapon can have instead of its tower's.
template <class T> struct Own {
  Own() : set(false), value(T()) {}
  Own &operator=(const Own &o) {
    set = o.set;
    value = o.value;
    return *this;
  }
  bool set;
  T value;
};

// How often each path was upgraded.
struct UpgradeCounts {
  UpgradeCounts() : first(0), second(0) {}
  UpgradeCounts &operator=(const UpgradeCounts &o) {
    first = o.first;
    second = o.second;
    return *this;
  }
  unsigned first, second;
};

class CWeapon : public CObserver<CRoundStartedEvent>,
                public CObserver<CRoundEndedEvent>,
                public CObserver<CTowerSpawnedEvent> {
public:
  explicit CWeapon(BattleSystems *s);                        // 0x8e8ed8
  virtual ~CWeapon();
  virtual void HandleEvent(CRoundStartedEvent *event, bool &stop);
  virtual CWeapon *Clone() const;                            // slot 6
  virtual void HandleEvent(CRoundEndedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerSpawnedEvent *event, bool &stop);
  virtual void SetTower(CBaseTower *t, bool observe);
  virtual bool Update(const float &dt);                      // slot 10, true if it was fired
  virtual void Draw();
  virtual void DrawRange();
  virtual void Fire();                                       // slot 13
  virtual bool CanFire(CBloon *b);                           // and gets ready to

  int GetMostAmmo() const;                                   // 0x8e9964
  void ResetCooldown();                                      // 0x8e99c0
  bool IsHeld() const;                                       // 0x8e9dc4
  void Announce();                                           // 0x8e9edc
  void AimAtTarget();                                        // 0x8e9f58
  void StartReload();                                        // 0x8ea354
  void UpdateSprite(const float &dt);                        // 0x8ea444
  void PlaySprite();                                         // 0x8ea754
  float GetCooldown() const;                                 // 0x8ea7f4
  void AddTask(CWeaponTask *task);                           // 0x8eabc8
  void GetTasks(int kind, std::vector<CWeaponTask *> &out);  // 0x8eac1c
  void RemoveTask(CWeaponTask *task);                        // 0x8eaca4
  void EnableSubtask(unsigned id);                           // 0x8eacf8
  void DisableSubtask(unsigned id);                          // 0x8ead38
  CVec2 GetMuzzle() const;                                    // 0x8ead78
  void AddModifier(int every, const TowerModifier &m);       // 0x8eae34, for every n-th shot
  void AddToBank(int money);                                 // 0x8eb4c4
  void PayBank();                                            // 0x8eb6bc
  void SetSprite(CCompoundSprite *s);                        // 0x8eb818

  float GetTargetRange() const;
  void SetTarget(CBloon *b) { target = b; }
  bool AimsItself() const { return aimsItself; }
  CVec2 GetDirection() const { return direction; }
  float GetHalfArc() const;
  void SetTime(float t) { activeTime = t; }
  bool IsShort() const { return ammo < GetMostAmmo(); }
  bool CanTargetCamo() const;
  float CooldownForRound() const {
    float length = systems->rounds->length;
    return length == 0 ? 0 : length / ammo;
  }

  enum { kFiring, kCooling, kReady };
  BattleSystems *systems;             // +0x30
  bool automatic;                     // +0x38, fires without the player
  CVec2 spriteOffset;                  // +0x3c, from the tower
  CBaseTower *tower;                  // +0x48
  int slot;                           // +0x50, 0 = the tower's main weapon
  int state;                          // +0x54
  int type;                           // +0x58
  float activeTime;                   // +0x5c, in this state
  std::list<CWeaponTask *> tasks;     // +0x60, under way
  int mostTasks;                      // +0x78, below 0 = any number
  CEnabledSubtaskFilter enabled;      // +0x80
  CBloon *target;                     // +0xb8
  CVec2 direction;                     // +0xc0, of the last shot
  float halfArc;                      // +0xc8, for target mode 0x100
  bool hasTarget;                     // +0xcc, shots start at the target
  UpgradeCounts upgrades;             // +0xd0, of its tower that changed its tasks
  Own<bool> camo;                     // +0xd8, whether it sees them
  Own<int> targetMode;                // +0xdc
  bool alongTower;                    // +0xe4, fires where the tower looks
  bool turnsSprite;                   // +0xe5
  bool needsTarget;                   // +0xe6
  bool manual;                        // +0xe7, the player fires it
  bool runsBetweenRounds;             // +0xe8, tasks count down without a round
  bool announced;                     // +0xe9, as a manual weapon
  bool reloadsEachRound;              // +0xea, and spreads the shots over the round
  ObfuscatedInt mostAmmo;             // +0xec, below 0 = no limit
  int ammo;                           // +0xfc
  CCompoundSprite *sprite;            // +0x100
  bool animatesParts;                 // +0x108
  bool playing;                       // +0x109
  bool keepsFrame;                    // +0x10a, after the animation
  bool drawnEmpty;                    // +0x10b, also without ammunition
  bool animatesManual, animatesTower; // +0x10c
  CVec2 muzzle;                        // +0x110, relative to the sprite
  float muzzleAngle;                  // +0x118
  bool aimsItself;                    // +0x11c, not the tower
  bool firesInRounds;                 // +0x11d, without a target
  unsigned mostShots;                 // +0x120, out at once, 0 = any number
  unsigned shotsOut;                  // +0x124
  std::map<unsigned, TowerModifier> everyNth;  // +0x128
  bool firesByRounds;                 // +0x140, at the end of every n-th round
  unsigned roundsBetween, roundsWaited;  // +0x144
  unsigned bankSize;                  // +0x14c
  ObfuscatedUInt bank;                // +0x150
  float interest;                     // +0x160, factor per round
  unsigned tiers;                     // +0x164, that sacrifices gave
  ObfuscatedUInt cost;                // +0x168, CostToFire
  bool startsCooling;                 // +0x178, and only counts in rounds
  float targetRange;                  // +0x17c
  float fireDelay;                    // +0x180
  float cooldown;                     // +0x184
  bool goesWhenEmpty;                 // +0x188
  bool canTargetHidden;               // +0x189, CanTargetUnderground
  bool showsRange;                    // +0x18a
  bool sharesRanges;                  // +0x18b, looks for targets around the other towers too
  int heldModes;                      // +0x18c, target modes in which it doesn't fire
  bool isBaseWeapon;                  // +0x190
  struct {
    float pierce;                     // +0x194, below 1, for the next shot
    float damage;                     // +0x198, below 1, for the next hit
    float shots;                      // +0x19c, below 1, for the next shot
  } left;
  SWeaponInfo *def;             // +0x1a0
};

class CWeaponSlot {
public:
  CWeaponSlot(CWeapon *w, int i);     // 0x881bd0
  virtual ~CWeaponSlot();
  CWeapon *GetWeapon() const;         // 0x881dbc
  void SetEnabled(bool on) { enabled = on; }
  bool IsEnabled() const { return enabled; }
  void Remove();                      // 0x881c90, its weapon
  void Set(CWeapon *w);               // 0x881dc4, removes the one before

  CWeapon *weapon;                    // +0x8
  bool enabled;                       // +0x10
  int index;                          // +0x14
};

struct CColour {
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // 0xca6254
  explicit CColour(unsigned rgba);                 // 0xca6270
  CColour(const CColour &o);                       // 0xca6278
  ~CColour();                                      // 0xca62d0
  operator unsigned() const { return value; }
  union {
    unsigned value;
    struct {
      unsigned char r, g, b, a;
    };
  };
};

// Where a tower can stand.
struct TowerGround {
  TowerGround(bool l, bool t) : land(l), track(t) {}
  char land;
  char track;                         // on the track only
};
// The circle that a tower shows instead of its weapons' range.
struct ShownRange {
  ShownRange(float v) : used(false), value(v) {}
  char used;                          // UseDefaultRangeSize
  float value;                        // DefaultRangeSize
};
class CBaseTower : public CBasePositionableObject, public CObserver<CTowerRemovedEvent> {
public:
  CBaseTower();                       // 0x878780
  virtual ~CBaseTower();              // 0x878c10
  virtual void Update(const float &dt);                // 0x87a0bc
  virtual void DrawTower();           // 0x87b66c
  virtual void OnRemoved();           // 0x87c180
  virtual int GetPops() const;        // 0x87c1c8
  virtual void SetPops(int pops);
  virtual void AddPops(int pops);     // 0x8795e8
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);  // 0x879b44, its source is gone
  virtual void SendAim(struct AimList &out);           // 0x87bfd0
  CWeaponSlot *GetSlot(CWeapon *weapon) const;               // 0x879fa0
  int IndexOf(CWeaponSlot *slot) const;                      // 0x879f6c
  void WeaponFires(CWeaponSlot *slot);    // 0x87933c, starts the animation
  void WeaponReady(CWeaponSlot *slot);    // 0x8794b0, resets it
  void WeaponCools(CWeaponSlot *slot);    // 0x8795e4, empty
  CVec2 GetMuzzle() const;             // 0x879ffc
  int GetSide() const { return side; }
  CVec2 GetAim() const { return aim; }
  CVec2 GetTrackPlace() const { return trackPlace; }
  bool CanTargetCamo() const { return modifiers.CanTargetCamo(canTargetCamo); }
  void AddTargetMode(unsigned m) { targetModes.push_back(m); }
  PlaceRect GetPlace() const;         // 0x87bbb0
  float GetRadius() const { return modifiers.Footprint(radius); }
  CVec2 GetPlaceSize() const { return CVec2(modifiers.Footprint(width), modifiers.Footprint(height)); }
  float GetWidth() const { return modifiers.Footprint(width); }
  float GetHeight() const { return modifiers.Footprint(height); }
  ShownRange GetShownRange() const { return shownRange; }
  TowerGround GetGround() const { return ground; }
  float GetWeaponRange() const;       // 0x87b2a4, the longest
  void AddMade(CBaseTower *t);        // 0x87bc5c
  void SetSystems(BattleSystems *s);  // 0x879b84
  const int &GetUpgrades(int path) const { return upgrades[path]; }
  CBaseTower *GetBase();              // the tower that an aircraft is from, else this one
  void MarkChanged() {
    changed = true;
    size_t n = made.size();
    for (size_t i = 0; i < n; ++i) made[i]->changed = true;
  }
  void SetColour(CColour c) { colour = c; }
  void SetShadow(const CColour &c);   // 0x879c90
  void SetSource(CBaseTower *t);      // 0x879ad8, goes when that one goes
  void SetTrackPlace(CVec2 at);        // 0x879f60
  void PlaceMade();                   // 0x87bd38
  void PlayAnimation();               // 0x8793e8
  void ResetAnimation();              // 0x87be34
  void Finish();                      // 0x8792a0, removes what it made
  void SetTargetMode(int mode, bool fire);     // 0x8796e8
  void EnableWeapons();               // 0x879988
  void MoveMade(CVec2 to);             // 0x879bdc
  void TurnMade(float degrees);       // 0x879c34
  void SetSprite(CCompoundSprite *s);          // 0x879c9c
  void RemoveMade(CBaseTower *t);     // 0x87bca8
  void OnBloonEscape(CBloon *bloon);  // 0x87bf20
  void SetMuzzleAngle(float degrees); // 0x87c0a8
  bool Shoot(const float &dt, CWeapon *weapon);        // 0x87a6b0
  CBloon *FindTarget(CWeapon *weapon, const CVec2 &at, const float &range) const;  // 0x87af00
  void DrawSprite(bool shadow);       // 0x87b6e4
  void Start();                       // 0x87988c, after it is placed
  void Announce();                    // 0x879844, its manual weapons
  void FireHeldWeapons(bool unknown); // 0x87976c
  void UpdateTimer(const float &dt);  // 0x87a0a4
  void ShowRange(bool on);            // 0x879c84
  void Highlight(bool on);            // 0x87c108, larger
  void SetAim(CVec2 at);               // 0x879e8c, turns to it
  void DrawRange();                   // 0x87b3d0
  void CountUpgrade(unsigned path);   // 0x87bda0
  // Shows how long it takes to build.
  unsigned GetWorth() const { return worth.Get(); }
  void SetTimer(CBasePositionableObject *t) {
    if (made.empty()) timer = t;
    else made[0]->timer = t;
  }
  void RemoveTimer() {
    CBasePositionableObject *t = timer;
    timer = 0;
    if (t) {
      t->DeleteChildren();
      delete t;
    }
  }
  void AddUser();                     // 0x878760, counts who points to the tower
  void RemoveUser();                  // 0x878770
  void SetSeed(unsigned s) {
    random.seed(s);
    seed = s;
  }
  void SetId(int id) { towerId = id; }
  unsigned NextRandom();              // 0x87c06c
  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }

  unsigned seed;                      // +0xd8
  char paddc[4];
  BattleSystems *systems;             // +0xe0
  bool isAircraft;                    // +0xe8
  bool noUpgrades;                    // +0xe9
  int users;                          // +0xec, who point to it
  int towerId;                        // +0xf0
  char padf4[4];
  unsigned long type;                 // +0xf8
  bool active;                        // +0x100
  std::vector<CBaseTower *> made;     // +0x108, by this tower
  int popCount;                       // +0x120
  bool showsRange;                    // +0x124
  bool unknown125, unknown126;        // used by CChangeTerrainTask
  bool unknown127;
  bool canSpot;                       // +0x128, CanSpotForTowers
  CBaseTower *spotter;                // +0x130, the tower in whose range the target is, while firing
  bool unknown138;                    // cleared for a tower that makes others
  CBasePositionableObject *timer;     // +0x140, while it is being built
  CCompoundSprite *sprite;            // +0x148
  CColour colour;                     // +0x150
  CColour rangeColour;                // +0x154
  ShownRange shownRange;              // +0x158
  bool playing;                       // +0x160, its animation
  bool skipsFirstFrame;               // +0x161, SkipFirstFrameWhenFiring
  bool keepsFrame;                    // +0x162, AnimationDontReset
  int animationSlot;                  // +0x164, AnimationWeaponSlotIndex, below 0 = every weapon starts it
  bool animatesParts;                 // +0x168, PlayAllAnimationsOnFire
  bool weaponsOnTop;                  // +0x169, DrawWeaponsOnTop
  bool confirmsUpgrade;               // +0x16a, ConfirmLevel4FirstUpgrade
  bool removed;                       // +0x16b
  bool firesAndGoes;                  // +0x16c, FireWeaponsAndDestroy
  int popsToGo;                       // +0x170, DestroyAfterPops, not above 0 = stays
  int roundsLived;                    //
  int upgrades[2];                    // +0x178, left and right path
  unsigned upgrading;                 // +0x180, path of the upgrade that is being bought
  ObfuscatedUInt worth;               // +0x184, what was paid
  TowerModifiers modifiers;           // +0x198
  bool changed;                       // +0x1b8, its numbers have to be worked out again
  bool inWater;                       // +0x1b9, it can stand in water
  TowerGround ground;                 // +0x1ba
  bool ignoredByOthers;               // +0x1bc, they can stand where it is
  bool canStack;                      // +0x1bd, CanBePlacedMultipleTimes
  unsigned long roundToUnlock;        // +0x1c0, of a tower that comes with the map
  bool eatenByBoss;                   // +0x1c8, KillOnBloonContact: the first bloon removes it from `eatRadius`
  float eatRadius;                    // +0x1cc, BloonKillRadius
  bool isRound;                       // +0x1d0, else its place is width by height
  float radius;                       // +0x1d4, of its place
  float width, height;                // +0x1d8
  std::vector<CWeaponSlot *> weapons; // +0x1e0
  bool isPreview;                     // +0x1f8
  int targetMode;                     // +0x1fc
  std::vector<unsigned> targetModes;  // +0x200, it can be set to
  bool canTargetCamo;                 // +0x218
  bool turns;                         // +0x219, to its target
  CVec2 aim;                           // +0x21c, where the player points
  CVec2 trackPlace;                    // +0x224, last place on the track that a random shot found, x -1 = none
  bool firesFromTarget;               // +0x22c, TargetIsWeaponOrigin
  bool firesInSequence;               // +0x22d, FiresWeaponsInSequence: one weapon of each group at a time
  std::vector<int> heldWeapons;       // +0x230, PlacementFiringSequence
  std::vector<std::vector<int> > groups;  // +0x248
  std::vector<unsigned> turn;         // +0x260, place in each group
  std::vector<int> goneSlots;         // +0x278, SlotsToFireOnDestroyAfterPops
  CVec2 muzzle;                        // +0x290, the point FirePosition of its sprite
  float muzzleAngle;                  // +0x298
  std::vector<int> escapeSlots;       // +0x2a0, SlotsToFireOnBloonEscape
  std::vector<int> everyNthSlots;     // +0x2b8, SlotsToFireEveryNShots
  unsigned everyShots;                // +0x2d0, NumberOfShotsToFire
  unsigned shots;                     // +0x2d4, since then
  CBaseTower *source;                 // +0x2d8, gets its pops
  float duration;                     // +0x2e0, below 0 = stays
  float age;                          // +0x2e4, of one that doesn't stay
  int side;                           // +0x2e8
  boost::random::minstd_rand0 random; // +0x2ec, of NextRandom
  bool aimChanged;                    // +0x2f0, not sent yet
  unsigned drawPasses;                // +0x2f4, in which it is drawn, one bit each
  bool highlighted;                   // +0x2f8, drawn larger
  float highlightScale;               // +0x2fc
};
// The bloon that an aircraft hunts.
struct SPursuitInfo : public CObserver<CBloonEscapedEvent>,
                      public CObserver<CBloonPoppedEvent>,
                      public CObserver<CBloonUpgradedEvent> {
  SPursuitInfo();                     // 0x8784c4
  void Start(CEventManager *events, class CAircraft *a);  // 0x8784f8
  void Stop(CEventManager *events);                       // 0x8785d4
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);   // 0x8783c8
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);    // 0x878454
  virtual void HandleEvent(CBloonUpgradedEvent *event, bool &stop);  // 0x87848c
  CBloon *target;                     // +0x30
  CAircraft *aircraft;                // +0x38
};
class CSparseGraph;
class CPath;
class CMapMaskModifier;
class CAircraft : public CBaseTower {
public:
  // How it flies. The last two are the Chinook's.
  enum { kPath = 1, kPatrol = 2, kStays = 4, kFollows = 8, kCarries = 0x10, kHunts = 0x20 };
  CAircraft();                        // 0x87598c
  virtual ~CAircraft();               // 0x875a88
  virtual void Update(const float &dt);  // 0x876340
  virtual void DrawTower();           // 0x876d1c
  virtual void OnRemoved();           // 0x8762e8
  virtual int GetPops() const;        // 0x877bdc
  virtual void AddPops(int pops);     // 0x877bf4
  virtual void SendAim(struct AimList &out);  // 0x877b18
  void SetBase(CBaseTower *t);        // 0x875db0
  void FlyAround(CVec2 at);            // 0x876edc
  void FlyAlong(const struct SGraphNode &line);  // 0x876d90
  void SetPath(int kind, bool restart);       // 0x876fec
  void TakeOff();                     // 0x875df4
  void SetHome(CVec2 at);              // 0x877bc8
  CVec2 GetHome() const { return home; }
  void SetMode(int m);                // 0x8770ec
  void SetPatrol(CVec2 a, CVec2 b, int to) {
    patrolA = a;
    patrolB = b;
    patrolTo = to;
  }
  void Carry(int id, CVec2 to) {
    carriedId = id;
    carriedTo = to;
    carrying = false;
    waiting = false;
    wait = 0;
    reserved = 0;
  }
  float GetPathLength() const;        // 0x876d7c
  float GetAlong() const { return along; }
  CBloon *FindPrey() const;           // 0x875e3c
  void MakeCurves();                  // 0x875f0c, to the prey and back
  void Fly(float dt);                 // 0x87636c
  void FlyOnPath(float dt);           // 0x87712c
  void FlyToPath(float dt);           // 0x877308
  void KeepApart(float dt);           // 0x877768, from other aircraft
  void Turn(float dt);                // 0x8778e8
  void MoveInside(CVec2 to);           // the map

  int mode;                           // +0x300
  int modeBefore;                     // +0x304
  bool unknown308;
  CSparseGraph *graph;                // +0x310, of a path of its own
  CPath *path;                        // +0x318
  int kind;                           // +0x320, which of the shared paths
  bool onPath;                        // +0x324
  float along;                        // +0x328, place on the path
  CVec2 direction;                     // +0x32c
  CVec2 centre;                        // +0x334, of the path
  bool leaves;                        // +0x33c, at the end of the path
  CVec2 home;                          // +0x340
  int carriedId;                      // +0x348, the tower it moves
  CVec2 carriedTo;                     // +0x34c
  bool carrying;                      // +0x354
  bool waiting;                       // +0x355
  float wait;                         // +0x358
  CMapMaskModifier *reserved;         // +0x360, the place it carries the tower to
  CVec2 patrolA, patrolB;              // +0x368
  int patrolTo;                       // +0x378
  SPursuitInfo pursuit;               // +0x380
  CBasePositionableObject *top;       // +0x3c0, drawn before the tower
  CBasePositionableObject *bottom;    // +0x3c8
  CBaseTower *base;                   // +0x3d0
  float pathScale;                    // +0x3d8
  float speed;                        // +0x3dc
  bool homing;                        // +0x3e0, flies to bloons
  unsigned leg;                       // +0x3e4, of the curves
  std::vector<CBezierCurve> curves;   // +0x3e8
  CBloon *prey;                       // +0x400
  std::vector<int> allowedModes;      // +0x408, AvailableFlightModes
  bool homeChanged;                   // +0x420, not sent yet
};
inline CBaseTower *CBaseTower::GetBase() { return isAircraft ? static_cast<CAircraft *>(this)->base : this; }
inline bool CWeapon::CanTargetCamo() const { return camo.set ? camo.value : tower->CanTargetCamo(); }
inline float CWeapon::GetTargetRange() const { return tower->modifiers.TargetRange(targetRange, slot); }

class CStatusEffect {
public:
  CStatusEffect(int layers);                       // 0x907624
  virtual ~CStatusEffect();                        // 0x907654
  virtual CStatusEffect *Clone() const = 0;
  virtual unsigned GetFlag() const = 0;
  virtual void OnApply() = 0;
  virtual void OnRemove() = 0;
  virtual void Update(const float &dt) = 0;
  virtual void Draw() = 0;
  virtual float ModifySpeed(float speed) const { return speed; }
  virtual void AddPops(int pops);                  // 0x90770c
  void SetTower(CBaseTower *t);                    // 0x9076c8
  void SetLeft(float t) { left = t; }
  void SetLayers(int n) {
    layers = n;
    layersLeft = n;
  }

  CBloon *bloon;              // +0x8
  bool stopsBloon;            // +0x10
  float duration;             // +0x14
  float left;                 // +0x18
  bool expired;               // +0x1c
  CBaseTower *tower;          // +0x20
  int layers;                 // +0x28, pops the effect goes through, -1 = no limit
  int layersLeft;             // +0x2c
  int unknown30;              // +0x30
};

class CModifySpeedStatusEffect : public CStatusEffect {
public:
  CModifySpeedStatusEffect(unsigned flag, float speed, float duration, int layers);  // 0x903d44
  virtual ~CModifySpeedStatusEffect();             // 0x903d9c
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return flag; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw() {}
  virtual float ModifySpeed(float s) const { return s * speed; }
  void CopyLayers(CStatusEffect *to) const;        // 0x903e64

  unsigned flag;              // +0x34
  float speed;                // +0x38
  float time;                 // +0x3c
};

// An effect that shows an animation on the bloon has the sprite as second base.
class CBeeTarget : public CStatusEffect {
public:
  CBeeTarget();                                    // 0x900fe0
  virtual ~CBeeTarget();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBeeTarget; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CBloonChipperSuckStatusEffect : public CStatusEffect {
public:
  CBloonChipperSuckStatusEffect(int layers);       // 0x9010a8
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBloonChipperSuck; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CCamoStatusEffect : public CStatusEffect {
public:
  CCamoStatusEffect();                             // 0x901178
  virtual ~CCamoStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kCamo; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CFoamStatusEffect : public CStatusEffect {
public:
  CFoamStatusEffect();                             // 0x902c58
  virtual ~CFoamStatusEffect();
  virtual CStatusEffect *Clone() const;
  // The same flag as the signal flare (BTD5: 0x100000), so a bloon has one or the other.
  virtual unsigned GetFlag() const { return kSignalFlare; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CSignalFlareStatusEffect : public CStatusEffect {
public:
  CSignalFlareStatusEffect();                      // 0x907540
  virtual ~CSignalFlareStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kSignalFlare; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}
};

class CDamageOverTimeStatusEffect : public CStatusEffect {
public:
  CDamageOverTimeStatusEffect(int layers, float interval, float range);  // 0x9024f0
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kDamageOverTime; }
  virtual void OnApply() {}
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw() {}

  float interval;             // +0x34
  float time;                 // +0x38
  float range;                // +0x3c, ends when the tower is farther away, -1 = no limit
};

class CMultiLayerDamageEffect : public CStatusEffect {
public:
  CMultiLayerDamageEffect(bool f) : CStatusEffect(1000), killsAll(f) { SetLayers(1000); }
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMultiLayerDamage; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt) {}
  virtual void Draw() {}

  bool killsAll;              // +0x34, nothing comes out when the damage is enough for all layers
};

class CNapalmStatusEffect : public CStatusEffect, public CCompoundSprite {
public:
  CNapalmStatusEffect(CTextureManager *textures, void *unknown, float duration, float interval);  // 0x905200
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kNapalm; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e0
  void *unknown1e8;
  float interval;             // +0x1f0
  float time;                 // +0x1f4
};

class CBeeSting : public CStatusEffect, public CCompoundSprite {
public:
  CBeeSting(CTextureManager *textures, float duration, float interval);
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kBeeSting; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  CTextureManager *textures;  // +0x1e0
  char pad1e8[8];
  float interval;             // +0x1f0
  float time;                 // +0x1f4
};

class CStunStatusEffect : public CModifySpeedStatusEffect, public CCompoundSprite {
public:
  CStunStatusEffect(CTextureManager *textures, void *unknown, float duration, int layers);  // 0x907724
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e8
  void *unknown1f0;
};

class CDazeStatusEffect : public CModifySpeedStatusEffect, public CCompoundSprite {
public:
  CDazeStatusEffect(CTextureManager *textures, void *unknown, float duration, int layers);  // 0x902704
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x1e8
  void *unknown1f0;
};

// Health of tile bloons in contested territory.
class CContestedTerritoryStatusEffect : public CModifySpeedStatusEffect {
public:
  CContestedTerritoryStatusEffect(float speed, float health);
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kContestedTerritory; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Draw() {}

  float health;               // +0x40
  float speed44;              // +0x44, same as speed
};

class CParticleEmitter;
namespace PARTICLES { class CFadeWithGrav; }

class CCrippleMOABEffect : public CStatusEffect {
public:
  CCrippleMOABEffect(float duration);              // 0x901814
  virtual ~CCrippleMOABEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kCrippleMOAB; }
  virtual void OnApply();
  virtual void OnRemove() {}
  virtual void Update(const float &dt);
  virtual void Draw();
  virtual float ModifySpeed(float s) const;

  CParticleEmitter *snow;     // +0x38, bosses only
  PARTICLES::CFadeWithGrav *gravity;
};

class CDamageMultiplierStatusEffect : public CStatusEffect {
public:
  CDamageMultiplierStatusEffect(float duration);   // 0x901e20
  virtual ~CDamageMultiplierStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kDamageMultiplier; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  std::vector<CCompoundSprite *> skulls;  // +0x38, the first `playing` are in use
  size_t playing;             // +0x50
  float time;                 // +0x58
  SCompoundSpriteDef *def;    // +0x60
};

class CGlueStatusEffect : public CModifySpeedStatusEffect, public CSprite {
public:
  CGlueStatusEffect(CTextureManager *t, float d, float s, float i, int n, float at = 0)
      : CModifySpeedStatusEffect(kGlue, s, d, n), CSprite(0, 0, 0, 0), textures(t), regrow(false), interval(i),
        time(at), speed18c(s) {
    duration = d;
    left = d;
  }
  virtual CStatusEffect *Clone() const;
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();
  void UpdatePicture();                            // 0x902da8

  CTextureManager *textures;  // +0x178
  bool regrow;                // +0x180, which picture shows
  float interval;             // +0x184, 1 damage each, -1 = none
  float time;                 // +0x188
  float speed18c;             // +0x18c, same as speed
};

class CIceStatusEffect : public CStatusEffect, public CSprite {
public:
  CIceStatusEffect(CTextureManager *t, float d, int n)
      : CStatusEffect(n), CSprite(0, 0, 0, 0), textures(t), regrow(false), wasImmune(false) {
    duration = d;
    left = d;
  }
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kIce; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw();

  CTextureManager *textures;  // +0x170
  bool regrow;                // +0x178
  bool wasImmune;             // +0x179, to sharp hits before the ice
};

// Slows bosses. Clone is not overridden: a copy is a plain CModifySpeedStatusEffect.
class CBossModifySpeedStatusEffect : public CModifySpeedStatusEffect {
public:
  CBossModifySpeedStatusEffect(unsigned flag, float speed, float duration, int layers);  // 0x903eb0
  virtual ~CBossModifySpeedStatusEffect();
  virtual void OnApply();
  virtual void Update(const float &dt);
  virtual void Draw();
  virtual float ModifySpeed(float s) const;

  std::vector<CCompoundSprite *> sprites;  // +0x40, the first `playing` are in use
  std::vector<CVec2> directions;            // +0x58
  size_t playing;             // +0x70
  float spriteTime;           // +0x78
  SCompoundSpriteDef *defs[4];             // +0x80
};

// The Bloonchipper spits the bloon out: it flies from the tower to the track.
class CMoveOnCurveStatusEffect : public CStatusEffect {
public:
  CMoveOnCurveStatusEffect(float duration);        // 0x9047d4
  virtual ~CMoveOnCurveStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMoveOnCurve; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  CBezierCurve curve;         // +0x38
  int layer;              // +0x78, the bloon's before the effect
  float time;                 // +0x7c
};

// Moves the bloon in a straight line to a point farther back on its track.
class CMoveToPathStatusEffect : public CStatusEffect {
public:
  CMoveToPathStatusEffect(unsigned removes = 0, float from = 0, float to = 1);  // 0x904da4
  virtual ~CMoveToPathStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kMoveToPath; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}
  void ChooseTarget();                             // 0x904eb0

  CVec2 position, target, direction;  // +0x34
  bool hasTarget;             // +0x4c
  int layer;              // +0x50, the bloon's before the effect
  unsigned removes;           // +0x54, effects that end when it starts
  float from, to;             // +0x58, the new distance as a part of the old one
};

// Lets the bloon grow back one type at a time.
class CRegenStatusEffect : public CStatusEffect {
public:
  CRegenStatusEffect();                            // 0x905834
  virtual ~CRegenStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kRegen; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  std::deque<unsigned> types; // +0x38, what the bloon was, its type now last
  unsigned lowest;            // +0x68, the lowest type it has been
  float time;                 // +0x6c
  float interval;             // +0x70, seconds per type, -1 = never
};

// The Bloonchipper holds the bloon and damages it.
class CShredBloon : public CStatusEffect {
public:
  CShredBloon(float duration, float interval, unsigned damage, bool allLayers);  // 0x906b08
  virtual ~CShredBloon();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kShredBloon; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}

  float baseInterval;         // +0x34
  float interval;             // +0x38, seconds between hits
  float time;                 // +0x3c
  unsigned hits;              // +0x40, still to come
  unsigned damage;            // +0x44, per hit
  bool allLayers;             // +0x48
  CCompoundSprite *sprite;    // +0x50, MOABs only
};

// The vacuum pulls the bloon to the tower.
class CVacStatusEffect : public CStatusEffect,
                         public CObserver<CBloonPoppedEvent>,
                         public CObserver<CTowerRemovedEvent> {
public:
  CVacStatusEffect(float duration, int layers);    // 0x907c64
  virtual ~CVacStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return kVac; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CTowerRemovedEvent *event, bool &stop);
  void Release(float from);

  CVec2 offset;                // +0x58, from the tower to where the bloon is held
  bool arrived;               // +0x60
  int layer;              // +0x64, the bloon's before the effect
};

// Fires a weapon at the bloon when something happens to it.
class CWeaponStatusEffect : public CStatusEffect {
public:
  enum { kOnApply = 1, kOnPop = 2, kOnRemove = 4, kOnUpdate = 8, kOnLastPop = 0x20, kLastLayerOnly = 0x40 };
  CWeaponStatusEffect(unsigned flag, void *unknown, int when, CWeapon *weapon, const int &layers = -1,
                      const int &delay = 0);       // 0x908ac4
  virtual ~CWeaponStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual unsigned GetFlag() const { return flag; }
  virtual void OnApply();
  virtual void OnRemove();
  virtual void Update(const float &dt);
  virtual void Draw() {}
  virtual void Fire();

  unsigned flag;              // +0x34
  void *unknown38;
  CWeapon *weapon;            // +0x40
  int when;                   // +0x48
  int delay;                  // +0x4c, how many times it is applied without firing
  bool wasPopped;             // +0x50, when applied
};

class CViralFrostStatusEffect : public CWeaponStatusEffect {
public:
  CViralFrostStatusEffect(void *unknown, CWeapon *weapon, float duration, int spreads);  // 0x9085cc
  virtual ~CViralFrostStatusEffect();
  virtual CStatusEffect *Clone() const;
  virtual void Update(const float &dt);
  virtual void Fire();

  int spreads;                // +0x54, bloons it can still jump to
};

class CAbsoluteZeroStatusEffect : public CIceStatusEffect {
public:
  CAbsoluteZeroStatusEffect(CTextureManager *textures, float duration, int layers)
      : CIceStatusEffect(textures, duration, layers) {}
  virtual CStatusEffect *Clone() const {
    CAbsoluteZeroStatusEffect *e = new CAbsoluteZeroStatusEffect(textures, duration, layers);
    e->layers = layers;
    e->layersLeft = layersLeft;
    e->wasImmune = wasImmune;
    return e;
  }
  virtual unsigned GetFlag() const { return kAbsoluteZero; }
};
