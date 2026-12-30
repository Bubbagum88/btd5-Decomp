// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "game_rules.h"
#include "path.h"
#include "mc_min.h"
#include "sprite.h"
#include <boost/intrusive/list_hook.hpp>
#include <map>

struct Projectile;
class CBloon;
struct BloonDefinition {
  std::vector<std::string> children;  // what comes out
  char pad18[0x20];
  unsigned type;               // +0x38, one bit per type
  int rbe;                     // +0x3c
  char pad40[8];
  float speed;                 // +0x48
  float speedScale;            // +0x4c
  bool hidesInTunnels;         // +0x50
  bool turns;                  // +0x51, to the direction of the track
  char pad52[6];
  std::map<int, float> healthTimes;  // +0x58, place in the animation by health left
  std::map<int, CCompoundSprite *> damageSprites;  // +0x70, picture by health left
  float health;                // +0x88
};

class CRoundManager {
public:
  char pad0[0x50];
  ObfuscatedInt round;         // +0x50
};
class CEventManager;
class CBloonManager;
class CWeaponTaskManager;
class CWeaponFactory;

class CBloonFactory {
public:
  virtual ~CBloonFactory();
  virtual void vf2();
  virtual const BloonDefinition *Get(std::string type);
};

struct BloonAbility {
  char pad0[0xa8];
  ObfuscatedFloat maxShield;   // +0xa8
  ObfuscatedFloat shield;      // +0xb8
  float ShieldLeft() const { return shield.Get() / maxShield.Get(); }
};
class BloonAbilityList {
public:
  std::vector<BloonAbility *> Get(int kind) const;  // 0x705e98
  void RemoveForBloon(CBloon *bloon);               // 0x705df0
};
struct BattleMode {
  char pad0[0x74];
  int kind;                    // +0x74
};
struct BattleSystems {
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[0x20];
  void *unknown30;
  class CScreenManager *screens;  // +0x38
  char pad40[0x88];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  char padf0[8];
  CRoundManager *rounds;       // +0xf8
  char pad100[0x60];
  CWeaponFactory *weapons;     // +0x160
  CBloonFactory *bloonTypes;   // +0x168
  char pad170[0x40];
  struct BattleMode *mode;     // +0x1b0
  const CGameRules *rules;     // +0x1b8
  char pad1c0[0x10];
  class CTrackScreen *track;   // +0x1d0
  char pad1d8[0x40];
  BloonAbilityList *abilities; // +0x218
};

class CStatusEffect;
class TowerModifiers;

enum {
  kIce = 1, kGlue = 2, kGlueOnTrack = 4, kNapalm = 8, kMoveToPath = 0x10, kStun = 0x20,
  kCrippleMOAB = 0x40, kViralFrost = 0x80, kIceShards = 0x100, kRegen = 0x200, kCamo = 0x400,
  kMultiLayerDamage = 0x800, kPermafrost = 0x1000, kSlow = 0x2000, kSabotage = 0x4000,
  kSignalFlare = 0x8000, kBeeTarget = 0x10000, kBeeSting = 0x20000, kAbsoluteZero = 0x40000,
  kAbsoluteZeroPermafrost = 0x80000, kFoam = 0x100000, kShredBloon = 0x200000,
  kMoveOnCurve = 0x400000, kDaze = 0x800000, kVac = 0x1000000, kFreeplay = 0x2000000,
  kBloonChipperSuck = 0x4000000, kDamageOverTime = 0x8000000,
  kContestedTerritory = 0x10000000, kDamageMultiplier = 0x20000000
};
enum { kBloonCamo = 1, kBloonRegrow = 2 };

struct SByDistanceListTag;
struct SByStrengthListTag;
typedef boost::intrusive::list_base_hook<boost::intrusive::tag<SByDistanceListTag>,
                                         boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ByDistanceHook;
typedef boost::intrusive::list_base_hook<boost::intrusive::tag<SByStrengthListTag>,
                                         boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ByStrengthHook;

