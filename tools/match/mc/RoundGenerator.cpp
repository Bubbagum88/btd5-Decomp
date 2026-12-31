// Parts of CRoundGeneratorV2, the tile round generator. The class name is in the
// binary; member and method names are ours.
// MATCH 0x843c78 _ZN17CRoundGeneratorV2C2Ev
// MATCH 0x843d60 _ZN17CRoundGeneratorV2D2Ev
// MATCH 0x84d814 _ZN17CRoundGeneratorV216GroupLessByBloonE10BloonGroupS0_
// MATCH 0x843f58 _ZNK17CRoundGeneratorV210RoundCountEf
// MATCH 0x843e4c _ZNK17CRoundGeneratorV29PickThemeEfj
// MATCH 0x84d724 _ZNK17CRoundGeneratorV216AffordableBloonsEi
// MATCH 0x84b1a8 _ZNK17CRoundGeneratorV212RoundBudgetsEiff
// MATCH 0x848fc0 _ZN17CRoundGeneratorV214GenerateRoundsE21SMonkeyCityRoundsData10SRoundMods
// NEAR  0x84b2f8 _ZN17CRoundGeneratorV213GenerateRoundEiiRK21SMonkeyCityRoundsDataRK10SRoundModsiPi
// MATCH 0x84d828 _ZN17CRoundGeneratorV211SpreadMOABsERNSt6__ndk16vectorI10BloonGroupNS0_9allocatorIS2_EEEE
// Library templates on our types (addresses found by comparing code).
// MATCH 0x8562ac _ZN4WaveC2ERKS_
// MATCH 0x667ae4 _ZN5boost17recursive_wrapperINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEC2ERKSL_
// MATCH 0x6679a0 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_9copy_intoEPKvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1S_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x66660c _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_9destroyerEPvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1R_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x8578e8 _ZNSt6__ndk127__insertion_sort_incompleteIRPFb10BloonGroupS1_EPS1_EEbT0_S6_T_
// MATCH 0x856b28 _ZNSt6__ndk16__sortIRPFb10BloonGroupS1_EPS1_EEvT0_S6_T_
// MATCH 0x667c50 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorISD_PNS_11__tree_nodeISD_SM_EElEESP_RKT_
// MATCH 0x668098 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEESP_RKT_
// MATCH 0x667f00 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE16__construct_nodeIJRKNS_4pairIKS7_SC_EEEEENS_10unique_ptrINS_11__tree_nodeISD_PvEENS_22__tree_node_destructorINS5_IST_EEEEEEDpOT_
// MATCH 0x667bb0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE30__emplace_hint_unique_key_argsIS7_JRKNS_4pairIKS7_SC_EEEEENS_15__tree_iteratorISD_PNS_11__tree_nodeISD_PvEElEENS_21__tree_const_iteratorISD_SU_lEERKT_DpOT0_
// MATCH 0x668380 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEEEENS_19__map_value_compareIS7_SD_NS_4lessIS7_EELb1EEENS5_ISD_EEE7destroyEPNS_11__tree_nodeISD_PvEE
// MATCH 0x85698c _ZNSt6__ndk16vectorI10BloonGroupNS_9allocatorIS1_EEE24__emplace_back_slow_pathIJRS1_EEEvDpOT_
// MATCH 0x84da5c _ZNSt6__ndk16vectorI10BloonGroupNS_9allocatorIS1_EEE6insertENS_11__wrap_iterIPKS1_EERS6_
// MATCH 0x856508 _ZNSt6__ndk16vectorI4WaveNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x857c98 _ZNSt6__ndk16vectorI4WaveNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x857340 _ZNSt6__ndk17__sort3IRPFb10BloonGroupS1_EPS1_EEjT0_S6_S6_T_
// MATCH 0x85759c _ZNSt6__ndk17__sort5IRPFb10BloonGroupS1_EPS1_EEjT0_S6_S6_S6_S6_T_
// MATCH 0x666828 _ZNK11json_spirit10Value_implINS_10Config_mapINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEE10check_typeENS_10Value_typeE
// MATCH 0x666700 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEEC2ERKSD_
// MATCH 0x6b1b1c _ZN5boost17recursive_wrapperINSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEEEC2ERKSK_
// MATCH 0x737078 _ZN5boost6detail7variant15visitation_implIN4mpl_4int_ILi0EEENS1_20visitation_impl_stepINS_3mpl6l_iterINS7_6l_itemINS3_5long_ILl8EEENS_17recursive_wrapperINSt6__ndk13mapINSD_12basic_stringIcNSD_11char_traitsIcEENSD_9allocatorIcEEEEN11json_spirit10Value_implINSL_10Config_mapISK_EEEENSD_4lessISK_EENSI_INSD_4pairIKSK_SP_EEEEEEEENS9_INSA_ILl7EEENSC_INSD_6vectorISP_NSI_ISP_EEEEEENS9_INSA_ILl6EEESK_NS9_INSA_ILl5EEEbNS9_INSA_ILl4EEElNS9_INSA_ILl3EEEdNS9_INSA_ILl2EEENSL_4NullENS9_INSA_ILl1EEEmNS7_5l_endEEEEEEEEEEEEEEEEEEENS8_IS1A_EEEENS1_14invoke_visitorINS1_11get_visitorIS11_EEEEPvNS_7variantISX_JS12_SK_bldS18_mEE18has_fallback_type_EEENT1_11result_typeEiiRS1U_T2_NS3_5bool_ILb0EEET3_PT_PT0_
// MATCH 0x7370b8 _ZN5boost6detail7variant13forced_returnIPNSt6__ndk16vectorIN11json_spirit10Value_implINS5_10Config_mapINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEEEEENSB_ISF_EEEEEET_v
// MATCH 0x84aea0 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE6insertENS_11__wrap_iterIPKSB_EEOSB_
// MATCH 0x84d63c _ZNSt6__ndk113__vector_baseI5RoundNS_9allocatorIS1_EEED2Ev
// MATCH 0x855a84 _ZNSt6__ndk114__split_bufferIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEERNS7_ISB_EEE9push_backEOSB_
// MATCH 0x855d4c _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE26__swap_out_circular_bufferERNS_14__split_bufferISB_RSC_EEPSB_
// MATCH 0x855e88 _ZNSt6__ndk16vectorI5RoundNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x8561ac _ZNSt6__ndk16vectorI4WaveNS_9allocatorIS1_EEEC2ERKS4_
// MATCH 0x856428 _ZNSt6__ndk114__split_bufferI5RoundRNS_9allocatorIS1_EEED2Ev
// MATCH 0x856710 _ZNSt6__ndk16vectorIN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEE21__push_back_slow_pathISB_EEvOT_
// MATCH 0x843e28 _ZN17CRoundGeneratorV2D0Ev
#include <math.h>
#include <algorithm>
#include <vector>
#include "json_reader.h"
#include "logger.h"
#include "profile.h"
#include "rndm.h"
#include "round_generator.h"
#include "string_helper.h"


