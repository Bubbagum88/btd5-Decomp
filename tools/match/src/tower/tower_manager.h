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
#include "tower.h"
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
  virtual ~CTowerManager() {}
  virtual void Add(CBaseTower *t);                                                    // 0x43ed64
  virtual void Clear();                                                               // 0x43fa68
  virtual void Update(const float &dt);                                               // 0x4403dc
  virtual void Draw();                                                                // 0x43fbbc
  virtual void AddPassive(CBaseTower *t);                                             // 0x43f594
  virtual void AddLater(CBaseTower *t);                                               // 0x43f6a4, in the next update
  virtual void OnTouch(void *unknown, const TouchEvent &event);                       // 0x440abc
  virtual void CollectNetSync(NetSyncList &out);                                      // 0x4419f8, where the own towers aim

  void SetFilter(const CTowerTargetingFilter &f) { filter = f; }
  void ClearFilter() { filter.Clear(); }
  CBaseTower *GetAt(Vec2 at, bool passive, bool own) const;  // 0x43ee94
  // `at` is at most `extra` pixels from the tower. The radius of a round one counts `scale` times. Gives the square of the distance.
  bool IsAt(Vec2 at, CBaseTower *t, float &distance, float scale, float extra) const;  // 0x43f068
  static bool Overlap(const CBaseTower *a, const CBaseTower *b);                      // 0x43f294
  bool IsTaken(const CBaseTower *t) const;                                            // 0x43f4ac, its place overlaps another tower
  void HideRanges();                                                                  // 0x43f558
  void Build(CBaseTower *t, float until);                                             // 0x43f7b4
  void RemoveToCome(CBaseTower *t) {
    for (unsigned i = 0; i < toCome.size(); ++i) {
      if (toCome[i].tower == t) {
        if (t) t->RemoveTimer();
        toCome.erase(toCome.begin() + i);
        break;
      }
    }
  }
  void ClearPassive();                                                                // 0x43f9ec
  void RemovePassive(CBaseTower *t);                                                  // 0x43f9f8
  void DeleteRemoved() {
    for (std::vector<CBaseTower *>::iterator i = all.begin(); i != all.end();) {
      if ((*i)->users <= 0) {
        if (*i == touched) touched = 0;
        if (*i) {
          delete *i;
          *i = 0;
        }
        i = all.erase(i);
      } else {
        ++i;
      }
    }
  }
  // What two modifiers of aura towers come to: they don't add up.
  CTowerStatModifier Merge(const CTowerStatModifier &a, const CTowerStatModifier &b) const;          // 0x43fc84
  void UpdateModifiers(CBaseTower *t);                                                // 0x44026c
  void SortTowers();                                                                  // 0x440a44
  CBaseTower *Find(int id) const;                                                     // 0x440a60
  CBaseTower *FindToCome(int id) const;                                               // 0x440a8c
  void GetInArea(Vec2 at, float width, float height, std::vector<CBaseTower *> &out) const;  // 0x440c94
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x440e48
  void GetByCost(std::vector<CBaseTower *> &out) const;                               // 0x440fd4, most valuable first
  void Upgrade(CBaseTower *t, unsigned path, bool paid);                              // 0x441010
  void AddTowerXP(unsigned long type, unsigned xp);                                   // 0x441360
  void ShareXP(int round, unsigned xp);                                               // 0x441480, by what the own towers cost
  void LoadSounds();                                                                  // 0x44178c
  void PlaySellSound();                                                               // 0x441914
  void PlayPlaceSound();                                                              // 0x44192c
  int Count() const;                                                                  // 0x441944, that no other tower made
  int Count(const unsigned long &type) const;                                         // 0x441998
  unsigned GetHighestUpgrade() const;                                                 // 0x4419f0

  std::vector<CBaseTower *> passive;  // +0x28, only drawn
  std::vector<CBaseTower *> later;    // +0x40
  std::vector<TowerToCome> toCome;    // +0x58
  bool showsTimers;                   // +0x70
  std::vector<CBaseTower *> all;      // +0x78, also the removed ones that are still pointed to
  CTowerTargetingFilter filter;       // +0x90, for the searches
  bool changed;                       // +0xc8
  CBaseTower *touched;                // +0xd0, the finger is on it
  unsigned highestUpgrade;            // +0xd8, that was bought
  int sellSound;                      // +0xdc
  int placeSound;                     // +0xe0
  int upgradeSound;                   // +0xe4
  int levelUpSound;                   // +0xe8
};

// Flying things. `passive` has the ones that a tower still has to be placed for.
class CAircraftManager : public CTowerManager {
public:
  void AddMade();                                  // 0x7042a8
  CPath *MakePath();                               // 0x704454
};
#ifndef WHOLE_TOWER_FACTORY  // src/loaders/tower_factory.h has the whole class
// Makes the towers. Only the parts that its users need are here.
class CTowerFactoryBase {
public:
  virtual ~CTowerFactoryBase();
  char pad8[0x78];
};
// What the manager reads of a tower's file.
struct TowerInfo {
  char pad0[0x48];
  std::vector<int> upgradeCosts[2];   // +0x48
  const float *levelXP;               // +0x78, experience for each level, name guessed
};
class CTowerFactory : public CTowerFactoryBase, public CFlagStringConvertor {
public:
  TowerInfo *GetInfoByType(unsigned long type);    // 0x390d24
  void SetSprite(CBaseTower *t, TowerInfo *info);  // 0x3db2d8
  bool ApplyUpgrade(TowerInfo *info, CBaseTower *t, const UpgradeChoice &choice, const unsigned &path);  // 0x3de144
  bool IsPro(unsigned long type);                  // 0x3dee10
  unsigned long GetNonProVersion(unsigned long type);
  unsigned long GetProVersion(unsigned long type);
  CBaseTower *Make(std::string file, int player);  // 0x3e2730
  // Reads "Modifier" and its "TargetingFilter". 0x3dbe94
  void ReadModifier(const json_spirit::mObject &object, CTowerStatModifier &modifier, CTowerTargetingFilter &filter);
};
#endif
