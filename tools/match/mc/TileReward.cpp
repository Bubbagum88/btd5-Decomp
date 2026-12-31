// Pays the reward of a tile battle (monkey-city/docs/rewards.md). Names are ours.
// MATCH 0xa6c158 _Z11ApplyRewardP10CityScreenR10TileReward
// MATCH 0x861de8 _Z15SpecialItemNameRKj
// SYM 0x15bc120 g_terrainStatics
#include "battle_setup.h"
#include "report.h"

// The statics of the original's file, see BattleLookup.cpp.
struct TerrainStatics {
  char pad0[0x3e0];
  std::string itemNames[26];
};
extern TerrainStatics g_terrainStatics;

const unsigned kItemBits[26] = {
    0x2,     0x4,     0x8,     0x10,     0x20,     0x40,     0x80,     0x100,     0x200,
    0x400,   0x800,   0x1000,  0x2000,   0x4000,   0x8000,   0x10000,  0x20000,   0x40000,
    0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000};

std::string SpecialItemName(const unsigned &item) {
  for (int i = 0; i < 26; ++i)
    if (item == kItemBits[i]) return g_terrainStatics.itemNames[i];
  return g_terrainStatics.itemNames[0];
}

void ApplyReward(CityScreen *screen, TileReward &reward) {
  CPlayerProfile *profile = screen->systems->profile;
  profile->CurrentCity().AddCash(reward.cash.Get());
  profile->CurrentCity().AddXP(reward.xp.Get(), "TileCapture");
  profile->AddBloonstones(reward.bloonstones.Get());
  profile->CurrentCity().AddBloontonium(reward.bloontonium.Get());
  if (reward.item == 1) profile->CurrentCity().AddCash(2000);
  if (reward.item) {
    Reporter::Get()->Send(ReportEvent("gotSpecialItem") << "item_name" << SpecialItemName(reward.item) << "city_level"
                              << screen->systems->profile->CityLevel() << "city_index" << screen->systems->profile->currentCity,
                          1, 0, 2);
    profile->CurrentCity().items |= reward.item;
  }
  profile->CurrentCity().SpendHonor(reward.honorLoss.Get());
  profile->CurrentCity().AddHonor(reward.honor.Get());
  profile->CurrentCity().SpendCash(reward.cashLoss.Get(), "PVP Loss");
  screen->systems->cityManager->BreakBuildings(reward.damage.Get());
  screen->systems->cityManager->ApplyCapacityItems();
  profile->Save(false);
}
