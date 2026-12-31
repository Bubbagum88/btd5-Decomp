// What Multipliers.cpp declares and uses. CMultipliers is our name; the classes it uses are in the binary, most member names are ours.
#pragma once
#include "../ability/json_reader.h"
#include "../ability/colour.h"
#include "../ability/event_base.h"
#include "../boss/special_events.h"

extern const char *const kPromoEvent __attribute__((visibility("default")));               // "btd5_promo"
extern const char *const kMoneyEvent __attribute__((visibility("default")));               // "btd5_multiplyMM"
extern const char *const kTokensEvent __attribute__((visibility("default")));              // "btd5_multiplyTokens"
extern const char *const kProAgentEvent __attribute__((visibility("default")));            // "btd5_proAgent"
extern const char *const kSaleEvent __attribute__((visibility("default")));                // "btd5_IAPSale"
extern const char *const kPreferredMonkeySkinEvent __attribute__((visibility("default")));  // "btd5_preferredmonkeyskin"
extern const char *const kPreferredMonkeyEvent __attribute__((visibility("default")));     // "btd5_preferredmonkey"
extern const char *const kMonkeyTeamEvent __attribute__((visibility("default")));          // "btd5_monkeyteam"
extern const char *const kTheCrucibleEvent __attribute__((visibility("default")));         // "btd5_thecrucible"
extern const char *const kMixNMatchEvent __attribute__((visibility("default")));           // "btd5_mixnmatch"
extern const CRGBA kWhite __attribute__((visibility("default")));                   // 0xb85208
extern const CRGBA kPreferredMonkeyColour __attribute__((visibility("default")));   // 0xb85218
extern const CRGBA kItemColour __attribute__((visibility("default")));              // 0xb8521c

struct CSpecialsLoadedEvent : IEvent {};
class CEventManager {
public:
  void Post(IEvent *event);                  // 0x799ca4, sent by the next Update
};
class ServerClock {
public:
  ServerClock();                             // 0x7f6700
  unsigned long Now() const;                 // 0x7f6cf0, milliseconds
  static ServerClock *Get() {
    if (!s_instance) s_instance = new ServerClock;
    return s_instance;
  }
  char pad0[0x90];
  static ServerClock *s_instance __attribute__((visibility("default")));
};
class CSkuSettings {
public:
  static CSkuSettings *Get();                // 0x80b760
  bool IsReady() const;                      // 0x80b7a0
  void Load(bool unknown);                   // 0x80b8a4
};
class CPremiumUpgradeList {
public:
  virtual ~CPremiumUpgradeList();
  virtual void *GetInfo(std::string name, bool mustExist);
  virtual bool HasInfo(std::string name);
};
class CApp {
public:
  virtual ~CApp();
  virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30(); virtual void V38();
  virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60(); virtual void V68();
  virtual void V70(); virtual void V78();
  virtual int IsOnline();                    // +0x80
  char pad8[0x114];
  int version;                               // +0x11c, 10000 * major + 100 * minor + patch
};
class CPlayerProfileV1 {
public:
  bool HasBought(const std::string &product) const;  // 0x476008
  bool IsMoneyBoosted() const;               // 0x4a62e4
  int GetMoneyBoost() const;                 // 0x4a6334
};
struct SStore {
  char pad0[0x2c];
  bool unknown2c;
};
class CGameSystemPointers {
public:
  char pad0[0x20];
  CApp *app;                                 // +0x20
  char pad28[8];
  class CBaseFileIO *files;                  // +0x30
  char pad38[0x20];
  SStore *store;                             // +0x58
  char pad60[0x68];
  CEventManager *events;                     // +0xc8
  char padD0[0xb0];
  CPlayerProfileV1 *profile;                 // +0x180
  char pad188[0x90];
  CPremiumUpgradeList *premiumUpgrades;      // +0x218
};
class CMultipliers {
public:
  enum Kind {
    kMonkeyMoney = 0x65, kTokens = 0x6f, kProAgent, kSale,
    kPreferredMonkey = 0x96, kMonkeyTeam, kTheCrucible, kMixNMatch,
    kPromoSAS4 = 200, kPromoBFTG, kPromoBMC, kPromoBMCMenu, kPromoLGR, kPromoBattles, kPromoBTD6
  };
  struct Entry {                             // 0x88 bytes
    Entry() : uid(0), kind(0), modifier(1), icon(""), text(""), colour(kWhite), unknown48(""), hasTimer(false), end(0) {}
    int uid, kind;
    float modifier;                          // +0x8, for the rewards
    std::string icon, text;                  // +0x10
    CRGBA colour;                            // +0x40, of the text
    std::string unknown48;
    bool hasTimer;                           // +0x60
    uint64 end;                              // +0x68, milliseconds
    std::vector<std::string> ids;            // +0x70, the upgrades of a sale
  };
  CMultipliers();                            // 0x43558c
  static CMultipliers *Get();                // 0x435530
  int ParseType(std::string type);           // 0x435644
  float Find(int kind);                      // 0x43594c, 1 (0 for what isn't a multiplier) without one
  void Init(CGameSystemPointers *systems, const std::string &name);  // 0x435a28
  void Refresh();                            // 0x435a70, only the bought boosters
  void Clear();                              // 0x435c78
  void Set(Entry entry, int kind);           // 0x435d6c
  void Update();                             // 0x436284, adds the running events
  void AddEvent(CSpecialEvents::SpecialEvent event);  // 0x43745c
  Entry *GetEntry(int kind);                 // 0x43809c
  void Remove(int kind);                     // 0x4380e4
  std::vector<Entry *> GetButtons();         // 0x4381f4, for the menu

private:
  // Those with a button of their own in the menu.
  static bool HasOwnButton(const Entry &entry) {
    switch (entry.kind) {
    case kMonkeyMoney:
      return entry.modifier >= 2;
    case kTokens: case kProAgent: case kSale: case kPreferredMonkey: case kMonkeyTeam: case kTheCrucible: case kMixNMatch:
    case kPromoBMCMenu: case kPromoBTD6:
      return true;
    default:
      return false;
    }
  }
  static CMultipliers *s_instance;           // 0xb91000
  CGameSystemPointers *systems;
  CBaseFileIO *files;
  CEventManager *events;                     // +0x10
  bool refreshed, ready;                     // +0x18
  int version;                               // +0x1c
  std::string name;                          // +0x20
  std::map<int, Entry> entries;              // +0x38, by kind
  boost::mutex mutex;                        // +0x50
};
