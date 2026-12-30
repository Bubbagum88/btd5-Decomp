// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "game_rules.h"
#include "mc_min.h"
#include "sprite.h"
#include <boost/intrusive/list_hook.hpp>
#include <map>

struct Projectile;
class CBloon;
struct BloonDefinition {
  char pad0[0x38];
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
};

class CRoundManager;
struct PathLink {
  PathLink(int a_, int b_) : a(a_), b(b_) {}
  PathLink &operator=(const PathLink &o) {
    a = o.a;
    b = o.b;
    return *this;
  }
  int a, b;
};
struct PathInts {
  PathInts() : a(0), b(0), c(0), d(0) {}
  PathInts &operator=(const PathInts &o) {
    a = o.a;
    b = o.b;
    c = o.c;
    d = o.d;
    return *this;
  }
  int a, b, c, d;
};
struct CPathPosition {
  CPathPosition();             // 0x90a59c
  Vec2 step;                   // between the points before and after
  Vec2 position;               // +0x8
  unsigned flags;              // +0x10, bits 9 to 11 tell where the track is hidden
  float t;                     // +0x14, between the two points
  unsigned kind;               // +0x18, becomes the bloon's move state
  float distance;              // +0x1c
  PathInts unknown20;
  PathLink link;               // +0x30
};

class CPath {
public:
  float Length() const;        // 0x90adf0
  CPathPosition GetPosition(const float &distance) const;  // 0x90ae74
  // The same, searched from the last position on.
  CPathPosition GetPosition(const float &distance, const CPathPosition &last) const;  // 0x90b240
};

class CEventManager;
class CBloonManager;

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
struct BattleSystems {
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[0xb8];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  char pade8[0x10];
  CRoundManager *rounds;       // +0xf8
  char pad100[0xb8];
  const CGameRules *rules;     // +0x1b8
  char pad1c0[0x58];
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

struct CHitList {
  struct Pair { unsigned a, b; };
  CHitList() : unknown0(), used() {}
  Pair unknown0;
  unsigned ids[20];
  Pair used;                   // how many, and where the next one goes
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
  char pad1cc[0x40];
  CHitList hitBy;              // +0x20c, ids of the last projectiles
  int unknown26c;
  const BloonDefinition *def;  // +0x270
  unsigned regrowType;         // +0x278, type to grow back to, 0 = none
  unsigned statusFlags;        // +0x27c
  unsigned statusImmunity;     // +0x280
  unsigned damageImmunity;     // +0x284
  int unknown288;
  int moveState;               // +0x28c
  unsigned properties;         // +0x290, kBloonCamo, kBloonRegrow
  bool frozen;                 // +0x294, no movement and no effects
  bool flag295;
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
