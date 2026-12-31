// What happens when the timer of a building runs out. Event class names are in the binary, other names
// are ours. The end of tower research is in ResearchDone.cpp. FinishRepair differs only in the order of its
// first 14 instructions.
// MATCH 0x77c6a8 _Z18FinishConstructionR11GameSystemsP13CBuildingData
// MATCH 0x77c904 _Z12FinishRepairR11GameSystemsP13CBuildingData
// MATCH 0x77cbf8 _Z19FinishBloonResearchR11GameSystemsP13CBuildingData
// MATCH 0x77cf2c _Z21FinishResourceUpgradeR11GameSystemsP13CBuildingData
// MATCH 0x722244 _ZN13CPowerUpdatedD0Ev
// MATCH 0x7814a0 _ZN22CBuildingBuildCompleteD0Ev
// MATCH 0x7814a4 _ZN22CUpdateBuildingGraphicD0Ev
// MATCH 0x7814a8 _ZN29CBuildingRepairDamageCompleteD0Ev
// MATCH 0x7814ac _ZN22CBloonResearchCompleteD0Ev
// MATCH 0x7814b0 _ZN24CResourceUpgradeCompleteD0Ev
#include "buildings.h"
#include "profile.h"

class CBuildingBuildComplete : public IEvent {
public:
  CBuildingBuildComplete(BuildingId i, CBuildingData *b) : id(i), building(b) {}
  virtual ~CBuildingBuildComplete() {}
  BuildingId id;
  CBuildingData *building;
};
class CBuildingRepairDamageComplete : public IEvent {
public:
  CBuildingRepairDamageComplete(BuildingId i) : id(i) {}
  virtual ~CBuildingRepairDamageComplete() {}
  BuildingId id;
};
class CBloonResearchComplete : public IEvent {
public:
  CBloonResearchComplete(int l, CBuildingData *b) : level(l), building(b) {}
  virtual ~CBloonResearchComplete() {}
  int level;
  CBuildingData *building;
};
class CResourceUpgradeComplete : public IEvent {
public:
  CResourceUpgradeComplete(CBuildingData *b) : building(b) {}
  virtual ~CResourceUpgradeComplete() {}
  CBuildingData *building;
};

void FinishConstruction(GameSystems &systems, CBuildingData *b) {
  b->end = g_clock.Seconds();
  b->built = 1;
  systems.cityManager->AddBuildingEffects(b);
  systems.cityManager->CountBananaBarns();
  systems.bus->Send(new CPowerUpdated);
  boost::shared_ptr<MonkeyCityWorld> city = systems.cityManager->state.lock();
  city->RemoveTimer(b);
  b->lastCollected = g_clock.Seconds();
  systems.bus->Send(new CBuildingBuildComplete(b->def->id, b));
  systems.bus->Send(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, city.get(), 0);
}

void FinishRepair(GameSystems &systems, CBuildingData *b) {
  b->end = g_clock.Seconds();
  b->damaged = 0;
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Send(new CBuildingRepairDamageComplete(b->def->id));
  systems.bus->Send(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 1);
}

void FinishBloonResearch(GameSystems &systems, CBuildingData *b) {
  b->end = g_clock.Seconds();
  b->researching = 0;
  b->upgrading = 0;
  int level = systems.profile->CurrentCity().bloonResearch.Get() + 1;
  systems.bus->Send(new CBloonResearchComplete(level, b));
  systems.cityManager->SetBuildingLevel(b->def->id, level + 2);
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Send(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 4);
}

void FinishResourceUpgrade(GameSystems &systems, CBuildingData *b) {
  systems.cityManager->FinishResourceUpgrade(b);
  b->end = g_clock.Seconds();
  b->improving = 0;
  systems.cityManager->state.lock()->RemoveTimer(b);
  systems.bus->Send(new CPowerUpdated);
  systems.bus->Send(new CResourceUpgradeComplete(b));
  systems.bus->Send(new CUpdateBuildingGraphic(b));
  SaveBuildingTimer(systems, b, systems.cityManager->state.lock().get(), 3);
}
