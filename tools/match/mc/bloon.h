// CBloon, a bloon in play. Offsets from the disassembly, member names ours.
#pragma once
#include "game_rules.h"
#include "mc_min.h"
#include "sprite.h"
#include <map>

struct Projectile;
struct BloonDefinition {
  char pad0[0x38];
  unsigned type;               // +0x38, one bit per type
  int rbe;                     // +0x3c
  char pad40[8];
  float speed;                 // +0x48
  float speedScale;            // +0x4c
  char pad50[0x20];
  std::map<int, SSpriteInfo *> damageSprites;  // +0x70, picture by health left
};

class CRoundManager;
struct CPathPosition {
  Vec2 step;                   // between the points before and after
  Vec2 position;               // +0x8
  unsigned flags;              // +0x10
  float t;                     // +0x14, between the two points
  int unknown18;
  float distance;              // +0x1c
  int unknown20[6];
};

class CPath {
public:
  float Length() const;        // 0x90adf0
  CPathPosition GetPosition(const float &distance) const;  // 0x90ae74
};

class CEventManager;
class CBloonManager;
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
};

class CStatusEffect;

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

class CBloon : public CCompoundSprite {
public:
  unsigned GetTypeFlag() const;
  int GetRBE() const;
  float GetSpeed() const;
  bool WasHitBy(const Projectile &p) const;
  bool HasReachedEnd() const;

  void ApplyStatus(CStatusEffect *effect, const bool &force);  // 0x779d08
  void RemoveStatus(unsigned flags);                           // 0x779ef8
  void TakeDamage(float damage, unsigned types, bool all);     // 0x77a6d0
  void SetProperties(unsigned properties);                     // 0x77abc0
  void SetRegrowType(unsigned type) { regrowType = type; }
  void SetMoveState(int s) { moveState = s; }
  bool Has(unsigned flag) const { return statusFlags & flag; }
  bool IsImmune(unsigned flags) const { return statusImmunity & flags; }
  bool Regrows() const { return properties >> 1 & 1; }
  void SetDamageSprites(std::map<int, SSpriteInfo *> sprites) { damageSprites = sprites; }
  // Ends an effect at the next update.
  void ExpireStatus(unsigned flag);

  char pad1a8[0x6c];
  unsigned hitBy[20];          // +0x214, ids of the last projectiles
  unsigned hitCount;           // +0x264
  char pad268[8];
  const BloonDefinition *def;  // +0x270
  unsigned regrowType;         // +0x278, type to grow back to, 0 = none
  unsigned statusFlags;        // +0x27c
  unsigned statusImmunity;     // +0x280
  unsigned damageImmunity;     // +0x284
  char pad288[4];
  int moveState;               // +0x28c
  unsigned properties;         // +0x290, kBloonCamo, kBloonRegrow
  bool flag294, flag295;
  bool offTrack;               // +0x296
  bool flag297;
  bool popped;                 // +0x298
  bool givesCash;              // +0x299
  float health;                // +0x29c
  float damageTaken;           // +0x2a0, multiplier
  char pad2a4[4];
  bool boss;                   // +0x2a8
  char pad2a9[0x27];
  std::map<int, SSpriteInfo *> damageSprites;    // +0x2d0
  std::map<unsigned, CStatusEffect *> statuses;  // +0x2e8, by flag
  char pad300[8];
  const CPath *path;           // +0x308
  float distance;              // +0x310
  char pad314[0x3c];
  BattleSystems *systems;      // +0x350
};

