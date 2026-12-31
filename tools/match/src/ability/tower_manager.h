// The towers of a battle. Method names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#pragma GCC visibility push(default)
#include <boost/thread/mutex.hpp>
#pragma GCC visibility pop
#include <string>
#include <vector>
#include "vec2.h"
#include "bloon.h"
#include "game_rules.h"
#include "bloon_manager.h"
#include "targeting_filter.h"
#include "tower_modifiers.h"
#include "touch_input.h"
#include "flag_string_convertor.h"

class CBaseTower;
// A turning picture.
class CSpinner : public CBasePositionableObject {
public:
  CSpinner(SSpriteInfo *picture, float step, float degrees);
private:
  char padc8[0x80];
};
// What a finger does: OnTouch gets one.
struct TouchEvent {
  char pad0[0x10];
  CTouchInput *input;                 // +0x10
};
// A tower that is being built.
struct TowerToCome {
  TowerToCome(float t, CBaseTower *w) : time(t), tower(w) {}
  TowerToCome &operator=(const TowerToCome &o) {
    time = o.time;
    tower = o.tower;
    return *this;
  }
  float time;                         // when it is done
  CBaseTower *tower;                  // +0x8
};

// Where towers were aimed since it was last sent.
struct AimList {
  struct Aim {
    Aim(int i, Vec2 o) : id(i), offset(o) {}
    int id;
    Vec2 offset;
  };
  char pad0[0x18];
  std::vector<Aim> aims;              // +0x18
  std::vector<Aim> homes;             // +0x30, where aircraft stay
};

class CTowerManager : public ObjectManager<CBaseTower *> {
public:
  virtual ~CTowerManager();
  virtual void Add(CBaseTower *t);                                                    // 0x76d358
  virtual void Clear();                                                               // 0x76de90
  virtual void Update(const float &dt);                                               // 0x76e8a0
  virtual void AddPassive(CBaseTower *t);                                             // 0x76dbc0
  virtual void AddLater(CBaseTower *t);                                               // 0x76dc08, in the next update
  virtual void OnTouch(void *unknown, const TouchEvent &event);                       // 0x76ef84

  void SetFilter(const CTowerTargetingFilter &f) { filter = f; }
  void ClearFilter() { filter.Clear(); }
  CBaseTower *GetAt(Vec2 at, bool passive, bool own) const;  // 0x43ee94
  // `at` is at most `extra` pixels from the tower. The radius of a round one counts `scale` times. Gives the square of the distance.
  bool IsAt(Vec2 at, CBaseTower *t, float scale, float extra, float &distance) const;  // 0x76d65c
  bool IsTaken(const CBaseTower *t) const;                                            // 0x76d900, its place overlaps another tower
  void HideRanges();                                                                  // 0x76db84
  void Build(CBaseTower *t, float until);                                             // 0x76dc50
  void RemoveToCome(CBaseTower *t) {
    for (unsigned i = 0; i < toCome.size(); ++i) {
      if (toCome[i].tower == t) {
        
        toCome.erase(toCome.begin() + i);
        break;
      }
    }
  }
  void ClearPassive();                                                                // 0x76ddd8
  void RemovePassive(CBaseTower *t);                                                  // 0x76de00
  void DeleteRemoved();                                                               // 0x76dfd4
  void Draw(unsigned passes);                                                         // 0x76e154
  // What two modifiers of aura towers come to: they don't add up.
  CTowerStatModifier Merge(const CTowerStatModifier &a, const CTowerStatModifier &b) const;          // 0x76e274
  void UpdateModifiers(CBaseTower *t);                                                // 0x76e738
  void SortTowers();                                                                  // 0x76eee8
  CBaseTower *Find(int id) const;                                                     // 0x76ef10
  CBaseTower *FindToCome(int id) const;                                               // 0x76ef48
  void GetInArea(Vec2 at, float width, float height, std::vector<CBaseTower *> &out) const;  // 0x76f180
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x76f278
  void GetByCost(std::vector<CBaseTower *> &out) const;                               // 0x76f34c, most valuable first
  void Upgrade(CBaseTower *t, unsigned path, bool paid);                              // 0x76f394

  std::vector<CBaseTower *> passive;  // +0x28, only drawn
  std::vector<CBaseTower *> later;    // +0x40
  std::vector<TowerToCome> toCome;    // +0x58
  bool showsTimers;                   // +0x70
  bool sortsAlways;                   // +0x71
  std::vector<CBaseTower *> all;      // +0x78, also the removed ones that are still pointed to
  CTowerTargetingFilter filter;       // +0x90, for the searches
  bool changed;                       // +0xc8
  CBaseTower *touched;                // +0xd0, the finger is on it
  char padd8[8];
  int upgradeSound;                   // +0xe0
};

// Flying things. `passive` has the ones that a tower still has to be placed for.
class CAircraftManager : public CTowerManager {
public:
  void AddMade();                                  // 0x7042a8
  CPath *MakePath();                               // 0x704454
};
struct STowerInfo;                                 // game_rules.h
// Makes the towers. Only the parts that its users need are here, the loaders have the whole class.
class CTowerFactoryBase {
public:
  virtual ~CTowerFactoryBase();
  char pad8[0x78];
};
class CTowerFactory : public CTowerFactoryBase, public CFlagStringConvertor {
public:
  CBaseTower *Make(std::string file, int player);  // 0x3e2730
  STowerInfo *GetInfoByType(unsigned long type);   // 0x390d24
  unsigned long GetProVersion(unsigned long type);  // 0x3df134
  bool HasProVersion(unsigned long type);          // 0x3def70
};
