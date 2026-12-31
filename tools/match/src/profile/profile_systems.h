#pragma once
// What the player profile uses of other systems. Offsets are the game's, most names are ours.
#include <map>
#include <string>
#include <vector>
#include "../loaders/flag_string_convertor.h"

struct SPremiumUpgradeInfo {                 // 0x100 bytes
  SPremiumUpgradeInfo()
      : id(""), unknown18(""), unknown30(""), unknown48(""), group(""), unknown78(0), unknown80(0), unknown88(""), unknownA0("") {}
  std::string id, unknown18, unknown30, unknown48;
  std::string group;                         // +0x60, only one of a group can be on
  long unknown78, unknown80;
  std::string unknown88, unknownA0;
  std::vector<int> unknownB8;
  std::map<int, int> unknownD0, unknownE8;
};
class CPremiumUpgradeList {                  // a CBaseDataList
public:
  virtual ~CPremiumUpgradeList();
  virtual SPremiumUpgradeInfo *GetInfo(std::string name, bool mustExist);
  virtual bool HasInfo(std::string name);
  virtual SPremiumUpgradeInfo *GetInfo(unsigned index);
  unsigned GetCount() const { return infos.size(); }
  char pad8[0x50];
  std::vector<SPremiumUpgradeInfo *> infos;  // +0x58
};
class CBaseScreen {
public:
  virtual ~CBaseScreen();
};
class CUpgradeShopScreen : public CFlagStringConvertor, public CBaseScreen {
public:
  virtual ~CUpgradeShopScreen();
  void Refresh();                            // 0x6ffa88
};
class CScreenManager {
public:
  CBaseScreen *FindScreen(const std::string &name);  // 0x75db58, itself or one inside (Find 0x75d7c8 looks only inside)
};
class CFactoryBase {
public:
  virtual ~CFactoryBase();
  char pad8[0x78];
};
struct STowerInfo;
class CTowerFactory : public CFactoryBase, public CFlagStringConvertor {
public:
  STowerInfo *GetInfoByType(unsigned long type);  // 0x390d24
  std::string GetNameKey(unsigned long type);     // 0x3de878
  bool IsPro(unsigned long type) const;           // 0x3dee10
  unsigned long GetNonProVersion(unsigned long type);  // 0x3df518
};
// Multipliers of the running events by number.
class CMultipliers {
public:
  static CMultipliers *Get();                // 0x435530
  float Find(int kind) const;                // 0x43594c
};
class CMonkeyMoneyEarned : public IEvent {
public:
  CMonkeyMoneyEarned(const unsigned long &n) : amount(n) {}
  unsigned long amount;                      // +0x8
};
class CTokensUpdated : public IEvent {
public:
  CTokensUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;                      // +0x8
};
// The game's clock object; the pointer comes from the GOT.
struct GameClock {
  char pad0[0x28];
  unsigned long nowMs;                       // +0x28
  unsigned long Seconds() const { return nowMs / 1000; }
};
extern GameClock g_clock __attribute__((visibility("default")));
struct SSavePath;                            // where to look for a file
class CBaseFileIO {
public:
  virtual ~CBaseFileIO();
  bool Exists(const std::string &file, const SSavePath &path);  // 0x7598e8
  bool Exists(const std::string &file) { return Exists(file, (const SSavePath &)savePath); }
  char pad8[0x50];
  char savePath[8];                          // +0x58
};
class CCloudSave {
public:
  virtual ~CCloudSave();
  virtual std::string GetFile();
  bool IsOn() const { return enabled && signedIn; }
  bool IsReady() const { return IsOn() && synced; }
  void Upload(std::string file);             // 0x760894
  bool enabled, signedIn;                    // +0x8
  char padA[0x1e];
  bool synced;                               // +0x28
};
class CDailyQuestManager {
public:
  void Clear();                              // 0x410d08
};
class COdysseyManager {
public:
  void Restore();                            // 0x423070
};
class CGameSystemPointers {
public:
  char pad0[0x30];
  class CBaseFileIO *files;                  // +0x30
  CScreenManager *screens;                   // +0x38
  char pad40[0x88];
  CEventManager *events;                     // +0xc8
  char padD0[0x48];
  COdysseyManager *odyssey;                  // +0x118
  char pad120[8];
  CDailyQuestManager *quests;                // +0x128
  char pad130[8];
  CTowerFactory *towerFactory;               // +0x138
  char pad140[0x40];
  class CPlayerProfileV1 *profile;           // +0x180
  char pad188[0x18];
  CCloudSave *cloud;                         // +0x1a0
  char pad1a8[0x70];
  CPremiumUpgradeList *premiumUpgrades;      // +0x218
};
