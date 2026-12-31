// What the store sells: StoreItems.json and the purchases it grants.
// MATCH 0x75c690 _ZN20CPremiumItemsManagerC2Ev
// MATCH 0x75c6b0 _ZN20CPremiumItemsManagerD2Ev
// MATCH 0x75c77c _ZN20CPremiumItemsManagerD0Ev
// MATCH 0x75c5dc _ZN12CPremiumItemD2Ev
// MATCH 0x75c0d0 _ZN12CPremiumItemC2Ev
// NEAR  0x75c7a0 _ZN20CPremiumItemsManager4LoadEv
// MATCH 0x75e3d0 _ZN12SProductInfoC2ENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_bS6_bib
// MATCH 0x75e59c _ZN12SProductInfoD2Ev
// NEAR  0x75e658 _ZNK20CPremiumItemsManager7GetItemERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75e748 _ZNK20CPremiumItemsManager15IsValidItemNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x75e84c _ZN20CPremiumItemsManager21GrantPendingPurchasesEv
// MATCH 0x75f394 _ZN20CPremiumItemsManager6UpdateEv
// MATCH 0x75f3b8 _ZN20CPremiumItemsManager19LoadLocalizedTitlesEv
// MATCH 0x695930 _ZN23CStoreInterfaceDelegate8Unknown8Ev
// MATCH 0x695934 _ZN23CStoreInterfaceDelegate8Unknown9Ev
// MATCH 0x75f4e8 _ZN23CStoreInterfaceDelegate8Unknown2Ev
// MATCH 0x75f4ec _ZN23CStoreInterfaceDelegate8Unknown3Ev
// MATCH 0x75f4f0 _ZN23CStoreInterfaceDelegate8Unknown4Ev
// MATCH 0x75f4f4 _ZN23CStoreInterfaceDelegate8Unknown5Ev
// MATCH 0x75f4f8 _ZN23CStoreInterfaceDelegate8Unknown6Ev
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "premium_items.h"
#include "game_event.h"
#include "json_read.h"
#include "json_wrapper.h"
#include "logger.h"
#include "profile.h"

class CLoc {
public:
  std::string GetText(const std::string &id, void *unknown) const;  // 0xbe98bc
};

CPremiumItemsManager::CPremiumItemsManager() : systems(0), productsKnown(false) {}

static CPremiumItem kNoItem;  // what GetItem gives for a name it doesn't know

CPremiumItemsManager::~CPremiumItemsManager() { systems->store->RemoveDelegate(this); }

void CPremiumItemsManager::Load() {
  systems->store->AddDelegate(this);
  std::vector<SProductInfo> products;
  try {
    CJSONWrapper wrapper(systems->files);
    std::string file = "Assets/JSON/City/StoreItems.json";
    json_spirit::mObject root = wrapper.ReadObject(file);
    JSON_PropertyReader reader;
    reader.SetObject(root);
    json_spirit::mArray all;
    reader.Read(all, "Items");
    for (unsigned i = 0; i < all.size(); ++i) {
      reader.SetArray(all);
      json_spirit::mObject entry;
      reader.ReadElement(entry, i);
      reader.SetObject(entry);
      CPremiumItem item;
      std::string storeName;
      reader.Read(item.id, "_ID");
      reader.TryRead(storeName, "platform_id_google");
      reader.TryRead(item.price, "price");
      reader.TryRead(item.consumable, "consumable");
      unsigned bloonstones = 0;
      reader.TryRead(bloonstones, "value_bloonstones");
      item.bloonstones = bloonstones;
      std::string sku;
      reader.TryRead(sku, "value_bloonstones_sku_key");
      item.bloonstonesSku = sku;
      int cityCash = 0;
      reader.TryRead(cityCash, "value_citycash");
      item.cityCash = cityCash;
      int knowledge = 0;
      reader.TryRead(knowledge, "value_mk_pack");
      item.monkeyKnowledge = knowledge;
      int ancient = 0;
      reader.TryRead(ancient, "value_ancient_mk_pack");
      item.ancientKnowledge = ancient;
      int wildcard = 0;
      reader.TryRead(wildcard, "value_wildcard_mk_pack");
      item.wildcardKnowledge = wildcard;
      reader.TryRead(item.offerTime, "offer_time");
      reader.TryRead(item.offer, "offer_iap");
      reader.TryRead(item.showInStore, "show_in_store");
      reader.TryRead(item.showTitleInStore, "show_title_in_store");
      reader.TryRead(item.premium, "is_premium");
      reader.TryRead(item.storeType, "store_type");
      reader.TryRead(item.minLevel, "minLevel");
      reader.TryRead(item.requiredEvent, "requiredEvent");
      std::string buildingRewards;
      reader.TryRead(buildingRewards, "building_rewards");
      if (!buildingRewards.empty()) {
        json_spirit::mValue value;
        if (json_spirit::read_string(buildingRewards, value)) {
          json_spirit::mArray rewards = value.get_array();
          JSON_PropertyReader rewardReader;
          for (unsigned j = 0; j < rewards.size(); ++j) {
            rewardReader.SetArray(rewards);
            json_spirit::mObject rewardEntry;
            rewardReader.ReadElement(rewardEntry, j);
            rewardReader.SetObject(rewardEntry);
            CPremiumItem::Building reward;
            std::string name;
            unsigned quantity = 0;
            rewardReader.TryRead(name, "building_id");
            rewardReader.TryRead(quantity, "quantity");
            reward.quantity = quantity;
            reward.building = HashBuildingId(name);
            item.buildings.push_back(reward);
          }
        } else {
          Logger::Get().Log("Game/Managers/PremiumItemsManager.cpp", "void CPremiumItemsManager::Load()", 131,
                            "CPremiumItemsManager: Cannot parse buildingRewardsJSON data");
        }
      }
      items.push_back(item);
      if (!storeName.empty()) products.push_back(SProductInfo(item.id, storeName, item.consumable, item.price));
    }
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Managers/PremiumItemsManager.cpp", "void CPremiumItemsManager::Load()", 184, "Failed to parse store data: %s", e.what());
  }
  systems->store->RequestProducts(products);
}

const CPremiumItem &CPremiumItemsManager::GetItem(const std::string &id) const {
  for (std::vector<CPremiumItem>::const_iterator i = items.begin(); i != items.end(); ++i)
    if (i->id == id) return *i;
  return kNoItem;
}

bool CPremiumItemsManager::IsValidItemName(const std::string &id) const {
  for (std::vector<CPremiumItem>::const_iterator i = items.begin(); i != items.end(); ++i)
    if (i->id == id) return true;
  return false;
}

void CPremiumItemsManager::GrantPendingPurchases() {
  CPlayerProfile *profile = systems->profile;
  while (profile->HasPendingPurchase()) {
    UnlockIap(profile->NextPendingPurchase());
    profile->PopPendingPurchase();
  }
}

void CPremiumItemsManager::Update() {
  if (productsKnown && systems->profile->synced) systems->store->RestorePurchases();
}

void CPremiumItemsManager::LoadLocalizedTitles() {
  for (std::vector<CPremiumItem>::iterator i = items.begin(); i != items.end(); ++i) {
    SProductInfo *product = systems->store->FindProduct(i->id);
    if (product && product->title.empty()) product->title = systems->texts->GetText("LOC_STORE_" + i->id, 0);
  }
  productsKnown = true;
}
