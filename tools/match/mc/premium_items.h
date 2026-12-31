// What the store sells for real money or Bloonstones, read from StoreItems.json. CPremiumItemsManager is in the
// binary, the rest of the names are ours.
#pragma once
#include <string>
#include <vector>
#include "buildings.h"
#include "mc_min.h"
#include "store_interface.h"

struct GameSystems;

struct CPremiumItem {
  struct Building {
    Building() : building(0) {}
    BuildingId building;
    ObfuscatedUInt quantity;
  };
  CPremiumItem()
      : showInStore(false), showTitleInStore(false), premium(true), consumable(false), bloonstones(0), cityCash(0),
        monkeyKnowledge(0), ancientKnowledge(0), wildcardKnowledge(0), offerTime(0), storeType(0), minLevel(0) {}
  std::string id;                      // +0x0, "_ID"
  bool showInStore;                    // +0x18
  bool showTitleInStore;               // +0x19
  bool premium;                        // +0x1a
  bool consumable;                     // +0x1b
  ObfuscatedInt bloonstones;           // +0x1c
  std::string bloonstonesSku;          // +0x30
  ObfuscatedInt cityCash;              // +0x48
  ObfuscatedInt monkeyKnowledge;       // +0x58, packs
  ObfuscatedInt ancientKnowledge;      // +0x68
  ObfuscatedInt wildcardKnowledge;     // +0x78
  int offerTime;                       // +0x88
  int storeType;                       // +0x8c, the store's tab
  unsigned minLevel;                   // +0x90
  std::string offer;                   // +0x98, "offer_iap"
  std::string price;                   // +0xb0, shown when the app store gives none
  std::string requiredEvent;           // +0xc8
  std::vector<Building> buildings;     // +0xe0
};

class CPremiumItemsManager : public CStoreInterfaceDelegate {
public:
  CPremiumItemsManager();  // 0x75c690
  virtual ~CPremiumItemsManager();             // 0x75c6b0
  virtual void LoadLocalizedTitles();             // 0x75f3b8, fills in missing titles
  void Load();                                 // 0x75c7a0
  const CPremiumItem &GetItem(const std::string &id) const;  // 0x75e658
  bool IsValidItemName(const std::string &id) const;                  // 0x75e748
  void GrantPendingPurchases();                           // 0x75e84c
  void UnlockIap(const std::string &id);                  // 0x75e8a8, not matched
  void Update();                                          // 0x75f394

  GameSystems *systems;              // +0x8
  std::vector<CPremiumItem> items;   // +0x10
  bool productsKnown;                // +0x28
};
