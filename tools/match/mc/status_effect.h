// What a tower's shot leaves on a bloon. Class names are in the binary, member names are ours.
// Rules: btd5/docs/mechanics/status-effects.md, which holds for Monkey City unless
// monkey-city/docs/status-effects.md says otherwise.
#pragma once
#include <deque>
#include "bezier_curve.h"
#include "bloon.h"
#include "bloon_manager.h"
#include "events.h"
#include "targeting_filter.h"
#include "tower_modifiers.h"

class CBaseTower;
struct CColour;
class CWeaponTask;
class CWeaponDefinition;

class CWeapon {
public:
  virtual ~CWeapon();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual CWeapon *Clone() const;     // slot 6
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void Update(const float &dt);  // slot 10
  virtual void vf11();
  virtual void vf12();
  virtual void Fire();                // slot 13
  void GetTasks(int kind, std::vector<CWeaponTask *> &out);  // 0x8eac1c

  float GetTargetRange() const;
  void StartReload();                                        // 0x8ea354
  void ResetCooldown();                                      // 0x8e99c0
  void EnableSubtask(unsigned id);                           // 0x8eacf8
  void DisableSubtask(unsigned id);                          // 0x8ead38
  void AddToBank(int money);                                 // 0x8eb4c4
  void AddModifier(int source, const TowerModifier &m);      // 0x8eae34
  void SetTarget(CBloon *b) { target = b; }
  void SetTime(float t) { activeTime = t; }

  float GetCooldown() const;                                 // 0x8ea7f4
  bool IsShort() const { return ammo < GetMostAmmo(); }
  int GetMostAmmo() const;                                   // 0x8e9964

  char pad8[0x30];
  bool hasAmmo;                       // +0x38
  char pad39[0xf];
  CBaseTower *tower;                  // +0x48
  int slot;                           // +0x50, 0 = the tower's main weapon
  int state;                          // +0x54, 1 = cooling down
  int type;                           // +0x58
  float activeTime;                   // +0x5c
  char pad60[0x58];
  CBloon *target;                     // +0xb8
  char padc0[0xc];
  bool hasTarget;                     // +0xcc
  char padcd[0xf];
  bool ownTargetMode;                 // +0xdc
  int targetMode;                     // +0xe0
  char pade4[3];
  bool manual;                        // +0xe7, the player fires it
  bool runsBetweenRounds;             // +0xe8, tasks count down without a round
  char pade9[0x13];
  int ammo;                           // +0xfc
  char pad100[0x24];
  int beesOut;                        // +0x124
  char pad128[0x3c];
  unsigned tiers;                     // +0x164, that sacrifices gave
  char pad168[0x14];
  float targetRange;                  // +0x17c
  char pad180[0x14];
  float pierceLeft;                   // +0x194, below 1, for the next shot
  float damageLeft;                   // +0x198, below 1, for the next hit
  float shotsLeft;                    // +0x19c, below 1, for the next shot
  CWeaponDefinition *def;              // +0x1a0
};

class CWeaponSlot {
public:
  CWeapon *GetWeapon() const;         // 0x881dbc
  void SetEnabled(bool on) { enabled = on; }
  bool IsEnabled() const { return enabled; }
  void Remove();                      // 0x881c90, its weapon

  char pad0[0x10];
  bool enabled;                       // +0x10
};

class CWeaponDefinition {
public:
  virtual ~CWeaponDefinition();

  char pad8[8];
  CBloonTargetingFilter filter;       // +0x10
};

struct CColour {
  CColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a);  // 0xca6254
  explicit CColour(unsigned rgba);                 // 0xca6270
  CColour(const CColour &o);                       // 0xca6278
  ~CColour();                                      // 0xca62d0
  operator unsigned() const { return *reinterpret_cast<const unsigned *>(this); }
  unsigned char r, g, b, a;
  int unknown4;
};