CRoundGeneratorV2::CRoundGeneratorV2() : loaded(false), unknown20(0) { random = new CRndm(1); }

CRoundGeneratorV2::~CRoundGeneratorV2() {}

bool CRoundGeneratorV2::GroupLessByBloon(BloonGroup a, BloonGroup b) { return a.bloon < b.bloon; }

int CRoundGeneratorV2::RoundCount(float difficulty) const {
  if (difficulty == 1.f) return 3;
  float rounds = roundsBase + roundsPerDifficulty * difficulty;
  if (rounds > roundsKnee) rounds = roundsKnee + (difficulty - roundsKneeStart) * roundsKneePerDifficulty;
  return __builtin_floorf(rounds);
}

int CRoundGeneratorV2::PickTheme(float difficulty, unsigned random) const {
  float roll = (random % 100) / 100.f;
  float total = 0;
  for (int i = 0; i < 15; ++i) {
    const RoundTheme &t = themes[i];
    if (t.weight > 0 && t.minDifficulty <= difficulty) total += t.weight;
  }
  float pick = roll * total;
  float sum = 0;
  for (int i = 0; i < 15; ++i) {
    const RoundTheme &t = themes[i];
    if (t.weight > 0 && t.minDifficulty <= difficulty) {
      sum += t.weight;
      if (pick < sum) return t.id;
    }
  }
  return 0;
}

