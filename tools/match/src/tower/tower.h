// CBaseTower, CWeapon and what they hold, in BTD5. Class names are in the binary, member names are
// ours. Offsets from the constructors 0x4b67e8 and 0x530b38 and from the functions that use them.
#pragma once
#include <list>
#include <map>
#include <string>
#include <vector>
#include "bloon.h"
#include "geometry.h"
#include <boost/random/linear_congruential.hpp>
#include "events.h"
#include "positionable.h"
#include "sprite.h"
#include "targeting_filter.h"
#include "tower_modifiers.h"

class CBaseTower;
class CWeaponTask;
class CAircraft;
class CWeaponFactory;
struct SWeaponInfo;
struct NetSyncList;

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
  CWeapon(BattleSystems *s, CWeaponFactory *f);                 // 0x530b38
  virtual ~CWeapon();                                        // 0x530d18
  virtual void On(CRoundStartedEvent *event, bool *stop);    // 0x530f38
  virtual CWeapon *Clone() const;                            // slot 6, 0x532b90
  virtual void On(CRoundEndedEvent *event, bool *stop);      // 0x530ffc
  virtual void On(CTowerSpawnedEvent *event, bool *stop);    // 0x5310d4
  virtual void SetTower(CBaseTower *t, bool observe);        // 0x5311ec
  virtual bool Update(const float &dt);                      // slot 10, 0x531474, true if it was fired
  virtual void Draw();                                       // 0x531c00
  virtual void DrawRange();                                  // 0x531d44
  virtual void Fire();                                       // slot 13, 0x53228c
  virtual bool CanFire(CBloon *b);                           // 0x5318fc, and gets ready to

  void ResetCooldown();                                      // 0x530fc0
  void ForgetAnnounced();                                    // 0x531300
  void Announce();                                           // 0x531308
  CBaseTower *GetTower() const;                              // 0x531380
  void AimAtTarget();                                        // 0x531388
  void StartReload();                                        // 0x531730
  void UpdateSprite(const float &dt);                        // 0x53181c
  void PlaySprite();                                         // 0x531b54
  void SetSprite(CCompoundSprite *s);                        // 0x532a04
  void AddTask(CWeaponTask *task);                           // 0x531f48
  void GetTasks(int kind, std::vector<CWeaponTask *> &out);  // 0x531f8c
  void RemoveTask(CWeaponTask *task);                        // 0x5320c8
  void EnableSubtask(unsigned id);                           // 0x532124
  void DisableSubtask(unsigned id);                          // 0x53215c
  Vec2 GetMuzzle() const;                                    // 0x532194
  void AddModifier(int every, const CTowerStatModifier &m);  // 0x532240, for every n-th shot
  unsigned RollMonkeyMoney();                                // 0x5328a8
  void AddToBank(int money);                                 // 0x532970
  void PayBank();                                            // 0x53298c


  void SetTarget(CBloon *b) { target = b; }
  Vec2 GetDirection() const { return direction; }
  float GetCooldown() const;
  bool IsHeld() const;                // the tower's mode keeps it from firing
  bool IsEmpty() const { return mostAmmo > 0 && ammo == 0; }
  bool AimsItself() const { return aimsItself; }
  float GetTargetRange() const;
  float GetHalfArc() const;
  bool CanTargetCamo() const;

  enum { kFiring, kCooling, kReady };
  BattleSystems *systems;             // +0x30
  CWeaponFactory *factory;            // +0x38
  bool automatic;                     // +0x40, fires without the player
  Vec2 spriteOffset;                  // +0x44, from the tower
  CBaseTower *tower;                  // +0x50
  int state;                          // +0x58
  unsigned type;                      // +0x5c, WeaponType
  float activeTime;                   // +0x60, in this state
  std::list<CWeaponTask *> tasks;     // +0x68, under way
  int mostTasks;                      // +0x80, below 0 = any number
  CEnabledSubtaskFilter enabled;      // +0x88
  CBloon *target;                     // +0xc0
  Vec2 direction;                     // +0xc8, of the last shot
  float halfArc;                      // +0xd0, for target mode 0x100
  bool hasTarget;                     // +0xd4, shots start at the target
  UpgradeCounts upgrades;             // +0xd8, of its tower that changed its tasks
  Own<bool> camo;                     // +0xe0, whether it sees them
  Own<int> targetMode;                // +0xe4
  bool alongTower;                    // +0xec, fires where the tower looks
  bool turnsSprite;                   // +0xed
  bool needsTarget;                   // +0xee
  bool manual;                        // +0xef, the player fires it
  bool announced;                     // +0xf0, as a manual weapon
  bool reloadsEachRound;              // +0xf1
  int mostAmmo;                       // +0xf4, below 0 = no limit
  int ammo;                           // +0xf8
  bool IsOutOfAmmo() const { return mostAmmo > 0 && ammo == 0; }
  CCompoundSprite *sprite;            // +0x100
  bool animatesParts;                 // +0x108
  bool playing;                       // +0x109
  bool keepsFrame;                    // +0x10a, after the animation
  bool drawnEmpty;                    // +0x10b, also without ammunition
  Vec2 muzzle;                        // +0x10c, relative to the sprite
  float muzzleAngle;                  // +0x114
  bool aimsItself;                    // +0x118, not the tower
  bool firesInRounds;                 // +0x119, without a target
  unsigned mostShots;                 // +0x11c, out at once, 0 = any number
  unsigned shotsOut;                  // +0x120
  std::map<unsigned, CTowerStatModifier> everyNth;  // +0x128
  bool firesByRounds;                 // +0x140, at the end of every n-th round
  unsigned roundsBetween, roundsWaited;  // +0x144
  unsigned bankSize;                  // +0x14c
  unsigned bank;                      // +0x150
  float interest;                     // +0x154, factor per round
  unsigned monkeyMoney;               // +0x158, that its collectables still hold
  int drops;                          // +0x15c, over which it is spread, below 1 = random amounts
  float leastDrop, mostDrop;          // +0x160
  unsigned tiers;                     // +0x168, that sacrifices gave
  bool startsCooling;                 // +0x16c, and only counts in rounds
  float targetRange;                  // +0x170
  float fireDelay;                    // +0x174
  float cooldown;                     // +0x178
  bool goesWhenEmpty;                 // +0x17c
  bool canTargetHidden;               // +0x17d
  bool showsRange;                    // +0x17e
  bool sharesRanges;                  // +0x17f
  int heldModes;                      // +0x180, target modes in which it doesn't fire
  unsigned cost;                      // +0x184, CostToFire
  int slot;                           // +0x188
  SWeaponInfo *def;                   // +0x190
};

