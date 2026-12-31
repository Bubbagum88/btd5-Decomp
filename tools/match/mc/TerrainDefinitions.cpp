// The terrain definitions: rewards, tracks, pictures and favoured towers of a terrain or special terrain.
// MATCH 0x85b420 _ZN22CTerrainDefinitionBaseC1ERKiiRKNSt6__ndk16vectorINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEENS7_IS9_EEEERKjS1_S1_S1_S1_RKfS1_S1_S1_b
// MATCH 0x85bcd4 _ZN22CTerrainDefinitionBase18SetTrackDifficultyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKf
// MATCH 0x85c130 _ZN25CSpecialTerrainDefinitionC1EiiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiRKNS0_6vectorIS6_NS4_IS6_EEEESD_RKjRKiSH_SH_SH_RKfSH_SH_SH_bi
// MATCH 0x85c2ac _ZN18CTerrainDefinitionC1EiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiiRKNS0_6vectorIS6_NS4_IS6_EEEERKjRKiSH_SH_SH_RKfSH_SH_SH_
// MATCH 0x85c418 _ZN18CTerrainDefinition9SetTowersERKNSt6__ndk16vectorINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEENS5_IS7_EEEERKNS1_INS0_4pairIS7_fEENS5_ISD_EEEE
// MATCH 0x85c46c _ZN22CTerrainDefinitionBaseD1Ev
// MATCH 0x85c538 _ZN22CTerrainDefinitionBaseD0Ev
// MATCH 0x85c55c _ZN25CSpecialTerrainDefinitionD1Ev
// MATCH 0x85c5e8 _ZN25CSpecialTerrainDefinitionD0Ev
// MATCH 0x85c67c _ZN18CTerrainDefinitionD1Ev
// MATCH 0x85c744 _ZN18CTerrainDefinitionD0Ev
// MATCH 0x85c768 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS5_IS8_EEE21__push_back_slow_pathIS8_EEvOT_
// MATCH 0x85c930 _ZNSt6__ndk113__stable_sortIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_T_NS_15iterator_traitsISE_E15difference_typeEPNSH_10value_typeEl
// MATCH 0x85cb5c _ZNSt6__ndk116__insertion_sortIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_T_
// MATCH 0x85ccf4 _ZNSt6__ndk118__stable_sort_moveIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_T_NS_15iterator_traitsISE_E15difference_typeEPNSH_10value_typeE
// MATCH 0x85cf64 _ZNSt6__ndk119__merge_move_assignIR11EasierTrackPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEESB_NS_11__wrap_iterISB_EEEEvT0_SE_T1_SF_T2_T_
// MATCH 0x85d124 _ZNSt6__ndk115__inplace_mergeIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_SE_T_NS_15iterator_traitsISE_E15difference_typeESI_PNSH_10value_typeEl
// MATCH 0x85d4cc _ZNSt6__ndk121__insertion_sort_moveIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_PNS_15iterator_traitsISE_E10value_typeET_
// MATCH 0x85d688 _ZNSt6__ndk124__buffered_inplace_mergeIR11EasierTrackNS_11__wrap_iterIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEEEEvT0_SE_SE_T_NS_15iterator_traitsISE_E15difference_typeESI_PNSH_10value_typeE
// MATCH 0x85d7f0 _ZNSt6__ndk120__half_inplace_mergeI11EasierTrackPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS_11__wrap_iterISA_EESC_EEvT0_SD_T1_SE_T2_T_
// MATCH 0x85d968 _ZNSt6__ndk120__half_inplace_mergeINS_8__negateIR11EasierTrackEENS_16reverse_iteratorIPNS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEEEENS5_INS_11__wrap_iterISE_EEEESI_EEvT0_SJ_T1_SK_T2_T_
// MATCH 0x85daf4 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEfEENS5_IS8_EEE6assignIPS8_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS8_NS_15iterator_traitsISE_E9referenceEEE5valueEvE4typeESE_SE_
#include <algorithm>
#include "terrain_definitions.h"

CTerrainDefinitionBase::CTerrainDefinitionBase(const int &level, int type, const std::vector<std::string> &pictures,
                                               const unsigned &item, const int &cashFixed, const int &cashDiff,
                                               const int &cashLives, const int &bloonstonesFixed,
                                               const float &bloonstonesDiff, const int &bloontonium, const int &xpFixed,
                                               const int &xpDiff, bool replayable)
    : type(type), item(item), level(level), pictures(pictures), cashFixed(cashFixed), cashDiff(cashDiff),
      cashLives(cashLives), bloonstonesFixed(bloonstonesFixed), bloonstonesDiff(bloonstonesDiff),
      bloontonium(bloontonium), xpFixed(xpFixed), xpDiff(xpDiff), replayable(replayable) {}

CTerrainDefinitionBase::~CTerrainDefinitionBase() {}

struct HasName {
  HasName(const std::string &name_) : name(name_) {}
  bool operator()(const NamedValue &v) const { return v.first == name; }
  std::string name;
};

struct EasierTrack {
  bool operator()(const NamedValue &a, const NamedValue &b) const { return a.second < b.second; }
};

void CTerrainDefinitionBase::SetTrackDifficulty(const std::string &track, const float &difficulty) {
  std::vector<NamedValue>::iterator it = std::find_if(tracks.begin(), tracks.end(), HasName(track));
  if (it != tracks.end()) it->second = difficulty;
  else tracks.push_back(NamedValue(track, difficulty));
  std::stable_sort(tracks.begin(), tracks.end(), EasierTrack());
}

CSpecialTerrainDefinition::CSpecialTerrainDefinition(
    int special, int terrain, const std::string &description, int level, int perMap, const std::vector<std::string> &pictures,
    const std::vector<std::string> &completedPictures, const unsigned &item, const int &cashFixed, const int &cashDiff,
    const int &cashLives, const int &bloonstonesFixed, const float &bloonstonesDiff, const int &bloontonium,
    const int &xpFixed, const int &xpDiff, bool replayable, int listOrder)
    : CTerrainDefinitionBase(level, terrain, pictures, item, cashFixed, cashDiff, cashLives, bloonstonesFixed,
                             bloonstonesDiff, bloontonium, xpFixed, xpDiff, replayable),
      listOrder(listOrder), special(special), description(description), perMap(perMap), completedPictures(completedPictures) {}

CSpecialTerrainDefinition::~CSpecialTerrainDefinition() {}

CTerrainDefinition::CTerrainDefinition(int terrain, const std::string &groundName, int level, int minimum, int maximum,
                                       const std::vector<std::string> &pictures, const unsigned &item, const int &cashFixed,
                                       const int &cashDiff, const int &cashLives, const int &bloonstonesFixed,
                                       const float &bloonstonesDiff, const int &bloontonium, const int &xpFixed,
                                       const int &xpDiff)
    : CTerrainDefinitionBase(level, terrain, pictures, item, cashFixed, cashDiff, cashLives, bloonstonesFixed,
                             bloonstonesDiff, bloontonium, xpFixed, xpDiff, true),
      ground(-1), minimum(minimum), maximum(maximum) {
  ground = GroundFromName(groundName);
}

CTerrainDefinition::~CTerrainDefinition() {}

void CTerrainDefinition::SetTowers(const std::vector<std::string> &disallowed_, const std::vector<NamedValue> &favoured_) {
  disallowed = disallowed_;
  favoured = favoured_;
}