// One entry per bloon: its cost, or 0 when it costs more than the budget.
std::vector<int> CRoundGeneratorV2::AffordableBloons(int budget) const {
  std::vector<int> out;
  for (int i = 0; i < 17; ++i) {
    if (theme.bloonCost[i] > budget)
      out.push_back(0);
    else
      out.push_back(theme.bloonCost[i]);
  }
  return out;
}

std::vector<int> CRoundGeneratorV2::RoundBudgets(int rounds, float difficulty, float scale) const {
  std::vector<int> out;
  out.push_back(0);
  int budget = budgetBase + budgetPerDifficulty * difficulty;
  float step = budgetStep + difficulty;
  float growth = budgetGrowth + budgetGrowthPerDifficulty * difficulty;
  for (int i = 0; i < rounds; ++i) {
    if (i == rounds - 200) {
      growth *= lateGrowthScale;
      step *= lateStepScale;
    }
    out.push_back((int)(budget * scale));
    budget = budget + step;
    step += growth;
  }
  return out;
}

static int BloonForFlag(int flag) {
  switch (flag) {
    case 0x2: return kRed;
    case 0x4: return kBlue;
    case 0x8: return kGreen;
    case 0x10: return kYellow;
    case 0x20: return kPink;
    case 0x40: return kBlack;
    case 0x80: return kWhite;
    case 0x100: return kZebra;
    case 0x200: return kLead;
    case 0x400: return kRainbow;
    case 0x800: return kCeramic;
    case 0x1000: return kMOAB;
    case 0x2000: return kBFB;
    case 0x4000: return kZOMG;
    case 0x8000: return kDDT;
  }
  return kRed;
}

static std::string BloonName(int bloon) {
  switch (bloon) {
    case kRed: return "Red";
    case kBlue: return "Blue";
    case kGreen: return "Green";
    case kYellow: return "Yellow";
    case kPink: return "Pink";
    case kBlack: return "Black";
    case kWhite: return "White";
    case kZebra: return "Zebra";
    case kLead: return "Lead";
    case kRainbow: return "Rainbow";
    case kCeramic: return "Ceramic";
    case kMOAB: return "MOAB";
    case kBFB: return "BFB";
    case kZOMG: return "ZOMG";
    case kDDT: return "DDT";
  }
  return "INVALID";
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))

