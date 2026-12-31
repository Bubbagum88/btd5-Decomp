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
struct STowerInfo;
class CTowerFactory {
public:
  STowerInfo *GetInfoByType(unsigned long type);  // 0x390d24
};

class CGameSystemPointers {
public:
  char pad0[0x30];
  class CBaseFileIO *files;                  // +0x30
  CScreenManager *screens;                   // +0x38
  char pad40[0xf8];
  CTowerFactory *towerFactory;               // +0x138
  char pad140[0xd8];
  CPremiumUpgradeList *premiumUpgrades;      // +0x218
};
