// What the boss bloons do as they lose health. The class names are in the binary.
#pragma once
#include "status_effect.h"
#include "events.h"

inline float Positive(float v) { return std::max(0.f, v); }

// The original's own pointer that deletes. Its name is ours.
template <class T> class ScopedPtr {
public:
  ScopedPtr(T *p = 0) : ptr(p) {}
  ~ScopedPtr() { delete ptr; }
  void reset(T *p) {
    if (ptr != p) delete ptr;
    ptr = p;
  }
  T *release() {
    T *p = ptr;
    ptr = 0;
    return p;
  }
  T *operator->() const { return ptr; }
  T *get() const { return ptr; }
  operator bool() const { return ptr != 0; }

private:
  T *ptr;
};

class CBloonAbility {
public:
  CBloonAbility(CGameSystemPointers *systems, CBloon *bloon, unsigned type);  // 0x5339f0
  virtual ~CBloonAbility();
  virtual void Update(const float &dt) = 0;
  virtual void DrawTowers() = 0;
  virtual void Draw();

  CBloon *bloon;               // +0x8
  CGameSystemPointers *systems;      // +0x10
  unsigned type;               // +0x18
};

class CSpawnBloonAbility : public CBloonAbility {
public:
  CSpawnBloonAbility(CGameSystemPointers *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<unsigned> types);  // 0x539f44
  virtual ~CSpawnBloonAbility();
  virtual void Update(const float &dt);
  virtual void DrawTowers() {}
  void Spawn();                // 0x53a144

  float health;                // +0x1c, when it was made
  float maxHealth;             // +0x20
  int count, left;             // +0x24
  std::vector<unsigned> types;      // +0x30
};

// A tower under the influence of a boss.
struct AffectedTower {
  int modifier;                // its id in the tower's list
  float left;                  // seconds
  CBaseTower *tower;           // +0x8
  CCompoundSprite *effect;     // +0x10
  float angle;                 // +0x18, a stunned tower keeps it
};

class CStunTowersAbility : public CBloonAbility, public CObserver<CTowerRemovedEvent>,
                           public CObserver<CTowerSoldEvent> {
public:
  CStunTowersAbility(CGameSystemPointers *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<float> delays);  // 0x53b8dc
  virtual ~CStunTowersAbility();
  virtual void Update(const float &dt);
  virtual void DrawTowers();
  virtual void Draw();
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  virtual void On(CTowerSoldEvent *event, bool *stop);
  void UpdateStunned(const float &dt);  // 0x53be58
  void UpdateShots(const float &dt);    // 0x53bfbc
  void Shoot();                         // 0x53c104
  void Stun(CBaseTower *tower);         // 0x53c3cc

  struct Shot {
    Shot() : left(1), tower(0) {}
    float left;                // seconds until it arrives
    CBaseTower *tower;
  };
  ScopedPtr<CCompoundSprite> sprite;  // +0x40, never set
  float health;                // +0x48, when it was made
  float maxHealth;             // +0x4c
  float time;                  // +0x50, since the last shots
  int levels, level;           // +0x54
  std::vector<float> delays;   // +0x60, by level
  std::vector<AffectedTower> stunned;  // +0x78
  std::vector<Shot> shots;     // +0x90
};

class CSlowTowersAbility : public CBloonAbility, public CObserver<CTowerRemovedEvent> {
public:
  CSlowTowersAbility(CGameSystemPointers *systems, CBloon *bloon, unsigned type, int count,
                     std::vector<float> scales, std::vector<int> radii);  // 0x538678
  virtual ~CSlowTowersAbility();
  virtual void Update(const float &dt);
  virtual void DrawTowers();
  virtual void Draw();
  virtual void On(CTowerRemovedEvent *event, bool *stop);
  void UpdateLevel();                   // 0x538d2c
  void UpdateSlowed(const float &dt);   // 0x538e24
  void Pulse();                         // 0x538f4c
  void Slow(CBaseTower *tower);         // 0x53912c

  ScopedPtr<CCompoundSprite> sprite;  // +0x30
  float health;                // +0x38, when it was made
  float maxHealth;             // +0x3c
  int levels, level;           // +0x40
  std::vector<int> radii;      // +0x48, by level
  std::vector<float> scales;   // +0x60, of the time between shots
  std::vector<AffectedTower> slowed;  // +0x78
  float left;                  // +0x90, until the next pulse
};
// Stones that fly off a boss. The class names are in the binary.
class CBossEmitter : public CBasePositionableObject {
public:
  // CBossShieldEmitter, 0x7bd904
  CBossEmitter(CGameSystemPointers *systems, float interval, float b, float c, float d, float e, int count, bool inwards);
  virtual ~CBossEmitter();
  void AddSprite(SSpriteInfo *s) { sprites.push_back(s); }

  int unknownc8[2];
  bool on;                     // +0xd0
  int unknownd4[19];
  std::vector<SSpriteInfo *> sprites;  // +0x120
  int unknown138[10];
};

class CShieldAbility : public CBloonAbility, public CObserver<CBloonDamagedEvent>,
                       public CObserver<CBloonSparkEvent> {
public:
  CShieldAbility(CGameSystemPointers *systems, CBloon *bloon, unsigned type, int count,
                 std::vector<float> shares);  // 0x534ed0
  virtual ~CShieldAbility();
  virtual void Update(const float &dt);
  virtual void DrawTowers();
  virtual void Draw();
  virtual void On(CBloonDamagedEvent *event, bool *stop);
  virtual void On(CBloonSparkEvent *event, bool *stop);
  void UpdateLevel();                       // 0x536c00
  void StandStill();
  void QueuePieces();                       // 0x536dec
  void UpdatePieces(const float &dt);       // 0x5371b0
  void UpdateStart(const float &dt);        // 0x537370

  CCompoundSprite *armour;     // +0x40, frames from none to a full shield
  std::vector<CCompoundSprite *> pieces;  // +0x48, a quarter each
  std::vector<int> queue;      // +0x60, pieces that still have to appear
  CBossEmitter *growing;       // +0x78, stones while the shield grows
  CBossEmitter *breaking;      // +0x80, when a quarter breaks
  float health;                // +0x88, when it was made
  float maxHealth;             // +0x8c
  int levels, level;           // +0x90
  float growTime;              // +0x98, left until the shield is there
  float nextGrow;              // +0x9c, from boss level 11 on
  float breakTime;             // +0xa0
  int bossLevel;               // +0xa4
  ObfuscatedFloat maxShield;   // +0xa8
  ObfuscatedFloat shield;      // +0xb8
  ObfuscatedFloat target;      // +0xc8, what it grows to
  float damageTaken;           // +0xd8, of the bloon without the shield
  std::vector<float> shares;   // +0xe0, by level: part of the shield that comes back
  bool starting;               // +0xf8
  float startTime;             // +0xfc
  int startPiece;              // +0x100
};

// Takes an effect of a boss off a tower.
inline void End(const AffectedTower &t) {
  CCompoundSprite *effect = t.effect;
  int id = t.modifier;
  t.tower->modifiers.Remove(1, id);
  effect->UseMatrixOf(0);
  delete effect;
}
void PlaySound(int id);                      // 0x433794
