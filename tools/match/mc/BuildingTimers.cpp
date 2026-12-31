// The timers a building gets when it is put on the map. Names are ours.
// MATCH 0x77f904 _Z16AddBuildingTimerR11GameSystemsP13CBuildingData
// MATCH 0x77f180 _Z18AddCollectionTimerP11GameSystemsPK13CBuildingDatai
// MATCH 0x77f500 _ZN5boost11make_sharedI16CCollectionTimerJP13CBuildingDataRiRP11GameSystemsEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x7814b8 _ZNSt6__ndk16vectorIN5boost10shared_ptrI16CCollectionTimerEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
#include <boost/make_shared.hpp>
#include "buildings.h"
#include "collection_timer.h"

void AddBuildingTimer(GameSystems &systems, CBuildingData *b) {
  if (b->built && !b->damaged && !b->improving && !b->researching && !b->upgrading) return;
  AddTimer(systems, b, b->start, b->end, b->damaged);
}

void AddCollectionTimer(GameSystems *systems, const CBuildingData *b, int limit) {
  boost::shared_ptr<MonkeyCityWorld> world = systems->cityManager->state.lock();
  if (b->def->id == GetSpecialBuildingId(kBananaFarm) || b->def->id == GetSpecialBuildingId(kBloonInflationFactory)) {
    boost::shared_ptr<CCollectionTimer> timer = boost::make_shared<CCollectionTimer>(const_cast<CBuildingData *>(b), limit, systems);
    world->AddCollectionTimer(timer);
  }
}
