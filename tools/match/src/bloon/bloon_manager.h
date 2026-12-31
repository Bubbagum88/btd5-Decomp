// Keeps the bloons of a battle and finds them for towers and projectiles. Every update sorts them
// into the cells of a grid of 24 x 16 over the screen. Class names are in the binary, member names are ours.
#pragma once
#include "bloon.h"
#include "targeting_filter.h"
#include <boost/intrusive/list.hpp>
#include <vector>

class CSprite;
template <class T> class ObjectManager {
public:
  ObjectManager() : systems(0) {}
  virtual ~ObjectManager() { ObjectManager<T>::Clear(); }
  virtual void Add(T object) { objects.push_back(object); }
  virtual void Remove(T object) {
    typename std::vector<T>::iterator i = std::find(objects.begin(), objects.end(), object);
    if (i != objects.end()) objects.erase(i);
  }
  virtual void Clear() {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) {
      if (*i) {
        delete *i;
        *i = 0;
      }
    }
    objects.clear();
  }
  virtual void Update(const float &dt) {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Update(dt);
  }
  virtual void Draw() {
    for (typename std::vector<T>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Draw();
  }
  virtual void SetSystems(CGameSystemPointers *s) { systems = s; }

  std::vector<T> objects;     // +0x8
  CGameSystemPointers *systems;     // +0x20
};

class CBloonEffects {
public:
  CBloonEffects(CTextureManager *textures, unsigned most);  // 0x42b9fc
  ~CBloonEffects();                                // 0x42bd5c
  void Update(const float &dt);                    // 0x42be9c
  void Draw();                                     // 0x42bf3c
  void AddPop(const Vec2 &at);                     // 0x42c048
  void AddSpark(const Vec2 &at, float angle);      // 0x42c0f0
  void AddOtherSpark(const Vec2 &at, float angle);  // 0x42c198, with the same picture
  void Clear();                                    // 0x42c240

private:
  struct Effect {
    CSprite *sprite;
    float left;                                    // +0x8, seconds
    bool shown;                                    // +0xc
  };
  unsigned most;                                   // of each kind at a time
  Effect *pops, *sparks, *otherSparks;             // +0x8
};

class C_GameSFXManager {
public:
  static C_GameSFXManager *Get();                  // 0x768ab8
  int Find(std::string name);               // 0x76991c
  void Play(int sound);                            // 0x768c74
};
struct ScreenSize {
  int width, height;
  char pad8[0x24];
  float scale;                 // +0x2c, from the units of the game's files
  char pad30[0x10];
  int device;                  // +0x40, 0 = phone, 1 = iPad
  int unknown44;               // a width
  char pad48[4];
  int wideWidth;               // +0x4c, name guessed
  char pad50[0x10];
  bool unknown60;
};
ScreenSize &GetScreenSize();                       // 0xbbfe2c

class CSpatialHashing {
public:
  CSpatialHashing(int unknown);                    // 0xb1cf48
  ~CSpatialHashing();                              // 0x70ce78
private:
  char pad0[16];
};

class CProjectile;
enum { kColumns = 24, kRows = 16 };

class CBloonManager : public ObjectManager<CBloon *> {
public:
  typedef boost::intrusive::list<CBloon, boost::intrusive::base_hook<ByDistanceHook>,
                                 boost::intrusive::constant_time_size<false> > ByDistance;
  typedef boost::intrusive::list<CBloon, boost::intrusive::base_hook<ByStrengthHook>,
                                 boost::intrusive::constant_time_size<false> > ByStrength;

  CBloonManager();                                 // 0x706cdc
  virtual ~CBloonManager();                        // 0x707074
  virtual void Add(CBloon *bloon);                 // 0x708a68
  void AddReversed(CBloon *bloon);                 // 0x40154c, on the path the other way
  virtual void Clear();                            // 0x708b88
  virtual void Update(const float &dt);            // 0x7097cc

  void MakeEffects();                              // 0x7073b8
  void LoadSounds();                               // 0x70b550
  // The furthest, the least far, the strongest and the closest bloon that the filter accepts.
  CBloon *FindFirst(const Vec2 &at, float range);      // 0x707410
  CBloon *FindLast(const Vec2 &at, float range);       // 0x707788
  CBloon *FindStrongest(const Vec2 &at, float range);  // 0x707b18
  CBloon *FindClosest(const Vec2 at, float range);     // 0x708000
  CBloon *FindFirstOnScreen();                         // 0x707df0
  CBloon *FindStrongestOnScreen();                     // 0x708848
  void GetBloonsInRange(const Vec2 at, std::vector<CBloon *> &out, float range);  // 0x400bf4
  void Draw(unsigned layers);                  // 0x708d48
  void DrawEffects();                              // 0x708da0
  void Collide(CProjectile *shot);                 // 0x70a474
  static void ForgetGone(CBloon **bloon);          // 0x70a428

  float time;                         // +0x28, of the last update
  const CTargetingFilter *filter;     // +0x30, for the searches
  CBloonTargetingFilter noFilter;     // +0x38
  ByDistance byDistance[kColumns][kRows];      // +0x70
  ByStrength byStrength[kColumns][kRows];      // +0x1870
  ByDistance bigByDistance;           // +0x3070, bloons that are larger than a cell
  ByStrength bigByStrength;           // +0x3080
  Vec2 cell;                          // +0x3090
  int popSound;                       // +0x3098
  int frozenHitSound, ceramicHitSound, metalHitSound, moabHitSound;
  int moabPopSound;                   // +0x30ac
  CPath *path;                        // +0x30b0
  CPath *reversedPath;                // +0x30b8, the other way, with tracks loaded both ways
  CPath *bossPath;                    // +0x30c0
  CSpatialHashing *hashing;           // +0x30c8, not used
  CBloonEffects *effects;             // +0x30d0
  std::vector<CBloon *> gone;         // +0x30d8, deleted at the next update

  void PopWholes();                                // 0x70b7b8, every bloon with all that is in it

private:
  void TakeOut(CBloon *bloon) {
    bloon->TakeOut();
    gone.push_back(bloon);
    bloon->PopLayer(false);
  }
  void Pop(CBloon *bloon, std::vector<CBloon *> &children, bool whole);       // 0x709024
  bool PopAll(const float &dt, std::vector<CBloon *> &bloons);                // 0x708da8
  void Regrow(CBloon *bloon, std::vector<CBloon *> &out);                     // 0x709c04
  void Sort();                                                                // 0x709f64
};
