// CTowerFactory: makes the towers from their files. The class name and the names of the virtual methods, UpdateSpriteGraphic,
// GetProVersion and GetNonProVersion are in the binary, the others are ours.
#pragma once
#define WHOLE_TOWER_FACTORY
#pragma GCC visibility push(default)
#include <boost/bind.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/thread.hpp>
#pragma GCC visibility pop
#include <array>
#include <map>
#include "../tower/tower_manager.h"
#include "../tower/aircraft.h"
#include "../tower/weapon_task.h"
#include "tower_info.h"

struct SUpgradeInfo {
  json_spirit::mObject tower;                   // TowerUpgrade
  json_spirit::mObject weapon;                  // +0x18, WeaponUpgrade
  std::vector<json_spirit::mObject> weapons;    // +0x30, WeaponUpgrades
  json_spirit::mObject unknown48;
  bool hasTower;                                // +0x60
  bool hasWeapon;
  bool hasWeapons;
  bool isAircraftUpgrade;
};
typedef std::map<std::string, SUpgradeInfo> Upgrades;
class CUpgradeFactory : public CBaseFactory<Upgrades, Upgrades> {
public:
  SUpgradeInfo &Get(std::string file, std::string name) {
    Upgrades *info = GetInfo(file);
    return info->find(name)->second;
  }
};

// The sprites that a skin gives the towers of one player.
struct STowerSkinInfo {
  char pad0[0xe8];
  SkinSprites sprites;                          // +0xe8
};
typedef std::map<CSprite *, SpriteName> ReplacedSprites;

class CTowerFactory : public CBaseFactory<STowerInfo, CBaseTower>, public CFlagStringConvertor {
public:
  CTowerFactory(DataPtr shared);                                       // 0x3d2e30
  virtual ~CTowerFactory();                                            // 0x3d4668
  using CBaseFactory<STowerInfo, CBaseTower>::GetInfo;
  virtual STowerInfo *GetInfo(std::string file);                       // 0x3d48d4
  virtual STowerInfo *Create(const json_spirit::mObject &object);      // 0x3d4a9c
  virtual CBaseTower *Instantiate(STowerInfo *info, int player);       // 0x3d9b40
  virtual void KeepShared();                                           // 0x3de0a0
  virtual void ForgetShared();                                         // 0x3de0ac

