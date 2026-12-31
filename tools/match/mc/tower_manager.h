// The towers of a battle. Method names are ours.
#pragma once
#include "path.h"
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
    Aim(int i, CVec2 o) : id(i), offset(o) {}
    int id;
    CVec2 offset;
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
  virtual void WriteTick(struct SGameNetTick &tick) const;                            // 0x76fd5c, a guess

  void SetFilter(const CTowerTargetingFilter &f) { filter = f; }
  void ClearFilter() { filter.Clear(); }
  CBaseTower *GetAt(CVec2 at, bool selected) const;                                    // 0x76d4f8
  // `at` is at most `extra` pixels from the tower. The radius of a round one counts `scale` times. Gives the square of the distance.
  bool IsAt(CVec2 at, CBaseTower *t, float scale, float extra, float &distance) const;  // 0x76d65c
  bool IsTaken(const CBaseTower *t) const;                                            // 0x76d900, its place overlaps another tower
  void HideRanges();                                                                  // 0x76db84
  void Build(CBaseTower *t, float until);                                             // 0x76dc50
  void RemoveToCome(CBaseTower *t) {
    for (unsigned i = 0; i < toCome.size(); ++i) {
      if (toCome[i].tower == t) {
        if (t) t->RemoveTimer();
        toCome.erase(toCome.begin() + i);
        break;
      }
    }
  }
  void OnRoundEnded(int round, int count);                                            // 0x76f78c
  bool PaysInterest() const;                                                          // 0x76fd00, a guess
  void LoadSounds();                                                                  // 0x76fab0
  void PlayUpgradeSound();                                                            // 0x76fc28
  void ClearPassive();                                                                // 0x76ddd8
  void RemovePassive(CBaseTower *t);                                                  // 0x76de00
  void DeleteRemoved();                                                               // 0x76dfd4
  void Draw(unsigned passes);                                                         // 0x76e154
  // What two modifiers of aura towers come to: they don't add up.
  TowerModifier Merge(const TowerModifier &a, const TowerModifier &b) const;          // 0x76e274
  void UpdateModifiers(CBaseTower *t);                                                // 0x76e738
  void SortTowers();                                                                  // 0x76eee8
  CBaseTower *Find(int id) const;                                                     // 0x76ef10
  CBaseTower *FindToCome(int id) const;                                               // 0x76ef48
  void GetInArea(CVec2 at, float width, float height, std::vector<CBaseTower *> &out) const;  // 0x76f180
  void GetInRange(CVec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x76f278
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
  virtual ~CAircraftManager();                     // 0x70449c, not defined here: it keeps the table out
  virtual void Add(CBaseTower *t);                 // 0x704228
  virtual void AddPassive(CBaseTower *t);          // 0x704268
  virtual void Steer();                            // 0x7042f4, towards the finger
  void AddMade();                                  // 0x7042a8
  CPath *MakePath();                               // 0x704454

  CSparseGraph graph;                              // +0xe8
};
// What a player who has Monkey Knowledge gets, by the kind of tower.
struct Knowledge {
  enum { kRanks = 15 };
  struct Kind {
    char pad0[0x24];
    unsigned id;                      // +0x24, for GetKnowledgeRank
    CTowerTargetingFilter filter;     // +0x28
    CTargetingFilter *filters[kRanks];  // +0x60, null = all towers of the kind
    std::vector<TowerModifier> modifiers[kRanks];  // +0xd8, by rank
    struct {
      TowerModifier *modifier;
      int every;
    } shots[kRanks];                  // +0x240, for the main weapon, every n-th shot
  };
  char pad0[0x10];
  boost::unordered_map<std::string, Kind> kinds;   // +0x10
};
// What the file of an upgrade holds.
struct SUpgradeInfo {
  SUpgradeInfo() : changesTower(false), changesWeapon(false), forAircraft(false) {}
  json_spirit::mObject tower, weapon;           // what changes
  std::vector<json_spirit::mObject> weapons;    // +0x30
  json_spirit::mObject unknown48;
  bool changesTower, changesWeapon, changesWeapons;  // +0x60
  bool forAircraft;                             // +0x63, that the tower made
};
class CUpgradeFactory : public CBaseFactory<std::map<std::string, SUpgradeInfo>, std::map<std::string, SUpgradeInfo> > {
public:
  virtual std::map<std::string, SUpgradeInfo> *Create(const json_spirit::mObject &object);  // 0x6f3ee4
  virtual std::map<std::string, SUpgradeInfo> *Instantiate(std::map<std::string, SUpgradeInfo> *info);  // 0x6f44a4
  SUpgradeInfo &Get(std::string file, std::string name) {
    std::map<std::string, SUpgradeInfo> *info = GetInfo(file);
    return info->find(name)->second;
  }  // 0x6ef878
};
class CTowerFactory : public CBaseFactory<STowerInfo, CBaseTower>, public CFlagStringConvertor {
public:
  CTowerFactory();                                 // 0x687940
  virtual ~CTowerFactory() {}                      // 0x6f000c
  using CBaseFactory<STowerInfo, CBaseTower>::GetInfo;
  virtual STowerInfo *GetInfo(std::string file);   // 0x6e28fc
  virtual STowerInfo *Create(const json_spirit::mObject &object);  // 0x6e2a04
  virtual CBaseTower *Instantiate(STowerInfo *info);  // 0x6e7d80
  virtual void KeepShared();                       // 0x6ec674
  virtual void ForgetShared();                     // 0x6ec680

  static CTowerTargetingFilter *const ReadTowerTargetingFilter(const json_spirit::mObject &object, CFlagStringConvertor &bloons,
                                                               CFlagStringConvertor &towers, CFlagStringConvertor &weapons);  // 0x6e9144
  CWeapon *AddWeapon(STowerInfo *info, CBaseTower *t, std::string type, std::string name, unsigned slot, bool on);  // 0x6e8a60
  CBaseTower *MakeAircraft(CBaseTower *t, std::string type, std::string name);  // 0x6e8d30
  bool IsPro(unsigned long type) const;            // 0x6ecdb8
  unsigned long GetNonProVersion(unsigned long type) const;  // 0x6ece54, in the binary
  void UpgradeWeapons(CBaseTower *t, const json_spirit::mObject &changes, const unsigned &path, int slot);  // 0x6ef9a0, slot below 0 = those that it names
  void UpgradeTower(CBaseTower *t, STowerInfo *info, const std::string &name, SUpgradeInfo &u);  // 0x6ede54
  const std::string &GetUpgradeName(unsigned long type, const UpgradeChoice &u) {
    STowerInfo *d = GetDefinition(type);
    if (d && d->Has(u)) return d->upgrades[u.path][u.level];
    return unknownc0;
  }
  void FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet);  // 0x6e7374
  void LoadSprites(const json_spirit::mObject &object, STowerInfo *info);  // 0x6e74fc
  STowerInfo *GetDefinition(unsigned long type);   // 0x694c38
  bool ApplyUpgrade(STowerInfo *d, CBaseTower *t, const UpgradeChoice &u, const unsigned &path);  // 0x6ec6fc
  void SetSprite(CBaseTower *t, STowerInfo *d);    // 0x6e8e30, that its upgrades give

  std::string unknownc0;                           // +0xc0
  int side;                                        // +0xd8, of the next tower
  boost::shared_ptr<void> shared;                  // +0xe0
  boost::mutex mutex;                              // +0xf0
  struct Reading {
    Reading() : now(false), list(false) {}
    unsigned char now, list;                             // `list`: every file still has to be read
  };
  Reading GetReading() const { return reading; }
  Reading reading;                                 // +0x118
};
