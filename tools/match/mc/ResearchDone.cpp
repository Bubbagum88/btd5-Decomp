// What happens when a tower upgrade has been researched. CTowerUpgradeComplete is in the binary,
// other names are ours.
// MATCH 0x77d248 _Z21CompleteTowerResearchR11GameSystemsP8Building
// MATCH 0x77e3c4 _ZN9CityState11RemoveTimerEPK8Building
#include "buildings.h"
#include "profile.h"

class CTowerUpgradeComplete : public GameEvent {
public:
  CTowerUpgradeComplete(unsigned long t, int p, int i, int x, Building *b, bool v)
      : tower(t), path(p), tier(i), xp(x), building(b), flag(v) {}
  virtual ~CTowerUpgradeComplete() {}
  unsigned long tower;
  int path, tier;               // +0x10
  int xp;                       // +0x18
  Building *building;           // +0x20
  bool flag;                    // +0x28
};

void CityState::RemoveTimer(const Building *b) {
  for (unsigned i = 0; i < timers.size(); ++i)
    if (timers[i].timer->building == b) {
      timers.erase(timers.begin() + i);
      return;
    }
}

// Raises the level of the research building, and for a 4th upgrade that of the tower's own building.
void CompleteTowerResearch(GameSystems &systems, Building *b) {
  unsigned long now = g_clock.Seconds();
  const CTowerBuildingUpgradeDefinition *tower = systems.cityManager->FindTower(b->def->GetTowerName(0));
  if (!tower) return;
  int path = b->research.path, tier = b->research.tier;
  const TowerUpgradeResearch *upgrade = tower->tiers[path][tier];
  b->researching = 0;
  b->upgrading = 0;
  systems.bus->Post(new CTowerUpgradeComplete(tower->tower, path, tier, upgrade->xpGiven.Get(), b, true));
  if (tier + 1 >= b->level) systems.cityManager->SetBuildingLevel(b->def->id, tier + 2);
  if (tier == 3) {
    unsigned long type = tower->tower;
    int count = systems.profile->CurrentCity().CountUpgradesFrom(type, 3);
    BuildingId id = systems.cityManager->BuildingsByTower()[type];
    const CBuildingDefinition *def = systems.cityManager->FindDefinition(id);
    if (def && def->category == 0) systems.cityManager->SetBuildingLevel(id, count + 1);
  }
  b->end = now;
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Post(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 2);
}