  STowerInfo *GetInfo(unsigned long type) { return GetInfo(Name(0, type) + ".tower"); }  // 0x390d24
  void FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet);  // 0x3d8648
  void LoadSprites(const json_spirit::mObject &object, STowerInfo *info);                                       // 0x3d8880
  void ApplySpecialty(CBaseTower *t, const std::string &name, unsigned level, bool skipEnds);                  // 0x3d99a8
  void ApplyPremiumUpgrade(CBaseTower *t, const std::string &name);                                             // 0x3da9dc
  void ApplyLab(CBaseTower *t, const std::string &name, unsigned level);                                        // 0x3daa98
  CWeapon *AddWeapon(STowerInfo *info, CBaseTower *t, std::string type, std::string name, unsigned slot, bool on);  // 0x3dac44
  CBaseTower *MakeAircraft(CBaseTower *t, std::string type, std::string name);                                  // 0x3db138
  void UpdateSpriteGraphic(CBaseTower *const t, STowerInfo *const info);                                        // 0x3db2d8
  void ApplySpecialtyToWeapons(CBaseTower *t, const std::string &name, unsigned level);                         // 0x3db898
  // Reads "Modifier" and its "TargetingFilter".
  void ReadModifier(const json_spirit::mObject &object, CTowerStatModifier &modifier, CTowerTargetingFilter *filter);  // 0x3dbe94
  void StartCaching();                                                 // 0x3dd7c8, in a thread of its own
  void CacheAll();                                                     // 0x3dd9a4, what the thread does
  void CacheWeapons(unsigned long type);                               // 0x3ddd68
  void StopCaching();                                                  // 0x3de0b4
  bool ApplyUpgrade(STowerInfo *info, CBaseTower *t, const UpgradeChoice &u, const unsigned &path);             // 0x3de144
  std::string GetName(unsigned long type);                             // 0x3de6a4, in the player's language
  std::string GetNameKey(unsigned long type);                          // 0x3de878
  std::string GetNameCaps(unsigned long type);                         // 0x3dea3c
  std::string GetDescription(unsigned long type);                      // 0x3dec08
  bool IsPro(unsigned long type) const;                                // 0x3dee10
  bool HasPro(unsigned long type) const;                               // 0x3def70, it is an agent or a Pro agent
  unsigned long GetProVersion(unsigned long type);                     // 0x3df134
  unsigned long GetNonProVersion(unsigned long type);                  // 0x3df518
  std::string GetUpgradeDescription(unsigned long type, const UpgradeChoice &u);     // 0x3df8fc
  std::string GetUpgradeDescriptionKey(unsigned long type, const UpgradeChoice &u);  // 0x3dfda0
  std::string GetUpgradeTitle(unsigned long type, const UpgradeChoice &u);           // 0x3dffe4
  std::string GetUpgradeTitleKey(unsigned long type, const UpgradeChoice &u);        // 0x3e0480
  SSpriteInfo *GetUpgradeIcon(unsigned long type, const UpgradeChoice &u);           // 0x3e06c0
  SSpriteInfo *GetUpgradeAvatar(unsigned long type, const UpgradeChoice &u);         // 0x3e074c
  float GetUpgradeProgress(CBaseTower *t, STowerInfo *info, unsigned path);          // 0x3e07d8, how much of the XP there is
  void UpgradeTower(CBaseTower *t, STowerInfo *info, const std::string &name, SUpgradeInfo &u);                 // 0x3e08c0
  void UpgradeWeapons(CBaseTower *t, const json_spirit::mObject &changes, const unsigned &path, int only);      // 0x3e2234
  CBaseTower *Make(std::string file, int player);                      // 0x3e2730
  void AnnounceUnlocks(unsigned long rank);                            // 0x3e2820
  bool HasNewTowers();                                                 // 0x3e2d8c, that were hardly used so far
  int CountNewTowers();                                                // 0x3e2e34
  bool IsLastAgentNew();                                               // 0x3e2edc
  bool IsLastAgentNew2();                                              // 0x3e2f00
  void SetSkin(STowerSkinInfo *s, unsigned player);                    // 0x3e2f24
  void RemoveSkins();                                                  // 0x3e38c0
  std::vector<unsigned long> GetPopUnlocks();                          // 0x3e3b34
  const std::string &GetUpgradeName(unsigned long type, const UpgradeChoice &u) {
    STowerInfo *d = GetInfo(type);
    if (d && d->Has(u)) return d->upgrades[u.path][u.level];
    return none;
  }
  void ApplyWeaponChanges(CBaseTower *t, SUpgradeInfo &u, const unsigned &path, int only) {
    if (u.hasWeapon) UpgradeWeapons(t, u.weapon, path, only);
    if (u.hasWeapons) {
      unsigned n = u.weapons.size();
      for (unsigned i = 0; i < n; ++i) UpgradeWeapons(t, u.weapons[i], path, only);
    }
  }
  BattleSystems *Battle() const { return (BattleSystems *)systems; }

  static const std::string kNames[60];
  std::string none;                             // +0xa0
  boost::thread thread;                         // +0xb8
  boost::mutex stopMutex;                       // +0xc8
  boost::mutex cacheMutex;                      // +0xf0, held by the thread
  bool caching;                                 // +0x118
  bool stop;                                    // +0x119
  bool unknown11a;
  std::array<ReplacedSprites, 2> replaced;      // +0x120, what the skins took the place of, by player
  STowerSkinInfo *skins[2];                     // +0x150
};
