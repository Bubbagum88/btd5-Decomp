// Picks a random entrance for every bloon.
// MATCH 0x55c848 _GLOBAL__sub_I_RandomisedPathModifier.cpp
// MATCH 0x55cad0 _ZN23CRandomisedPathModifierC2ERKNSt6__ndk16vectorIiNS0_9allocatorIiEEEEj
// MATCH 0x55cbcc _ZN23CRandomisedPathModifier14OnBloonSpawnedER12CPathManagerRKi
// MATCH 0x55cc2c _ZN23CRandomisedPathModifier10OnRoundEndER12CPathManagerRKi
// MATCH 0x55cc30 _ZN23CRandomisedPathModifierD2Ev
// MATCH 0x55cc54 _ZN23CRandomisedPathModifierD0Ev
// MATCH 0x55cc84 _ZNSt6__ndk124uniform_int_distributionIiEclINS_23mersenne_twister_engineImLm32ELm624ELm397ELm31ELm2567483615ELm11ELm4294967295ELm7ELm2636928640ELm15ELm4022730752ELm18ELm1812433253EEEEEiRT_RKNS1_10param_typeE
// MATCH 0x55ce10 _ZNSt6__ndk125__independent_bits_engineINS_23mersenne_twister_engineImLm32ELm624ELm397ELm31ELm2567483615ELm11ELm4294967295ELm7ELm2636928640ELm15ELm4022730752ELm18ELm1812433253EEEjE6__evalENS_17integral_constantIbLb1EEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "path_manager.h"

CRandomisedPathModifier::CRandomisedPathModifier(const std::vector<int> &p, unsigned seed)
    : random(seed), pattern(p), index(0) {}

void CRandomisedPathModifier::OnBloonSpawned(CPathManager &paths, const int &) {
  if (pattern.empty()) return;
  std::uniform_int_distribution<int> any(0, pattern.size() - 1);
  index = any(random);
  paths.SetSpawnNode(pattern[index]);
}

void CRandomisedPathModifier::OnRoundEnd(CPathManager &, const int &) {}

CRandomisedPathModifier::~CRandomisedPathModifier() {}