class CBaseTower : public CBasePositionableObject {
public:
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void AddPops(int pops);     // 0x8795e8
  CWeaponSlot *GetSlot(CWeapon *weapon) const;               // 0x879fa0
  int IndexOf(CWeaponSlot *slot) const;                      // 0x879f6c
  int GetSide() const { return side; }
  Vec2 GetAim() const { return aim; }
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
  void SetTrackPlace(Vec2 at);        // 0x879f60
  void PlaceMade();                   // 0x87bd38
  void AddPop();                      // 0x8793e8
  void AddUser();                     // 0x878760, counts who points to the tower
  void RemoveUser();                  // 0x878770
  unsigned NextRandom();              // 0x87c06c
  float NextRandomUnit() { return NextRandom() / (float)RAND_MAX; }

  char padc8[0x10];
  unsigned seed;                      // +0xd8
  char paddc[4];
  BattleSystems *systems;             // +0xe0
  bool isAircraft;                    // +0xe8
  char pade9[0xf];
  unsigned long type;                 // +0xf8
  char pad100[8];
  std::vector<CBaseTower *> made;     // +0x108, by this tower
  int popCount;                       // +0x120
  char pad124;
  bool unknown125, unknown126;        // used by CChangeTerrainTask
  char pad127[9];
  CBaseTower *carrier;                // +0x130, the tower this one belongs to
  bool unknown138;                    // cleared for a tower that makes others
  char pad139[0xf];
  CCompoundSprite *sprite;            // +0x148
  unsigned colour;                    // +0x150
  char pad154[0x17];
  bool removed;                       // +0x16b
  char pad16c[0xc];
  int upgrades[2];                    // +0x178, left and right path
  char pad180[4];
  ObfuscatedUInt worth;               // +0x184, what was paid
  char pad194[4];
  TowerModifiers modifiers;           // +0x198
  bool changed;                       // +0x1b8, its numbers have to be worked out again
  char pad1b9[0x1b];
  float range;                        // +0x1d4
  char pad1d8[8];
  std::vector<CWeaponSlot *> weapons; // +0x1e0
  char pad1f8[4];
  int targetMode;                     // +0x1fc
  char pad200[0x18];
  bool canTargetCamo;                 // +0x218
  Vec2 aim;                           // +0x21c, where the player points
  Vec2 trackPlace;                    // +0x224, last place on the track that a random shot found, x -1 = none
  char pad22c[0xb4];
  float duration;                     // +0x2e0, below 0 = stays
  char pad2e4[4];
  int side;                           // +0x2e8
  boost::random::minstd_rand0 random; // +0x2ec, of NextRandom
};
class CAircraft : public CBaseTower {
public:
  virtual ~CAircraft();
  void SetBase(CBaseTower *t);        // 0x875db0
  void FlyAround(Vec2 at);            // 0x876edc
  void FlyAlong(const struct FlightPath &p);  // 0x876d90
  void SetPath(int kind, bool restart);       // 0x876fec
  void TakeOff();                     // 0x875df4
  void SetHome(Vec2 at);              // 0x877bc8
  float GetPathLength() const;        // 0x876d7c
  float GetAlong() const { return along; }

  char pad2f0[0x38];
  float along;                        // +0x328, place on the path
  char pad32c[0xa4];
  CBaseTower *base;                   // +0x3d0
  char pad3d8[8];
  bool homing;                        // +0x3e0, flies to bloons
};
inline CBaseTower *CBaseTower::GetBase() { return isAircraft ? static_cast<CAircraft *>(this)->base : this; }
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
  std::vector<Vec2> directions;            // +0x58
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
  int moveState;              // +0x78, the bloon's before the effect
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

  Vec2 position, target, direction;  // +0x34
  bool hasTarget;             // +0x4c
  int moveState;              // +0x50, the bloon's before the effect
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
  virtual void On(CBloonPoppedEvent *event, bool *stop);
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  void Release(float from);

  Vec2 offset;                // +0x58, from the tower to where the bloon is held
  bool arrived;               // +0x60
  int moveState;              // +0x64, the bloon's before the effect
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
