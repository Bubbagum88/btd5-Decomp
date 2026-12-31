// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "game_rules.h"
#include "path.h"
#include "mc_min.h"
#include "base_factory.h"
#include "flag_string_convertor.h"
#include "sprite.h"
#include <boost/intrusive/list_hook.hpp>
#include <map>

struct Projectile;
class CBloon;
class CBloon;
struct SBloonInfo {
  SBloonInfo()
      : childStatuses(0), type(0), rbe(0), radius(0), targetRadius(0), speed(0), speedScale(1), hidesInTunnels(true),
        turns(false), health(0) {}
  std::vector<std::string> children;  // what comes out
  unsigned childStatuses;      // +0x18, kRegen and kCamo, for the children
  std::string picture;         // +0x20, SpriteFile
  unsigned type;               // +0x38, one bit per type
  unsigned rbe;                // +0x3c
  float radius;                // +0x40
  float targetRadius;          // +0x44, HitAddon, added to the range of what aims at it
  float speed;                 // +0x48
  float speedScale;            // +0x4c
  bool hidesInTunnels;         // +0x50
  bool turns;                  // +0x51, to the direction of the track
  std::map<int, float> healthTimes;  // +0x58, place in the animation by health left
  std::map<int, CCompoundSprite *> damageSprites;  // +0x70, picture by health left
  mutable float health;        // +0x88
  CBloon *prototype;           // +0x90, bloons are copies of it
};

class CRoundManager {
public:
  char pad0[0x28];
  int round;                   // +0x28
  char pad2c[0x10];
  float length;                // +0x3c, seconds, not checked
  bool playing;                // +0x40, not checked
};
// What towers and upgrades add to the game's numbers. Slot 15 changes the cash for a pop.
class CTowerStats {
public:
  virtual ~CTowerStats();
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
  virtual void vf14();
  virtual float CashPerPop(const float &cash) const;   // slot 15
};
class CEventManager;
class CBloonManager;
class CWeaponTaskManager;
class CWeaponFactory;

class CBloon;
// What the four boss abilities read from their JSON files.
struct SBloonAbilityInfo {
  int count;                           // NumSections, how many times it is used over the life of the boss
  std::vector<std::vector<unsigned> > bloons;  // +0x8, by boss level: bloon types to spawn
  std::vector<float> slowScales;       // +0x20, SlowModifer, of the time between shots
  std::vector<int> slowRadii;          // +0x38, RadiusIncrease
  std::vector<float> stunDelays;       // +0x50, Cooldown, seconds between shots
  std::vector<float> shields;          // +0x68, RegenPercentages
};
class CBloonAbilityFactory : public CBaseFactory<SBloonAbilityInfo, SBloonAbilityInfo>, public CFlagStringConvertor {
public:
  CBloonAbilityFactory();
  virtual SBloonAbilityInfo *Create(const json_spirit::mObject &object);
  virtual SBloonAbilityInfo *Instantiate(SBloonAbilityInfo *);
  const SBloonAbilityInfo *GetByType(unsigned type);
};

class CBloonFactory : public CBaseFactory<SBloonInfo, CBloon>, public CFlagStringConvertor {
public:
  CBloonFactory();
  virtual SBloonInfo *Create(const json_spirit::mObject &object);
  virtual CBloon *Instantiate(SBloonInfo *info);

  const SBloonInfo *GetByType(unsigned type);  // by flag
  CBloon *Make(std::string file);
  void AddAbilities(CBloon *bloon);
  void CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out);
};

struct BloonAbility {
  char pad0[0xa8];
  ObfuscatedFloat maxShield;   // +0xa8
  ObfuscatedFloat shield;      // +0xb8
  float ShieldLeft() const { return shield.Get() / maxShield.Get(); }
};
class BloonAbilityList {
public:
  std::vector<BloonAbility *> Get(int kind) const;
  void RemoveForBloon(CBloon *bloon);
  void Add(class CBloonAbility *a) { abilities.push_back(a); }
  virtual ~BloonAbilityList();
  std::vector<class CBloonAbility *> abilities;     // +0x8
};
struct Opponent {
  Opponent() : unknown18(0) {}
  std::string name;
  unsigned long unknown18;
  std::vector<std::string> unknown20, unknown38;
  std::vector<unsigned> unknown50;
};
struct BattleMode {
  char pad0[0x10];
  double time;                 // +0x10
  char pad18[0x5c];
  int kind;                    // +0x74
  char pad78[0x100];
  bool paused;                 // +0x178
  std::vector<Vec2> placed;    // +0x180, where the player puts towers that a tower makes
  char pad198[0x38];
  int side;                    // +0x1d0, of this player
  char pad1d4[0x1c];
  Opponent opponent;           // +0x1f0
};
struct BattleSystems {
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[8];
  class CTouchInput *touch;    // +0x18
  char pad20[8];
  class CFontManager *fonts;   // +0x28
  void *files;                 // +0x30
  class CScreenManager *screens;  // +0x38
  char pad40[0x88];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  class CTowerManager *towers; // +0xf0
  CRoundManager *rounds;       // +0xf8
  class CPathManager *paths;   // +0x100
  char pad108[0x88];
  const CGameRules *rules;     // +0x190
  char pad198[0x38];
  BloonAbilityList *abilities; // +0x1d0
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
  kDamageMultiplier = 0x10000000
};
enum { kBloonCamo = 1, kBloonRegrow = 2 };
enum { kBloonarius = 0x10000, kBlastapopoulos = 0x20000, kVortex = 0x40000, kDreadbloon = 0x80000 };

