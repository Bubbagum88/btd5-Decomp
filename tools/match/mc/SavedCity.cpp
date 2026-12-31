// The saved city, read from JSON.
// MATCH 0x81407c _ZN13JSONInArchive5FieldINSt6__ndk16vectorI12CCityProfileNS1_9allocatorIS3_EEEEEERS_RK10NamedValueIT_E
// MATCH 0x83a9e8 _ZN13JSONInArchive4LoadI12CCityProfileEERS_RNSt6__ndk16vectorIT_NS3_9allocatorIS5_EEEE
// MATCH 0x824bd8 _ZN13JSONInArchive4LoadI12CCityProfileEEvRT_
// MATCH 0x824d6c _ZN12CCityProfile9SerializeI13JSONInArchiveEEvRT_S3_
// MATCH 0x81f5b0 _ZN12CCityProfileC2ERKS_
// MATCH 0x8202b8 _ZNSt6__ndk16vectorI13QuestProgressNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0x820498 _ZN10ObfuscatedIdEC2ERKS0_
// MATCH 0x82d458 _ZNSt6__ndk16vectorI12CCityProfileNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
#include "saved_city_io.h"

template JSONInArchive &JSONInArchive::Field(const NamedValue<std::vector<CCityProfile> > &);
