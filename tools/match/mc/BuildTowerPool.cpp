// The towers that the city's buildings give for a tile battle. Names are ours.
// MATCH 0xa69660 _Z14BuildTowerPoolRK10CityScreenR11BattleSetup
#include <set>
#include "buildings.h"
#include "tower_pool.h"

typedef unsigned long TowerId;
const TowerId kNoTower = 1;
const TowerId kRedHotSpikes = 1ul << 39;

struct CityScreen {
  char pad0[0x158];
  GameSystems *systems;             // +0x158
  char pad160[0xd0];
  CityState *city;                  // +0x230
};
struct BattleSetup {
  char pad0[0xb8];
  std::set<TowerId> blockedTowers;  // +0xb8, can't be upgraded
  char padd0[0x48];
  CTowerPool pool;                  // +0x118
};

enum { kBananaFarm = 0, kMADB = 4 };
extern ObfuscatedUInt g_redHotSpikes;  // 0x1656d40, 10

void BuildTowerPool(const CityScreen &screen, BattleSetup &setup) {
  setup.pool.Clear();
  setup.blockedTowers.clear();
  const CityState &city = *screen.city;
  const Building *madb = city.FindBuildingById(GetSpecialBuildingId(kMADB));
  bool hasMADB = madb && madb->built;
  BuildingId farm = GetSpecialBuildingId(kBananaFarm);
  for (unsigned i = 0; i < city.buildings.size(); ++i) {
    const Building &b = *city.buildings[i];
    const CBuildingDefinition *def = b.def;
    if (def->category == 0 || (b.id == farm && hasMADB)) {
      if (!b.built) continue;
      TowerId type = def->kind;
      if (type != kNoTower) {
        if (b.damaged || b.abducted) {
          setup.pool.GiveUnavailable(type);
        } else {
          for (int n = 0; n < def->towers.Get(); ++n) setup.pool.Give(type);
        }
      }
    } else if (def->category == 1) {
      if (b.abducted && def->towerNames.size() > 0) {
        const TowerUpgrades *tower = screen.systems->cityManager->FindTower(def->towerNames[0]);
        if (tower) {
          TowerId id = tower->id;
          if (id != kNoTower) setup.blockedTowers.insert(id);
        }
      }
    }
  }
  for (unsigned i = 0; i < g_redHotSpikes.Get(); ++i) setup.pool.Give(kRedHotSpikes);
}