struct SByDistanceListTag;
struct SByStrengthListTag;
typedef boost::intrusive::list_base_hook<boost::intrusive::tag<SByDistanceListTag>,
                                         boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ByDistanceHook;
typedef boost::intrusive::list_base_hook<boost::intrusive::tag<SByStrengthListTag>,
                                         boost::intrusive::link_mode<boost::intrusive::auto_unlink> > ByStrengthHook;

template <int N> struct CIdRing {
  struct Pair { unsigned a, b; };
  CIdRing() {
    used.a = 0;
    used.b = 0;
  }
  void Add(unsigned id) {
    ids[used.b] = id;
    used.b = (used.b + 1) % N;
    used.a = used.a >= N ? N : used.a + 1;
  }
  void Add(const CIdRing &o) {
    unsigned n = o.used.a;
    for (unsigned i = 0; i < n; ++i) Add(o.ids[i]);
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
  CBloon(SCompoundSpriteDef *def, Vec2 at);
  virtual ~CBloon();
  virtual void Update(const float &dt);

  unsigned GetTypeFlag() const;
  int GetRBE() const;
  float GetSpeed() const;
  bool WasHitBy(const Projectile &p) const;
  bool WasHitBy(unsigned id) const;
  bool HasReachedEnd() const;
  // Out of the way of the searches, until it is deleted.
  void TakeOut() {
    popped = true;
    flag29a = true;
    ByDistanceHook::unlink();
    ByStrengthHook::unlink();
  }
  float GetRadius() const;  // for projectiles
  float GetTargetRadius() const;  // added to the range
  bool CanBeHit() const {
    return !state.frozen && state.canBeHit;
  }
  bool IsInPlay() const { return !popped && CanBeHit(); }
  bool IsHidden() const;
  bool IsUnderBridge() const;
  void SetCash(const CTowerStats &m);

  void ApplyStatus(CStatusEffect *effect, const bool &force);
  void RemoveStatus(unsigned flags);
  void PopLayer(bool onlyUsedUp);
  void Draw();
  void MoveAlongPath(float dt, float speed);
  void TakeDamage(float damage, unsigned types, bool force);
  void SetProperties(unsigned properties);
  void AddFollower(CBasePositionableObject *o);
  void SetRegrowType(unsigned type) { regrowType = type; }
  void SetDamageTaken(float v) { damageTaken = v; }
  void SetLayer(int s) { layer = s; }
  bool Has(unsigned flag) const { return statusFlags & flag; }
  bool IsImmune(unsigned flags) const { return statusImmunity & flags; }
  bool HasAbility(int n) const { return abilities >> n & 1; }
  bool Regrows() const { return properties >> 1 & 1; }
  void SetDamageSprites(std::map<int, CCompoundSprite *> sprites) { damageSprites = sprites; }
  // Ends an effect at the next update.
  void ExpireStatus(unsigned flag);

  int id;                      // +0x1c8
  CIdRing<16> ancestors;       // +0x1cc
  CIdRing<20> hitBy;           // +0x214, ids of the last projectiles
  int unknown26c;
  const SBloonInfo *def;  // +0x270
  unsigned regrowType;         // +0x278, type to grow back to, 0 = none
  unsigned statusFlags;        // +0x27c
  unsigned statusImmunity;     // +0x280
  unsigned damageImmunity;     // +0x284
  unsigned abilities;          // +0x288, of bosses: 1 spawns bloons, 2 stuns towers, 4 slows them, 8 shield
  unsigned layer;          // +0x28c, 1 on the ground, 2 over the middle, 4 in the air
  unsigned properties;         // +0x290, kBloonCamo, kBloonRegrow
  BloonState state;            // +0x294
  bool offTrack;               // +0x296
  bool flag297;                // +0x297, no movement
  bool popped;                 // +0x298
  bool givesCash;              // +0x299
  bool flag29a;
  float health;                // +0x29c
  float damageTaken;           // +0x2a0, multiplier
  float effectScale;           // +0x2a4, starts at 1, size of the pictures that effects draw on it
  float age;                   // +0x2a8, seconds
  bool boss;                   // +0x2ac
  unsigned cash;               // +0x2b0, for a pop
  float cashWithBonus;         // +0x2b4
  std::map<int, float> healthTimes;              // +0x2b8
  std::map<int, CCompoundSprite *> damageSprites;  // +0x2d0
  void *unknown2e8;
  int unknown2f0;
  std::map<unsigned, CStatusEffect *> statuses;  // +0x2f8, by flag
  unsigned lastDamageTypes;    // +0x310
  const CPath *path;           // +0x318
  float distance;              // +0x320
  CPathPosition position;      // +0x324
  unsigned pathFlags;          // +0x360
  CBasePositionableObject *follower;  // +0x368, goes where the bloon goes; what hangs on it isn't traced
  BattleSystems *systems;      // +0x370
};