class CWeaponSlot {
public:
  CWeaponSlot(int i);                 // 0x4beea8
  CWeaponSlot(CWeapon *w, int i);     // 0x4beec4
  virtual ~CWeaponSlot();             // 0x4beee8
  void Remove();                      // 0x4bef08, its weapon
  CWeapon *GetWeapon() const;         // 0x4befc4
  void Set(CWeapon *w);               // 0x4befcc, removes the one before
  void SetEnabled(bool on) { enabled = on; }
  bool IsEnabled() const { return enabled; }

  CWeapon *weapon;                    // +0x8
  bool enabled;                       // +0x10
  int index;                          // +0x14
};

struct CColour {
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
  explicit CColour(unsigned rgba);
  CColour(const CColour &o);
  ~CColour();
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
class CBaseTower : public CBasePositionableObject,
                   public CObserver<CBloonEscapedEvent>,
                   public CObserver<CTowerRemovedEvent> {
public:
  CBaseTower(int player);             // 0x4b67e8
  virtual ~CBaseTower();              // 0x4b6b50
  virtual void Update(const float &dt);                // 0x4b7da0
  virtual void OnRemoved();           // slot 48, 0x4b997c
  virtual int GetPops() const;        // slot 49, 0x4b99a8
  virtual void SetPops(int pops);     // slot 50, 0x4b4bcc
  virtual void AddPops(int pops, CBloon *bloon);           // slot 51, 0x4b718c
  virtual void On(CBloonEscapedEvent *event, bool *stop);  // slot 52, 0x4b9594
  virtual void On(CTowerRemovedEvent *event, bool *stop);  // slot 53, 0x4b77f8, its source is gone
  virtual void SendAim(NetSyncList &out);                  // slot 54, 0x4b976c

  void AddUser();                     // 0x4b67c8, counts who points to the tower
  void RemoveUser();                  // 0x4b67d8
  void RemoveMade();                  // 0x4b6e84
  void RemoveWeapons();
  void WeaponFires(CWeaponSlot *slot);         // 0x4b6f10, starts the animation
  void PlayAnimation();               // 0x4b6f98
  void WeaponReady(CWeaponSlot *slot);         // 0x4b7074, resets it
  void WeaponCools(CWeaponSlot *slot);         // 0x4b7188, empty
  void SetTargetMode(int mode, bool fire);     // 0x4b72a0
  void FireHeldWeapons(bool unknown); // 0x4b7320
  void ForgetAnnounced();             // 0x4b73fc, its manual weapons
  void Announce();                    // 0x4b7448, its manual weapons
  bool HasManualWeapon() const;       // 0x4b7494
  void Start();                       // 0x4b74f4, after it is placed
  void EnableWeapons();               // 0x4b7650
  void SetSource(CBaseTower *t);      // 0x4b7798, goes when that one goes
  void SetSystems(BattleSystems *s);  // 0x4b7840
  void MoveMade(Vec2 to);             // 0x4b7894
  void TurnMade(float degrees);       // 0x4b78ec
  void ShowRange(bool on);            // 0x4b793c
  void SetRangeColour(CColour c);       // 0x4b7944
  void SetDuration(float t) { duration = t; }
  void SetColour(CColour c) { colour = c; }
  void SetSprite(CCompoundSprite *s);          // 0x4b79f8
  void SetAim(Vec2 at);               // 0x4b7b64, turns to it
  void SetTrackPlace(Vec2 at);        // 0x4b7c4c
  int IndexOf(CWeaponSlot *slot) const;        // 0x4b7c58
  CWeaponSlot *GetSlot(CWeapon *weapon) const;  // 0x4b7c90
  Vec2 GetMuzzle() const;             // 0x4b7cec
  void UpdateTimer(const float &dt);  // 0x4b7d88
  bool Shoot(const float &dt, CWeapon *weapon);        // 0x4b838c
  CBloon *FindTarget(CWeapon *weapon, const Vec2 &at, const float &range) const;  // 0x4b881c
  float GetWeaponRange() const;       // 0x4b8b58, the longest
  void DrawRange();                   // 0x4b8c78
  void Draw();                  // 0x4b8f20
  PlaceRect GetPlace() const;         // 0x4b9190
  void AddMade(CBaseTower *t);        // 0x4b9238
  void RemoveMade(CBaseTower *t);     // 0x4b934c
  void PlaceMade();                   // 0x4b93c0
  void CountUpgrade(unsigned path);   // 0x4b9418
  void ResetAnimation();              // 0x4b94b8
  void OnBloonEscape(CBloon *bloon);  // 0x4b9634
  unsigned NextRandom();              // 0x4b98c4
  void Highlight(bool on);            // 0x4b98fc, larger

  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }
  // Calls through this one go through the vtable.
  const CModifierStack &GetModifiers() const { return modifiers; }
  int GetPlayer() const { return player; }
  unsigned long GetType() const { return type; }
  Vec2 GetAim() const { return aim; }
  Vec2 GetTrackPlace() const { return trackPlace; }
  bool CanTargetCamo() const { return modifiers.CanTargetCamo(canTargetCamo); }
  void AddTargetMode(unsigned m) { targetModes.push_back(m); }
  float GetPlacementRadius() const { return radius; }  // without modifiers
  float GetRadius() const { return modifiers.GetPlacementWidth(radius); }
  float GetWidth() const { return modifiers.GetPlacementWidth(width); }
  // The original asks for the width here too, so nothing ever calls GetPlacementHeight.
  float GetHeight() const { return modifiers.GetPlacementWidth(height); }
  bool CanGo() const { return unknown135 && !unknown136; }
  CBaseTower *GetBase();
  void MarkChanged() {
    changed = true;
    unsigned n = made.size();
    for (unsigned i = 0; i < n; ++i) made[i]->changed = true;
  }
  const int &GetUpgrades(int path) const { return upgrades[path]; }
  void RemoveTimer() {
    CBasePositionableObject *t = timer;
    timer = 0;
    if (t) {
      t->vf9();
      delete t;
    }
  }

