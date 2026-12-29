// What happens when the timer of a building runs out. Event class names are in the binary, other names
// are ours. The end of tower research is in ResearchDone.cpp. FinishRepair differs only in the order of its
// first 14 instructions.
// MATCH 0x77c6a8 _Z18FinishConstructionR11GameSystemsP8Building
// NEAR  0x77c904 _Z12FinishRepairR11GameSystemsP8Building
// MATCH 0x77cbf8 _Z19FinishBloonResearchR11GameSystemsP8Building
// MATCH 0x77cf2c _Z21FinishResourceUpgradeR11GameSystemsP8Building
#include "buildings.h"
#include "profile.h"

class CPowerUpdated : public GameEvent {
public:
  CPowerUpdated() {}
  virtual ~CPowerUpdated() {}
};
class CBuildingBuildComplete : public GameEvent {
public:
  CBuildingBuildComplete(BuildingId i, Building *b) : id(i), building(b) {}
  virtual ~CBuildingBuildComplete() {}
  BuildingId id;
  Building *building;
};
class CBuildingRepairDamageComplete : public GameEvent {
public:
  CBuildingRepairDamageComplete(BuildingId i) : id(i) {}
  virtual ~CBuildingRepairDamageComplete() {}
  BuildingId id;
};
class CBloonResearchComplete : public GameEvent {
public:
  CBloonResearchComplete(int l, Building *b) : level(l), building(b) {}
  virtual ~CBloonResearchComplete() {}
  int level;
  Building *building;
};
class CResourceUpgradeComplete : public GameEvent {
public:
  CResourceUpgradeComplete(Building *b) : building(b) {}
  virtual ~CResourceUpgradeComplete() {}
  Building *building;
};

void FinishConstruction(GameSystems &systems, Building *b) {
  b->end = g_clock.Seconds();
  b->built = 1;
  systems.cityManager->AddBuildingEffects(b);
  systems.cityManager->CountBananaBarns();
  systems.bus->Post(new CPowerUpdated);
  boost::shared_ptr<CityState> city = systems.cityManager->state.lock();
  city->RemoveTimer(b);
  b->lastCollected = g_clock.Seconds();
  systems.bus->Post(new CBuildingBuildComplete(b->def->id, b));
  systems.bus->Post(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, city.get(), 0);
}

void FinishRepair(GameSystems &systems, Building *b) {
  b->end = g_clock.Seconds();
  b->damaged = 0;
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Post(new CBuildingRepairDamageComplete(b->def->id));
  systems.bus->Post(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 1);
}

void FinishBloonResearch(GameSystems &systems, Building *b) {
  b->end = g_clock.Seconds();
  b->researching = 0;
  b->upgrading = 0;
  int level = systems.profile->CurrentCity().bloonResearch.Get() + 1;
  systems.bus->Post(new CBloonResearchComplete(level, b));
  systems.cityManager->SetBuildingLevel(b->def->id, level + 2);
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Post(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 4);
}

void FinishResourceUpgrade(GameSystems &systems, Building *b) {
  systems.cityManager->FinishResourceUpgrade(b);
  b->end = g_clock.Seconds();
  b->improving = 0;
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Post(new CPowerUpdated);
  systems.bus->Post(new CResourceUpgradeComplete(b));
  systems.bus->Post(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 3);
}