template <int N> struct CIdRing {
  struct Pair { unsigned a, b; };
  CIdRing() : used() {}
  void Add(unsigned id) {
    ids[used.b] = id;
    used.b = (used.b + 1) % N;
    used.a = used.a >= N ? N : used.a + 1;
  }
  int ids[N];
  Pair used;                   // how many, and where the next one goes
};

struct BloonState {
  BloonState() : frozen(false), canBeHit(true) {}
  bool frozen;                 // no movement and no effects
  bool canBeHit;
};

class CBloon : public CCompoundSprite, public ByDistanceHook, public ByStrengthHook {
public:
  CBloon(SCompoundSpriteDef *def, Vec2 at);        // 0x779654
  virtual ~CBloon();
  virtual void Update(const float &dt);

  unsigned GetTypeFlag() const;
  int GetRBE() const;
  float GetSpeed() const;
  bool WasHitBy(const Projectile &p) const;
  bool WasHitBy(unsigned id) const;
  bool HasReachedEnd() const;
  float GetRadius() const;                                     // 0x779c78, for projectiles
  float GetTargetRadius() const;                               // 0x779c84, added to the range
  bool CanBeHit() const {
    return !state.frozen && state.canBeHit;
  }
  bool IsInPlay() const { return !popped && CanBeHit(); }
  bool IsHidden() const;                                       // 0x77a624
  bool IsUnderBridge() const;                                  // 0x77a648
  void SetCash(const TowerModifiers &m);                       // 0x77a66c

  void ApplyStatus(CStatusEffect *effect, const bool &force);  // 0x779d08
  void RemoveStatus(unsigned flags);                           // 0x779ef8
  void PopLayer(bool onlyUsedUp);                              // 0x779944
  void DrawWithEffects();                                      // 0x77a060
  void MoveAlongPath(float dt, float speed);                   // 0x77a3e8
  void TakeDamage(float damage, unsigned types, bool force);   // 0x77a6d0
  void SetProperties(unsigned properties);                     // 0x77abc0
  void SetRegrowType(unsigned type) { regrowType = type; }
  void SetMoveState(int s) { moveState = s; }
  bool Has(unsigned flag) const { return statusFlags & flag; }
  bool IsImmune(unsigned flags) const { return statusImmunity & flags; }
  bool Regrows() const { return properties >> 1 & 1; }
  void SetDamageSprites(std::map<int, CCompoundSprite *> sprites) { damageSprites = sprites; }
  // Ends an effect at the next update.
  void ExpireStatus(unsigned flag);

  int id;                      // +0x1c8
  CIdRing<16> ancestors;       // +0x1cc
  CIdRing<20> hitBy;           // +0x214, ids of the last projectiles
  int unknown26c;
  const BloonDefinition *def;  // +0x270
  unsigned regrowType;         // +0x278, type to grow back to, 0 = none
  unsigned statusFlags;        // +0x27c
  unsigned statusImmunity;     // +0x280
  unsigned damageImmunity;     // +0x284
  int unknown288;
  int moveState;               // +0x28c
  unsigned properties;         // +0x290, kBloonCamo, kBloonRegrow
  BloonState state;            // +0x294
  bool offTrack;               // +0x296
  bool flag297;                // +0x297, no movement
  bool popped;                 // +0x298
  bool givesCash;              // +0x299
  bool flag29a;
  float health;                // +0x29c
  float damageTaken;           // +0x2a0, multiplier
  float age;                   // +0x2a4, seconds
  bool boss;                   // +0x2a8
  unsigned cash;               // +0x2ac, for a pop
  float cashWithBonus;         // +0x2b0
  std::map<int, float> healthTimes;              // +0x2b8
  std::map<int, CCompoundSprite *> damageSprites;  // +0x2d0
  std::map<unsigned, CStatusEffect *> statuses;  // +0x2e8, by flag
  unsigned lastDamageTypes;    // +0x300
  const CPath *path;           // +0x308
  float distance;              // +0x310
  CPathPosition position;      // +0x314
  unsigned pathFlags;          // +0x34c
  BattleSystems *systems;      // +0x350
};