  unsigned seed;                      // +0xe8
  BattleSystems *systems;             // +0xf0
  bool isAircraft;                    // +0xf8
  bool noUpgrades;                    // +0xf9
  int users;                          // +0xfc, who point to it
  int towerId;                        // +0x100
  unsigned long type;                 // +0x108
  unsigned upgradeBit;                // +0x110, UpgradeStateBit of its upgrades
  bool active;                        // +0x114
  std::vector<CBaseTower *> made;     // +0x118, by this tower
  unsigned popCount;                  // +0x130
  bool showsRange;                    // +0x134
  bool unknown135, unknown136, unknown137;
  bool canSpot;                       // +0x138, CanSpotForTowers
  CBaseTower *spotter;                // +0x140, the tower in whose range the target is, while firing
  bool unknown148;
  CBasePositionableObject *timer;     // +0x150, while it is being built
  CCompoundSprite *sprite;            // +0x158
  CColour colour;                     // +0x160
  CColour rangeColour;                // +0x164
  ShownRange shownRange;              // +0x168
  bool playing;                       // +0x170, its animation
  bool skipsFirstFrame;               // +0x171
  bool keepsFrame;                    // +0x172
  int animationSlot;                  // +0x174
  bool animatesParts;                 // +0x178
  bool weaponsOnTop;                  // +0x179
  bool confirmsUpgrade;               // +0x17a
  float lifetime;                     // +0x17c, below 0 = stays
  float lived;                        // +0x180
  bool removed;                       // +0x184
  bool firesAndGoes;                  // +0x185, FireWeaponsAndDestroy
  int popsToGo;                       // +0x188, DestroyAfterPops, not above 0 = stays
  int unknown18c;
  int upgrades[2];                    // +0x190, left and right path
  unsigned upgrading;                 // +0x198, path of the upgrade that is being bought
  unsigned worth;                     // +0x19c, what was paid
  CModifierStack modifiers;           // +0x1a0
  bool changed;                       // +0x1c8, its numbers have to be worked out again
  bool inWater;                       // +0x1c9, it can stand in water
  TowerGround ground;                 // +0x1ca
  bool ignoredByOthers;               // +0x1cc, they can stand where it is
  bool canStack;                      // +0x1cd, CanBePlacedMultipleTimes
  bool isRound;                       // +0x1ce, else its place is width by height
  float radius;                       // +0x1d0, of its place
  float width, height;                // +0x1d4
  std::vector<CWeaponSlot *> weapons; // +0x1e0
  bool isPreview;                     // +0x1f8
  int targetMode;                     // +0x1fc
  std::vector<unsigned> targetModes;  // +0x200, it can be set to
  bool canTargetCamo;                 // +0x218
  bool turns;                         // +0x219, to its target
  Vec2 aim;                           // +0x21c, where the player points
  Vec2 trackPlace;                    // +0x224, last place on the track that a random shot found, x -1 = none
  bool firesFromTarget;               // +0x22c, TargetIsWeaponOrigin
  bool firesInSequence;               // +0x22d, FiresWeaponsInSequence
  std::vector<int> heldWeapons;       // +0x230, PlacementFiringSequence
  std::vector<std::vector<int> > groups;  // +0x248
  std::vector<unsigned> turn;         // +0x260, place in each group
  std::vector<int> goneSlots;         // +0x278, SlotsToFireOnDestroyAfterPops
  Vec2 muzzle;                        // +0x290, the point FirePosition of its sprite
  float muzzleAngle;                  // +0x298
  std::vector<int> escapeSlots;       // +0x2a0, SlotsToFireOnBloonEscape
  std::vector<int> everyNthSlots;     // +0x2b8, SlotsToFireEveryNShots
  unsigned everyShots;                // +0x2d0, NumberOfShotsToFire
  unsigned shots;                     // +0x2d4, since then
  CBaseTower *source;                 // +0x2d8, gets its pops
  bool hasDuration;                   // +0x2e0
  float duration;                     // +0x2e4
  boost::random::minstd_rand random; // +0x2e8, of NextRandom
  bool aimChanged;                    // +0x2ec, not sent yet
  bool highlighted;                   // +0x2ed, drawn larger
  bool needsWater;                    // +0x2ee, cleared when its modifier is gone
  float highlightScale;               // +0x2f0
  int player;                         // +0x2f4
};

inline bool CWeapon::IsHeld() const { return (heldModes & tower->targetMode) != 0; }
inline float CWeapon::GetCooldown() const {
  return manual ? tower->GetModifiers().GetAbilityCooldown(cooldown) : tower->GetModifiers().GetCooldown(cooldown);
}
inline bool CWeapon::CanTargetCamo() const { return camo.set ? camo.value : tower->CanTargetCamo(); }
inline float CWeapon::GetTargetRange() const { return tower->GetModifiers().GetTargetRange(targetRange); }
inline float CWeapon::GetHalfArc() const { return tower->GetModifiers().GetWeaponTargetingArc(halfArc * 2) * 0.5f; }