Round CRoundGeneratorV2::GenerateRound(int budget, int round, const SMonkeyCityRoundsData &data, const SRoundMods &mods,
                                       int total, int *firstZOMG) {
  int difficulty = data.difficulty;
  int maxBloon = BloonForFlag(data.maxBloon);
  switch (theme.id) {
    case 5:
      if ((float)round / total <= 0.25f) budget = budget * 0.5f;
      break;
    case 10:
      budget = budget * 1.05;
      break;
  }
  int lastRound = RoundCount(difficulty);
  bool boost = EasyBoost(difficulty, round) > 0 && difficulty < 20;
  std::vector<BloonGroup> groups;
  int remaining = budget;
  if (boost)
    remaining += 2 * (round * (MAX(EasyBoost(difficulty, round), 0) * MIN(theme.easyMaxDifficulty, difficulty)));
  int firstMOAB = std::max(theme.minMOABRound - (int)ceilf((difficulty - theme.minMOABRound) / 3.f), 0);
  std::vector<int> costs = AffordableBloons(budget / 10.f);
  if (boost)
    for (int i = 0; i < floor(sqrt((double)difficulty)); ++i) costs[costs.size() - 1 - i] = 0;

  bool sawMOAB = false, sawBFB = false, sawZOMG = false, sawDDT = false;
  while (remaining > 0) {
    int groupBudget = std::max((int)(remaining * 0.25f), round * 5 + 5);
    double roll = random->Unit();
    bool early = false, delay = false, camo = false, regen = false;
    int type, count;
    Spacing spacing = kNormal;
    float factor = 1;
    if (roll <= theme.groupProbability[kSingle]) {
      type = kSingle;
      count = 1;
    } else {
      if (roll <= theme.groupProbability[kSmall]) type = kSmall;
      else if (roll <= theme.groupProbability[kLarge]) type = kLarge;
      else if (roll <= theme.groupProbability[kXLarge]) type = kXLarge;
      else type = kSmall;
      switch (type) {
        case kSmall: count = (int)(random->Unit() * theme.smallRandom) + theme.smallMin; break;
        case kLarge: count = (int)(random->Unit() * theme.largeRandom) + theme.largeMin; break;
        case kXLarge: count = (int)(random->Unit() * theme.xlargeRandom) + theme.xlargeMin; break;
      }
      if (difficulty > theme.easyThreshold) {
        spacing = PickSpacing();
        if (spacing == kUltraClose && round < 3) spacing = kNormal;
        factor = theme.spacingFactor[spacing];
      }
    }
    if (random->Unit() < theme.earlyProbability) {
      early = true;
      factor *= theme.earlyCost;
    }
    if (random->Unit() < theme.delayProbability) {
      delay = true;
      factor *= theme.delayCost;
    }
    if (random->Unit() < theme.camoProbability && round >= theme.minCamoRound && difficulty >= theme.camoDifficulty) {
      camo = true;
      factor *= theme.camoCost;
    }
    if (random->Unit() < theme.regenProbability && round >= theme.minRegenRound && difficulty >= theme.regenDifficulty) {
      regen = true;
      factor *= theme.regenCost;
    }
    float weight = count * factor;
    if (round < firstMOAB)
      for (size_t i = kMOAB; i < costs.size(); ++i) costs[i] = 0;

    // The strongest bloon that fits and wins its roll.
    int bloon = kRed;
    int i = costs.size();
    while (--i >= 0) {
      if (costs[i] == 0) continue;
      if (i >= kMOAB) {
        factor = theme.spacingFactor[spacing];
        if (type == kSmall) count = 1;
        if (type == kLarge) count = 2;
        if (type == kXLarge) count = 3;
        weight = count * factor;
      }
      int cost = weight * theme.bloonValue[i];
      if (cost >= groupBudget) continue;
      if (random->Unit() < theme.bloonChance[i]) {
        if (random->Unit() < theme.lowerBloonChance) i = std::max(i - 1, 0);
        if (cost < theme.bloonValue[i] + groupBudget) count += (groupBudget - cost) / theme.bloonValue[i];
        bloon = i;
        if (early && i < kCeramic) bloon += 1;
        if (theme.id == 3 && (bloon == kYellow || bloon == kPink) && (int)spacing > kClose) spacing = kClose;
        regen = regen && i < kMOAB;
        camo = camo && i < kMOAB;
        break;
      }
    }

    if (groups.size() == 0 && theme.id == 2) {
      count += 2;
      regen = true;
      spacing = kClose;
    } else if (theme.id == 4) {
      double r = random->Unit();
      if (maxBloon >= kCeramic && groupBudget > theme.bloonValue[kCeramic] && bloon < kCeramic && r < 0.5) {
        count = roundf(groupBudget / (factor * theme.bloonValue[kCeramic]));
        bloon = kCeramic;
      } else if (maxBloon >= kLead && groupBudget > theme.bloonValue[kLead] && bloon < kLead && r < 0.5) {
        count = roundf(groupBudget / (factor * theme.bloonValue[kLead]));
        bloon = kLead;
      }
    }
    switch (theme.id) {
      case 6:
        if ((int)(total * 0.33f) == round || (int)(total * 0.66f) == round) camo = true;
        break;
      case 8:
        if (bloon == kRed && camo) {
          count /= 2;
          ++bloon;
        }
        regen = camo;
        break;
    }
    if (bloon > maxBloon && maxBloon < kZOMG) bloon = maxBloon;
    if (bloon > kCeramic) spacing = (Spacing)std::max((int)spacing, (int)kClose);
    switch (bloon) {
      case kMOAB: if (!systems->profile->seenMOAB) sawMOAB = true; break;
      case kBFB: if (!systems->profile->seenBFB) sawBFB = true; break;
      case kZOMG: if (!systems->profile->seenZOMG) sawZOMG = true; break;
      case kDDT: if (!systems->profile->seenDDT) sawDDT = true; break;
    }
    if (bloon == kRed && regen) {
      count /= 2;
      bloon = kBlue;
    }
    if (bloon == kRed && count > groupBudget) count = groupBudget;
    bool easyDelay = difficulty <= theme.easyThreshold && bloon > kRed;
    if (!data.contested && groups.size() == 0 && round == lastRound && bloon != maxBloon) {
      count = ceilf(groupBudget / theme.bloonValue[maxBloon]);
      if (count == 0) count = 1;
      bloon = maxBloon;
    }
    delay = easyDelay || delay;
    if (bloon == kMOABCluster) {
      count *= 9;
      spacing = (Spacing)std::min((int)spacing, (int)kUltraClose);
      bloon = kMOAB;
    } else if (bloon == kBFBCluster) {
      count *= 3;
      spacing = (Spacing)std::min((int)spacing, (int)kSuperClose);
      bloon = kBFB;
    } else if (*firstZOMG == 0 && bloon == kZOMG) {
      *firstZOMG = round;
    }
    BloonGroup group = {bloon, count, spacing, camo, regen, early, delay, groupBudget};
    groups.emplace_back(group);
    remaining -= groupBudget;
  }

  std::reverse(groups.begin(), groups.end());
  if (theme.orderByRank || difficulty <= theme.easyThreshold) {
    std::sort(groups.begin(), groups.end(), GroupLessByBloon);
  } else {
    if (groups.size() != 1) {
      float chance = theme.jumbleChance;
      if (groups.size() > 1)
        for (size_t i = 0; i < groups.size() - 1; i += 2)
          if (random->Unit() < chance && i != groups.size() - 2) std::swap(groups[i], groups[i + 1]);
    }
    SpreadMOABs(groups);
  }
  if (sawMOAB) systems->profile->seenMOAB = true;
  if (sawBFB) systems->profile->seenBFB = true;
  if (sawZOMG) systems->profile->seenZOMG = true;
  if (sawDDT) systems->profile->seenDDT = true;

  std::vector<Wave> waves;
  float time = 0;
  for (size_t i = 0; i < groups.size(); ++i) {
    Wave wave;
    wave.bloon = BloonName(groups[i].bloon);
    wave.camo = mods.camo != 0 && (groups[i].camo || mods.camo == 2);
    wave.regen = mods.regen != 0 && (groups[i].regen || mods.regen == 2);
    wave.count = groups[i].count;
    time += groups[i].delay ? 1.5f : 0.f;
    wave.start = time;
    float duration = groups[i].count * theme.spacingValue[groups[i].spacing];
    wave.duration = duration;
    std::string spacing;
    switch (groups[i].spacing) {
      case kUltraClose: spacing = "UltraClose"; break;
      case kSuperClose: spacing = "SuperClose"; break;
      case kClose: spacing = "Close"; break;
      case kNormal: spacing = "Normal"; break;
      case kLoose: spacing = "Loose"; break;
    }
    wave.spacing = spacing;
    waves.push_back(wave);
    time += duration;
  }

  if (mods.customWaves != "[]") {
    json_spirit::mValue value;
    json_spirit::read_string(mods.customWaves, value);
    json_spirit::mArray rounds = value.get_array();
    JSON_PropertyReader reader;
    for (size_t i = 0; i < rounds.size(); ++i) {
      reader.SetArray(rounds);
      json_spirit::mObject custom;
      reader.ReadElement(custom, i);
      reader.SetObject(custom);
      int number;
      reader.Read(number, "Round");
      if (number == round || (round == total - 1 && number == -1)) {
        json_spirit::mObject waveObject;
        reader.Read(waveObject, "Wave");
        reader.SetObject(waveObject);
        bool overwrite = false;
        reader.TryRead(overwrite, "OverwriteWave");
        if (overwrite) waves.clear();
        Wave wave;
        reader.Read(wave.bloon, "Bloon");
        reader.Read(wave.camo, "IsCamo");
        reader.Read(wave.regen, "IsRegen");
        reader.Read(wave.count, "Count");
        reader.Read(wave.start, "StartTime");
        reader.Read(wave.duration, "Duration");
        waves.push_back(wave);
      }
    }
  }

  Round out;
  out.name = StringHelper::Format("Round %i", round);
  out.waves = waves;
  return out;
}

