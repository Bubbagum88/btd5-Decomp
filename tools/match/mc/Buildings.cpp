// Single buildings: ids, timers, power, repair. Names are ours.
// MATCH 0x77ee44 _ZN15MonkeyCityWorld21RemoveCollectionTimerEPK13CBuildingData
// MATCH 0x77f074 _ZNK15MonkeyCityWorld19FindCollectionTimerEPK13CBuildingData
// MATCH 0x788180 _Z14HashBuildingIdRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x7881b4 _Z20GetSpecialBuildingIdRKi
// MATCH 0x7136c4 _ZNK15MonkeyCityWorld16FindBuildingByIdEj
// MATCH 0x77f0f8 _ZNK15MonkeyCityWorld9FindTimerEPK13CBuildingData
// MATCH 0x77e580 _Z13BreakBuildingR11GameSystemsP13CBuildingData
// MATCH 0x77c630 _Z13CompleteTimerR11GameSystemsP13CBuildingData
// MATCH 0x77fffc _Z18StartTowerResearchR11GameSystemsP13CBuildingDataiimm
// MATCH 0x7ff0d8 _ZNK14CPlayerProfile22GetStoredBuildingCountEj
// MATCH 0x786240 _ZN13CBuildingDataC1ERK6CVec2iP19CBuildingDefinitionjill
#include <algorithm>
#include <map>
#include "buildings.h"
#include "collection_timer.h"
#include "profile.h"

unsigned long Fnv1a32(const char *s, unsigned long basis, unsigned long prime);  // 0xc7bdbc

BuildingId HashBuildingId(const std::string &name) { return Fnv1a32(name.c_str(), 0x811c9dc5, 0x1000193); }

extern std::map<int, BuildingId> g_specialBuildings __attribute__((visibility("default")));
static const BuildingId kNoBuilding = -1;

const BuildingId &GetSpecialBuildingId(const int &which) {
  std::map<int, BuildingId>::const_iterator it = g_specialBuildings.find(which);
  return it == g_specialBuildings.end() ? kNoBuilding : it->second;
}

CBuildingData *MonkeyCityWorld::FindBuildingById(BuildingId id) const {
  for (unsigned i = 0; i < buildings.size(); ++i)
    if (buildings[i]->id == id) return buildings[i].get();
  for (unsigned i = 0; i < resources.size(); ++i)
    if (resources[i]->id == id) return resources[i].get();
  return 0;
}

boost::shared_ptr<CBuildingTimer> MonkeyCityWorld::FindTimer(const CBuildingData *b) const {
  for (unsigned i = 0; i < timers.size(); ++i)
    if (timers[i].timer->building == b) return timers[i].timer;
  return boost::shared_ptr<CBuildingTimer>();
}

// A broken building needs its repair time again, 10 minutes at least.
void BreakBuilding(GameSystems &systems, CBuildingData *b) {
  long seconds = std::max<long>(b->def->repairMinutes.Get() * 60, 600);
  b->damaged = 1;
  b->start = g_clock.Seconds();
  b->end = b->start + seconds;
  AddTimer(systems, b, b->start, b->end, true);
  systems.bus->Send(new CUpdateBuildingGraphic(b));
}

void CompleteTimer(GameSystems &systems, CBuildingData *b) {
  if (!b->built)
    CompleteConstruction(systems, b);
  else if (b->damaged)
    CompleteRepair(systems, b);
  else if (b->upgrading)
    CompleteUpgrade(systems, b);
  else if (b->improving)
    CompleteMove(systems, b);
  else if (b->researching)
    CompleteTowerResearch(systems, b);
  systems.profile->Save(false);
}

// Restarting with a longer time than what is left on the building's timer is ignored.
void StartTowerResearch(GameSystems &systems, CBuildingData *b, int path, int tier, unsigned long start,
                        unsigned long end) {
  if (b->def->category != 1) return;
  unsigned long nowMs = g_clock.nowMs;
  long remaining = 0;
  {
    boost::shared_ptr<MonkeyCityWorld> city = systems.cityManager->state.lock();
    boost::shared_ptr<CBuildingTimer> timer = city->FindTimer(b);
    if (timer) remaining = timer->GetRemaining();
  }
  b->start = start;
  b->end = end;
  b->research.path = path;
  b->research.tier = tier;
  b->researching = 1;
  b->upgrading = 0;
  if (remaining && (long)(end - nowMs / 1000) > remaining) return;
  AddTimer(systems, b, start, end, false);
  systems.bus->Send(new CUpdateBuildingGraphic(b));
}

unsigned CPlayerProfile::GetStoredBuildingCount(unsigned id) const {
  std::map<unsigned, ObfuscatedUInt>::const_iterator it = storedBuildings.find(id);
  return it != storedBuildings.end() ? it->second.Get() : 0;
}

boost::shared_ptr<CCollectionTimer> MonkeyCityWorld::FindCollectionTimer(const CBuildingData *b) const {
  for (unsigned i = 0; i < collections.size(); ++i)
    if (collections[i]->building == b) return collections[i];
  return boost::shared_ptr<CCollectionTimer>();
}

void MonkeyCityWorld::RemoveCollectionTimer(const CBuildingData *b) {
  boost::shared_ptr<CCollectionTimer> timer = FindCollectionTimer(b);
  std::vector<boost::shared_ptr<CCollectionTimer> >::iterator it = std::find(collections.begin(), collections.end(), timer);
  if (it != collections.end()) collections.erase(it);
}

extern unsigned g_nextBuildingNumber __attribute__((visibility("hidden")));   // 0x15a43d0

CBuildingData::CBuildingData(const CVec2i &at, CBuildingDefinition *d, tBuildingType i, int l, time_t s, time_t e)
    : def(d), lastCollected(0), start(s), end(e), id(i) {
  cell.x = at.x;
  cell.y = at.y;
  configuration = 0;
  level = l;
  *(unsigned char *)&research = 0;
  *((unsigned char *)&research + 1) = 0;
  unknown34 = false;
  ((signed char *)&turn)[1] = 0;
  ((signed char *)&turn)[0] = 0;
  number = g_nextBuildingNumber++;
}

