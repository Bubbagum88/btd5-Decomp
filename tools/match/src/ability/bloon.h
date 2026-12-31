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
  char pad2c[4];
  float length;                // +0x30, seconds, not checked
  bool playing;                // +0x34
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
  virtual SBloonAbilityInfo *Create(const json_spirit::mObject &object);  // 0x6bf674
  virtual SBloonAbilityInfo *Instantiate(SBloonAbilityInfo *info, int id);
  const SBloonAbilityInfo *GetByType(unsigned type);               // 0x6c2cdc
};

class CBloonFactory : public CBaseFactory<SBloonInfo, CBloon>, public CFlagStringConvertor {
public:
  CBloonFactory();                                         // 0x68e700
  virtual SBloonInfo *Create(const json_spirit::mObject &object);  // 0x6c0704
  virtual CBloon *Instantiate(SBloonInfo *info, int id);

  const SBloonInfo *GetByType(unsigned type);              // 0x6c2ae0, by flag
  void AddAbilities(CBloon *bloon);                        // 0x6c20ac
  void CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out);  // 0x6c28c4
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
  int event;                   // +0x78, 7 = The Crucible
  char pad7c[0x24];
  int round;                   // +0xa0
  char pada4[0x4c];
  bool paused;                 // +0xf0
  char padf1[0x67];
  std::vector<Vec2> placed;    // +0x158, where the player puts towers that a tower makes (offset from Monkey City, not checked)
  char pad170[8];
  bool boosted;                // +0x178, a Tower Boost was used
  char pad179[0x2f];
  int side;                    // +0x1a8, of this player
  char pad1d4[0x1c];
  Opponent opponent;           // +0x1f0
};
// The boss of the event that is played. The name is ours.
struct SBossSetup {
  char pad0[0x58];
  float health;                // +0x58
  int unknown5c;
  int level;                   // +0x60
};
struct CGameSystemPointers {        // CGameSystemPointers
  char pad0[8];
  CTextureManager *textures;   // +0x8
  char pad10[8];
  class CTouchInput *touch;    // +0x18
  struct FrameCounter { char pad[0xfc]; int frame; } *display;  // +0x20
  class CFontManager *fonts;   // +0x28
  class CFileSystem *files;    // +0x30
  class CScreenManager *screens;  // +0x38
  char pad40[0x10];
  class CTransitions *transitions;  // +0x50
  struct RewardSettings { char pad[0x2c]; bool normalRewards; } *settings;  // +0x58
  char pad60[0x18];
  void *net;                   // +0x78, sends messages to the other player
  char pad80[0x38];
  class CLoc *loc;             // +0xb8
  char padc0[8];
  CEventManager *events;       // +0xc8
  char padd0[0x10];
  CBloonManager *bloons;       // +0xe0
  CWeaponTaskManager *tasks;   // +0xe8
  class CTowerManager *towers; // +0xf0
  CRoundManager *rounds;       // +0xf8
  class CPathManager *paths;   // +0x100
  class CAircraftManager *aircraft;  // +0x108
  char pad110[0x18];
  class CDailyQuestManager *quests;  // +0x128
  char pad130[8];
  class CTowerFactory *towerTypes;  // +0x138
  class CWeaponFactory *weapons[2];  // +0x140, by player
  CBloonFactory *bloonTypes;   // +0x150
  char pad158[0x10];
  class CSpecialtyFactory *specialties;  // +0x168
  class CLabFactory *labs;     // +0x170
  char pad178[8];
  class CPlayerProfile *profile;  // +0x180
  union { struct BattleMode *mode; class CGameData *game; };  // +0x188, the numbers of the running game
  const CGameRules *rules;     // +0x190
  class CMap *map;             // +0x198
  char pad1a0[0x10];
  class CGameScreen *screen;   // +0x1b0
  char pad1b8[0x18];
  class BloonAbilityList *bossAbilities;  // +0x1d0
  union { const SBossSetup *boss; class CBossManager *bosses; };  // +0x1d8
  char pad1e0[0x40];
  class CTrackList *tracks;    // +0x220
};

class CStatusEffect;
class CModifierStack;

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
  CIdRing() : used() {}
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
  CBloon(SCompoundSpriteDef *def, Vec2 at);        // 0x779654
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
  float GetRadius() const;                                     // 0x779c78, for projectiles
  float GetTargetRadius() const;                               // 0x779c84, added to the range
  bool CanBeHit() const {
    return !state.frozen && state.canBeHit;
  }
  bool IsInPlay() const { return !popped && CanBeHit(); }
  bool IsHidden() const;                                       // 0x77a624
  bool IsUnderBridge() const;                                  // 0x77a648
  void SetCash(const CModifierStack &m);                       // 0x77a66c

  void ApplyStatus(CStatusEffect *effect, const bool &force);  // 0x779d08
  void RemoveStatus(unsigned flags);                           // 0x779ef8
  void PopLayer(bool onlyUsedUp);                              // 0x779944
  void Draw();                                      // 0x77a060
  void MoveAlongPath(float dt, float speed);                   // 0x77a3e8
  void TakeDamage(float damage, unsigned types, bool force);   // 0x77a6d0
  void SetProperties(unsigned properties);                     // 0x77abc0
  void SetRegrowType(unsigned type) { regrowType = type; }
  void SetDamageTaken(float v) { damageTaken = v; }
  void SetLayer(int s) { layer = s; }
  void SetKiller(unsigned long t, unsigned u) {
    killer = t;
    killerUpgrades = u;
  }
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
  unsigned long killer;        // +0x2e8, type of the tower that popped it
  unsigned killerUpgrades;     // +0x2f0, UpgradeStateBit
  std::map<unsigned, CStatusEffect *> statuses;  // +0x2f8, by flag
  unsigned lastDamageTypes;    // +0x310
  const CPath *path;           // +0x318
  float distance;              // +0x320
  CPathPosition position;      // +0x324
  unsigned pathFlags;          // +0x35c
  CGameSystemPointers *systems;      // +0x360
};