// The rounds of a tile as {"Rounds": [{"Hint": name, "Waves": [...]}]}.
json_spirit::mObject CRoundGeneratorV2::GenerateRounds(SMonkeyCityRoundsData data, SRoundMods mods) {
  int rounds = mods.numberOfRounds;
  if (rounds == 0) rounds = RoundCount(data.difficulty);
  if (data.contested || data.longGame) rounds += 200;
  int firstZOMG = 0;

  try {
    if (mods.customRounds != "[]") {
      json_spirit::mValue value;
      json_spirit::read_string(mods.customRounds, value);
      json_spirit::mArray custom = value.get_array();
      json_spirit::mObject first;
      first["Hint"] = "Round 0";
      json_spirit::mArray waves;
      first["Waves"] = waves;
      custom.insert(custom.begin(), first);
      json_spirit::mObject out;
      out["Rounds"] = custom;
      return out;
    }

    random->Seed(data.seed);
    theme = themes[data.theme];
    int end = rounds + 1 + mods.startingRound;
    std::vector<int> budgets = RoundBudgets(end, data.difficulty, mods.budgetMultiplier);
    std::vector<Round> made;
    for (int i = mods.startingRound; i < end; ++i) {
      Round round = GenerateRound(budgets[i], i, data, mods, end, &firstZOMG);
      if (i == 0 || i == end - 1 || i % 2 != 0 || (!data.skipEven && !data.skipEven2)) made.push_back(round);
    }
    if (theme.id == kZOMGZurprise && firstZOMG > 0) {
      Round &round = made[firstZOMG - 1];
      Wave wave;
      wave.bloon = "ZOMG";
      wave.count = 1;
      wave.camo = false;
      wave.regen = false;
      wave.start = round.waves[round.waves.size() - 1].start + round.waves[round.waves.size() - 1].duration;
      wave.duration = 0;
      round.waves.push_back(wave);
    }

    json_spirit::mArray list;
    for (size_t i = 0; i < made.size(); ++i) {
      json_spirit::mArray waves;
      for (size_t j = 0; j < made[i].waves.size(); ++j) {
        const Wave &wave = made[i].waves[j];
        json_spirit::mObject object;
        object["Bloon"] = wave.bloon;
        object["IsCamo"] = wave.camo;
        object["IsRegen"] = wave.regen;
        object["Count"] = wave.count;
        object["StartTime"] = wave.start;
        object["Duration"] = wave.duration;
        waves.push_back(object);
        std::string text = json_spirit::write_string(object);
      }
      json_spirit::mObject object;
      object["Hint"] = made[i].name;
      object["Waves"] = waves;
      list.push_back(object);
    }
    json_spirit::mObject out;
    out["Rounds"] = list;
    return out;
  } catch (std::exception &e) {
    Logger::Get().Log("Game/Objects/Rounds/RoundGeneratorV2.cpp", __PRETTY_FUNCTION__, 711, e.what());
    return json_spirit::mObject();
  }
}

// Moves the MOAB class groups apart, evenly over the round.
void CRoundGeneratorV2::SpreadMOABs(std::vector<BloonGroup> &groups) {
  size_t n = groups.size();
  if (n < 2) return;
  std::vector<size_t> moabs;
  for (size_t i = 1; i < groups.size() - 1; ++i)
    if (groups[i].bloon >= 11) moabs.push_back(i);
  for (size_t i = 0; i < moabs.size(); ++i) {
    BloonGroup group = groups[moabs[i]];
    groups.erase(groups.begin() + moabs[i]);
    size_t to = n * (i + 1) / (moabs.size() + 1);
    groups.insert(groups.begin() + to, group);
  }
}
