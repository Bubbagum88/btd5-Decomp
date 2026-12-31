// The classes in the saved profile and the saved city, written as JSON.
// MATCH 0x83072c _ZN14JSONOutArchive4SaveI8SpendingEEvRKT_
// MATCH 0x830d98 _ZN14JSONOutArchive4SaveI12CCityProfileEEvRKT_
// MATCH 0x834ddc _ZN14JSONOutArchive4SaveI13TerritoryDataEEvRKT_
// MATCH 0x83619c _ZN14JSONOutArchive4SaveI13FriendPresentEEvRKT_
// MATCH 0x836a78 _ZN14JSONOutArchive4SaveI4GiftEEvRKT_
// MATCH 0x836e7c _ZN14JSONOutArchive4SaveI10AdTrackingEEvRKT_
// MATCH 0x837a4c _ZN14JSONOutArchive4SaveI8NoteDataEEvRKT_
// MATCH 0x838168 _ZN14JSONOutArchive4SaveI10AlienEventEEvRKT_
// MATCH 0x7654e4 _ZN14JSONOutArchive4SaveI6RewardEEvRKT_
// MATCH 0x81e59c _ZN8Spending9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x8350a8 _ZN13TerritoryData9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x83579c _ZN14JSONOutArchive4SaveI15TerritoryPlayerEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x8358e0 _ZN14JSONOutArchive4SaveI15TerritoryPlayerEEvRKT_
// MATCH 0x836468 _ZN13FriendPresent9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x836d44 _ZN4Gift9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x837148 _ZN10AdTracking9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x838434 _ZN10AlienEvent9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x838a44 _ZN14JSONOutArchive4SaveI3UFOEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x838b88 _ZN14JSONOutArchive4SaveI3UFOEEvRKT_
// MATCH 0x838e54 _ZN3UFO9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x837d18 _ZN8NoteData9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x7657b0 _ZN6Reward9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x835bac _ZN15TerritoryPlayer9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x831064 _ZN12CCityProfile9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x766700 _ZN14JSONOutArchive4SaveIjjEERS_RKNSt6__ndk14pairIT_T0_EE
// MATCH 0x8321b4 _ZN14JSONOutArchive4SaveINSt6__ndk14pairIjjEEEERS_RKNS1_6vectorIT_NS1_9allocatorIS6_EEEE
// MATCH 0x8322f8 _ZN14JSONOutArchive4SaveI13CappedCounterEEvRKT_
// MATCH 0x8325c4 _ZN13CappedCounter9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x8327b4 _ZN14JSONOutArchive4SaveImfEERS_RKNSt6__ndk13mapIT_T0_NS2_4lessIS4_EENS2_9allocatorINS2_4pairIKS4_S5_EEEEEE
// MATCH 0x832a10 _ZN14JSONOutArchive4SaveI13QuestProgressEERS_RKNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x832b54 _ZN14JSONOutArchive4SaveI13QuestProgressEEvRKT_
// MATCH 0x832e20 _ZN13QuestProgress9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x832f78 _ZN14JSONOutArchive4SaveImNSt6__ndk16vectorIiNS1_9allocatorIiEEEEEERS_RKNS1_3mapIT_T0_NS1_4lessIS8_EENS3_INS1_4pairIKS8_S9_EEEEEE
// MATCH 0x833318 _ZN14JSONOutArchive4SaveI15DefenseProgressEEvRKT_
// MATCH 0x8335e4 _ZN15DefenseProgress9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x8337e4 _ZN14JSONOutArchive4SaveI9GridPointEEvRKT_
// MATCH 0x833ab4 _ZN14JSONOutArchive4SaveI10OpenBattleEEvRKT_
// MATCH 0x833d80 _ZN10OpenBattle9SerializeI14JSONOutArchiveEEvRT_S3_
// MATCH 0x833ed0 _ZN14JSONOutArchive4SaveI11BattleMatchEEvRKT_
// MATCH 0x83419c _ZN11BattleMatch9SerializeI14JSONOutArchiveEEvRT_S3_
#include "saved_parts_io.h"
#include "saved_city_io.h"

template void JSONOutArchive::Save(const Spending &);
template void JSONOutArchive::Save(const CCityProfile &);
template void JSONOutArchive::Save(const TerritoryData &);
template void JSONOutArchive::Save(const FriendPresent &);
template void JSONOutArchive::Save(const Gift &);
template void JSONOutArchive::Save(const AdTracking &);
template void JSONOutArchive::Save(const NoteData &);
template void JSONOutArchive::Save(const AlienEvent &);
