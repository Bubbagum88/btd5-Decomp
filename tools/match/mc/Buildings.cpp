// Single buildings: ids, timers, power, repair. Names are ours.
// MATCH 0x788180 _Z14HashBuildingIdRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x7881b4 _Z20GetSpecialBuildingIdRKi
// MATCH 0x7136c4 _ZNK9CityState16FindBuildingByIdEj
// MATCH 0x77f0f8 _ZNK12TimerManager9FindTimerEPK8Building
// MATCH 0x77e580 _ZN12TimerManager5BreakEP8Building
// MATCH 0x77c630 _ZN12TimerManager13CompleteTimerEPK8Building
// MATCH 0x89e234 _ZNK14CBuildingTimer12GetRemainingEv
// MATCH 0x89df54 _ZN14CBuildingTimer5ResetEii
// MATCH 0x7ff0d8 _ZNK7Profile22GetStoredBuildingCountEj
#include <algorithm>
#include <map>
#include "buildings.h"
#include "profile.h"

unsigned long Fnv1a32(const char *s, unsigned basis, unsigned prime);  // 0xc7bdbc

BuildingId HashBuildingId(const std::string &name) { return Fnv1a32(name.c_str(), 0x811c9dc5, 0x1000193); }

extern std::map<int, BuildingId> g_specialBuildings __attribute__((visibility("default")));
static const BuildingId kNoBuilding = -1;

const BuildingId &GetSpecialBuildingId(const int &which) {
  std::map<int, BuildingId>::const_iterator it = g_specialBuildings.find(which);
  return it == g_specialBuildings.end() ? kNoBuilding : it->second;
}

Building *CityState::FindBuildingById(BuildingId id) const {
  for (unsigned i = 0; i < buildings.size(); ++i)
    if (buildings[i]->id == id) return buildings[i].get();
  for (unsigned i = 0; i < resources.size(); ++i)
    if (resources[i]->id == id) return resources[i].get();
  return 0;
}

boost::shared_ptr<CBuildingTimer> TimerManager::FindTimer(const Building *b) const {
  for (unsigned i = 0; i < timers.size(); ++i)
    if (timers[i].timer->building == b) return timers[i].timer;
  return boost::shared_ptr<CBuildingTimer>();
}

// A broken building needs its repair time again, 10 minutes at least.
void TimerManager::Break(Building *b) {
  long seconds = std::max<long>(b->def->repairMinutes.Get() * 60, 600);
  b->damaged = 1;
  b->start = g_clock.Seconds();
  b->end = b->start + seconds;
  AddTimer(b, b->start, b->end, true);
  bus->Post(new CUpdateBuildingGraphic(b));
}

void TimerManager::CompleteTimer(const Building *b) {
  if (!b->built)
    CompleteConstruction();
  else if (b->damaged)
    CompleteRepair();
  else if (b->upgrading)
    CompleteUpgrade();
  else if (b->moving)
    CompleteMove();
  else if (b->researching)
    CompleteTowerResearch();
  profile->Save(false);
}

long CBuildingTimer::GetRemaining() const {
  long now = g_clock.Seconds();
  return (long)endTime > now ? endTime - now : 0;
}

void CBuildingTimer::Reset(int elapsed, int length) {
  duration = length;
  endTime = g_clock.Seconds() + (length - elapsed);
}

unsigned Profile::GetStoredBuildingCount(unsigned id) const {
  std::map<unsigned, ObfuscatedUInt>::const_iterator it = storedBuildings.find(id);
  return it != storedBuildings.end() ? it->second.Get() : 0;
}
