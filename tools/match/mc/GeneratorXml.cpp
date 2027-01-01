// Reads the round generator's data file. CRoundGeneratorV2 and ParseGeneratorXML are in the binary, other
// names are ours.
// NEAR  0x8443fc _ZN17CRoundGeneratorV217ParseGeneratorXMLERN5ticpp8DocumentE
// MATCH 0x84806c _ZN17CRoundGeneratorV215BloonFromStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x848898 _ZN17CRoundGeneratorV219GroupTypeFromStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x848984 _ZN17CRoundGeneratorV217SpacingFromStringENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x846f30 _ZNK5ticpp7Element7GetTextIfEEvPT_b
// MATCH 0x8483b4 _ZNK5ticpp7Element7GetTextIiEEvPT_b
// MATCH 0x848aa8 _ZNK5ticpp7Element7GetTextINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEvPT_b
// MATCH 0x847414 _ZNK5ticpp7Element12GetAttributeINSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEEEvRKS8_PT_b
// MATCH 0x847a50 _ZNK5ticpp7Element12GetAttributeIfEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_b
// MATCH 0x84ec5c _ZNK5ticpp4Base10FromStringIfEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_
// MATCH 0x84f72c _ZNK5ticpp4Base10FromStringIiEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_
// MATCH 0x84e4e0 _ZNK5ticpp4Base24BuildDetailedErrorStringEv
// MATCH 0x84f4d8 _ZNSt6__ndk16vectorI10RoundThemeNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x8441d8 _ZN17CRoundGeneratorV221LoadLocalGeneratorXMLENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE11CFilePolicy
// MATCH 0x84fdc0 _ZNSt6__ndk16vectorI14ContestedLevelNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x84ff24 _ZNSt6__ndk16__sortIRPFb10RoundThemeS1_EPS1_EEvT0_S6_T_
// MATCH 0x854804 _ZNSt6__ndk118__insertion_sort_3IRPFb10RoundThemeS1_EPS1_EEvT0_S6_T_
// MATCH 0x854f38 _ZNSt6__ndk127__insertion_sort_incompleteIRPFb10RoundThemeS1_EPS1_EEbT0_S6_T_
// MATCH 0x85234c _ZNSt6__ndk17__sort3IRPFb10RoundThemeS1_EPS1_EEjT0_S6_S6_T_
// MATCH 0x8532b8 _ZNSt6__ndk17__sort4IRPFb10RoundThemeS1_EPS1_EEjT0_S6_S6_S6_T_
// MATCH 0x853bd8 _ZNSt6__ndk17__sort5IRPFb10RoundThemeS1_EPS1_EEjT0_S6_S6_S6_S6_T_
// MATCH 0x848fac _ZL9ThemeLess10RoundThemeS_
// MATCH 0x669028 _ZNSt6__ndk113basic_istreamIcNS_11char_traitsIcEEErsERf
// MATCH 0x669128 _ZNSt6__ndk113basic_istreamIcNS_11char_traitsIcEEE6sentryC2ERS3_b
// MATCH 0x66b128 _ZNSt6__ndk113basic_istreamIcNS_11char_traitsIcEEErsERi
// MATCH 0x672968 _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_out_of_rangeEv
// MATCH 0x846e54 _ZN5ticpp7NodeImpI13TiXmlDocumentED2Ev
// MATCH 0x84dfd4 _ZN5ticpp7NodeImpI13TiXmlDocumentED0Ev
// MATCH 0x84e010 _ZNK5ticpp4Node14GetBasePointerEv
// MATCH 0x84e484 _ZNK5ticpp7NodeImpI13TiXmlDocumentE15GetTiXmlPointerEv
// MATCH 0x84e4a8 _ZN5ticpp7NodeImpI13TiXmlDocumentEaSERKS2_
// MATCH 0x84e7cc _ZNK5ticpp4Base15ValidatePointerEv
// MATCH 0x84e01c _ZNK5ticpp4Node12IterateFirstERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPPNS_9AttributeE
// SYM 0x14fa898 g_themeNames
#include <algorithm>
#include <ticpp.h>
#include "file_system.h"
#include "logger.h"
#include "round_generator.h"
#include "string_helper.h"

extern const char *const g_themeNames[15];

Bloon CRoundGeneratorV2::BloonFromString(std::string name) {
  if (name == "Red") return (Bloon)0;
  if (name == "Blue") return (Bloon)1;
  if (name == "Green") return (Bloon)2;
  if (name == "Yellow") return (Bloon)3;
  if (name == "Pink") return (Bloon)4;
  if (name == "Black") return (Bloon)5;
  if (name == "White") return (Bloon)6;
  if (name == "Zebra") return (Bloon)7;
  if (name == "Lead") return (Bloon)8;
  if (name == "Rainbow") return (Bloon)9;
  if (name == "Ceramic") return (Bloon)10;
  if (name == "MOAB") return (Bloon)11;
  if (name == "BFB") return (Bloon)12;
  if (name == "ZOMG") return (Bloon)13;
  if (name == "DDT") return (Bloon)14;
  if (name == "MOABCluster") return (Bloon)15;
  if (name == "BFBCluster") return (Bloon)16;
  return (Bloon)17;
}

GroupType CRoundGeneratorV2::GroupTypeFromString(std::string name) {
  if (name == "Single") return (GroupType)0;
  if (name == "Small") return (GroupType)1;
  if (name == "Large") return (GroupType)2;
  if (name == "XLarge") return (GroupType)3;
  return (GroupType)4;
}

Spacing CRoundGeneratorV2::SpacingFromString(std::string name) {
  if (name == "Normal") return (Spacing)3;
  if (name == "Close") return (Spacing)2;
  if (name == "SuperClose") return (Spacing)1;
  if (name == "UltraClose") return (Spacing)0;
  if (name == "Loose") return (Spacing)4;
  return (Spacing)5;
}

int BloonResearchFromString(const std::string &name);  // 0x77c17c

static RoundThemeId ThemeFromString(const std::string &name) {
  size_t size = name.size();
  const char *data = name.data();
  if (size == std::string::npos || size == 0) return (RoundThemeId)16;
  for (size_t i = 0; i < 15; ++i)
    if (strlen(g_themeNames[i]) == size && memcmp(data, g_themeNames[i], size) == 0) return (RoundThemeId)i;
  return (RoundThemeId)16;
}

static bool ThemeLess(RoundTheme a, RoundTheme b) { return a.id < b.id; }

// NEAR: two instructions are swapped, where the comparator's address is stored for std::sort.
// The values of the theme Standard go to all themes, the ones that follow change their own.
bool CRoundGeneratorV2::ParseGeneratorXML(ticpp::Document &document) {
  try {
    ticpp::Element *root = document.FirstChildElement("RoundGenerator");
    ticpp::Element *rounds = root->FirstChildElement("RoundsCalculator");
    rounds->FirstChildElement("RoundsBaseValue")->GetText(&roundsBase, true);
    rounds->FirstChildElement("RoundsIncrease")->GetText(&roundsPerDifficulty, true);
    rounds->FirstChildElement("RoundsCap")->GetText(&roundsKnee, true);
    rounds->FirstChildElement("RoundsCapReduction")->GetText(&roundsKneeStart, true);
    rounds->FirstChildElement("RoundsCapModifier")->GetText(&roundsKneePerDifficulty, true);
    rounds->FirstChildElement("RoundBudgetBaseValue")->GetText(&budgetBase, true);
    rounds->FirstChildElement("RoundBudgetBaseMultiplier")->GetText(&budgetPerDifficulty, true);
    rounds->FirstChildElement("RoundBudgetIncrement")->GetText(&budgetStep, true);
    rounds->FirstChildElement("RoundBudgetBaseGrowth")->GetText(&budgetGrowth, true);
    rounds->FirstChildElement("RoundBudgetGrowthMultiplier")->GetText(&budgetGrowthPerDifficulty, true);

    for (int i = 0; i < 15; ++i) themes.push_back(RoundTheme());

    ticpp::Element *e = root->FirstChildElement("Themes")->FirstChildElement("Theme");
    while (e) {
      int from = 0, to = 15;
      std::string name = e->GetAttribute("name");
      int id = ThemeFromString(name);
      if (id != 0) {
        to = id < 15 ? id + 1 : 15;
        from = id < 15 ? id : 15;
      }
      for (int i = from; i < to; ++i) {
        RoundTheme &t = themes[i];
        t.id = i;
        e->GetAttribute("name", &t.name, false);
        e->GetAttribute("weight", &t.weight, false);
        if (e->FirstChildElement("BloonChances", false)) {
          ticpp::Element *c = e->FirstChildElement("BloonChances")->FirstChildElement("BloonChance");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.bloonChance[BloonFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("BloonFillRBEs", false)) {
          ticpp::Element *c = e->FirstChildElement("BloonFillRBEs")->FirstChildElement("BloonFillRBE");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.bloonCost[BloonFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("BloonRBEs", false)) {
          ticpp::Element *c = e->FirstChildElement("BloonRBEs")->FirstChildElement("BloonRBE");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.bloonValue[BloonFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("GroupingProbabilities", false)) {
          ticpp::Element *c = e->FirstChildElement("GroupingProbabilities")->FirstChildElement("GroupingProbability");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.groupProbability[GroupTypeFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("SmallGroupMin", false)) e->FirstChildElement("SmallGroupMin", false)->GetText(&t.smallMin, false);
        if (e->FirstChildElement("SmallGroupRandom", false)) e->FirstChildElement("SmallGroupRandom", false)->GetText(&t.smallRandom, false);
        if (e->FirstChildElement("LargeGroupMin", false)) e->FirstChildElement("LargeGroupMin", false)->GetText(&t.largeMin, false);
        if (e->FirstChildElement("LargeGroupRandom", false)) e->FirstChildElement("LargeGroupRandom", false)->GetText(&t.largeRandom, false);
        if (e->FirstChildElement("XLargeGroupMin", false)) e->FirstChildElement("XLargeGroupMin", false)->GetText(&t.xlargeMin, false);
        if (e->FirstChildElement("XLargeGroupRandom", false)) e->FirstChildElement("XLargeGroupRandom", false)->GetText(&t.xlargeRandom, false);
        if (e->FirstChildElement("LowerBloonChance", false)) e->FirstChildElement("LowerBloonChance", false)->GetText(&t.lowerBloonChance, false);
        if (e->FirstChildElement("SpacingRBEFactors", false)) {
          ticpp::Element *c = e->FirstChildElement("SpacingRBEFactors")->FirstChildElement("SpacingRBEFactor");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.spacingFactor[SpacingFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("SpacingValues", false)) {
          ticpp::Element *c = e->FirstChildElement("SpacingValues")->FirstChildElement("SpacingValue");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.spacingValue[SpacingFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("SpacingProbabilities", false)) {
          ticpp::Element *c = e->FirstChildElement("SpacingProbabilities")->FirstChildElement("SpacingProbability");
          while (c) {
            std::string type = c->GetAttribute("type");
            c->GetText(&t.spacingProbability[SpacingFromString(type)], true);
            c = c->NextSiblingElement(false);
          }
        }
        if (e->FirstChildElement("CamoCost", false)) e->FirstChildElement("CamoCost", false)->GetText(&t.camoCost, false);
        if (e->FirstChildElement("RegenCost", false)) e->FirstChildElement("RegenCost", false)->GetText(&t.regenCost, false);
        if (e->FirstChildElement("EarlyCost", false)) e->FirstChildElement("EarlyCost", false)->GetText(&t.earlyCost, false);
        if (e->FirstChildElement("DelayCost", false)) e->FirstChildElement("DelayCost", false)->GetText(&t.delayCost, false);
        if (e->FirstChildElement("CamoProbability", false)) e->FirstChildElement("CamoProbability", false)->GetText(&t.camoProbability, false);
        if (e->FirstChildElement("RegenProbability", false)) e->FirstChildElement("RegenProbability", false)->GetText(&t.regenProbability, false);
        if (e->FirstChildElement("EarlyProbability", false)) e->FirstChildElement("EarlyProbability", false)->GetText(&t.earlyProbability, false);
        if (e->FirstChildElement("DelayProbability", false)) e->FirstChildElement("DelayProbability", false)->GetText(&t.delayProbability, false);
        if (e->FirstChildElement("DelayLength", false)) e->FirstChildElement("DelayLength", false)->GetText(&t.delayLength, false);
        if (e->FirstChildElement("DifficultyRequiredBeforeCamo", false)) e->FirstChildElement("DifficultyRequiredBeforeCamo", false)->GetText(&t.camoDifficulty, false);
        if (e->FirstChildElement("DifficultyRequiredBeforeRegen", false)) e->FirstChildElement("DifficultyRequiredBeforeRegen", false)->GetText(&t.regenDifficulty, false);
        if (e->FirstChildElement("MinCamoRound", false)) e->FirstChildElement("MinCamoRound", false)->GetText(&t.minCamoRound, false);
        if (e->FirstChildElement("MinRegenRound", false)) e->FirstChildElement("MinRegenRound", false)->GetText(&t.minRegenRound, false);
        if (e->FirstChildElement("JumbleChance", false)) e->FirstChildElement("JumbleChance", false)->GetText(&t.jumbleChance, false);
        if (e->FirstChildElement("OrderByRank", false)) {
          std::string text;
          e->FirstChildElement("OrderByRank")->GetText(&text, true);
          t.orderByRank = text == "TRUE";
        }
        if (e->FirstChildElement("EasyDifficultyThreshold", false)) e->FirstChildElement("EasyDifficultyThreshold", false)->GetText(&t.easyThreshold, false);
        if (e->FirstChildElement("EasyRBEMaxDifficulty", false)) e->FirstChildElement("EasyRBEMaxDifficulty", false)->GetText(&t.easyMaxDifficulty, false);
        if (e->FirstChildElement("MinMOABRoundDefault", false)) e->FirstChildElement("MinMOABRoundDefault", false)->GetText(&t.minMOABRound, false);
        if (e->FirstChildElement("IsMVM", false)) {
          std::string text;
          e->FirstChildElement("IsMVM")->GetText(&text, true);
          t.isMVM = text == "TRUE";
        }
        if (e->FirstChildElement("IsMVB", false)) {
          std::string text;
          e->FirstChildElement("IsMVB")->GetText(&text, true);
          t.isMVB = text == "TRUE";
        }
        if (e->FirstChildElement("RequiredResearchLevel", false)) {
          std::string text;
          e->FirstChildElement("RequiredResearchLevel")->GetText(&text, true);
          t.requiredResearch = BloonResearchFromString(text);
        }
        if (e->FirstChildElement("MinimumTileDifficulty", false)) e->FirstChildElement("MinimumTileDifficulty")->GetText(&t.minDifficulty, true);
        if (e->FirstChildElement("CashPerPop", false)) {
          for (int k = 0; k < 5; ++k) {
            std::string tier = StringHelper::Format("Tier%i", k + 1);
            ticpp::Element *c = e->FirstChildElement("CashPerPop")->FirstChildElement(tier, false);
            if (c) {
              ticpp::Element *m0 = c->FirstChildElement("NormalMultiplier", false);
              if (m0) {
                ticpp::Element *s = m0->FirstChildElement("StartsAt", false);
                if (s) s->GetText(&t.cash[k][0].startsAt, false);
                s = m0->FirstChildElement("Multiplier", false);
                if (s) s->GetText(&t.cash[k][0].multiplier, false);
              }
              ticpp::Element *m1 = c->FirstChildElement("HardcoreMultiplier", false);
              if (m1) {
                ticpp::Element *s = m1->FirstChildElement("StartsAt", false);
                if (s) s->GetText(&t.cash[k][1].startsAt, false);
                s = m1->FirstChildElement("Multiplier", false);
                if (s) s->GetText(&t.cash[k][1].multiplier, false);
              }
              ticpp::Element *m2 = c->FirstChildElement("BloonBeaconMultiplier", false);
              if (m2) {
                ticpp::Element *s = m2->FirstChildElement("StartsAt", false);
                if (s) s->GetText(&t.cash[k][2].startsAt, false);
                s = m2->FirstChildElement("Multiplier", false);
                if (s) s->GetText(&t.cash[k][2].multiplier, false);
              }
            }
          }
        }
      }
      e = e->NextSiblingElement(false);
    }

    ticpp::Element *contested = root->FirstChildElement("ContestedTerritories");
    contested->FirstChildElement("ContestDifficultyCurve")->GetText(&lateGrowthScale, true);
    contested->FirstChildElement("ContestDifficultySteepness")->GetText(&lateStepScale, true);
    contested->FirstChildElement("RoundOfDifficultyIncrease")->GetText(&contestedStep, true);
    contested->FirstChildElement("MOABHealthIncreasePerRoundPercent")->GetText(&contestedMOABHealth, true);
    contested->FirstChildElement("SpeedIncreasePerRoundPercent")->GetText(&contestedSpeed, true);
    contested->FirstChildElement("CeramicHealthAfterDifficultyIncrease")->GetText(&contestedCeramicHealth, true);
    ticpp::Element *c = contested->FirstChildElement("Tier");
    while (c) {
      ContestedLevel l = {0, 0};
      c->FirstChildElement("MinCityLevel")->GetText(&l.minCityLevel, false);
      c->FirstChildElement("Difficulty")->GetText(&l.difficulty, false);
      contestedLevels.push_back(l);
      c = c->NextSiblingElement(false);
    }
    std::sort(themes.begin(), themes.end(), ThemeLess);
    loaded = true;
    return true;
  } catch (ticpp::Exception &e) {
    Logger::Get().Log("Game/Objects/Rounds/RoundGeneratorV2.cpp", __PRETTY_FUNCTION__, 537, "%s\n",
                      e.m_details.c_str());
    return false;
  }
}

void CRoundGeneratorV2::LoadLocalGeneratorXML(std::string path, CFilePolicy policy) {
  std::string text;
  IFile *file = systems->files->OpenFile(path, policy, 1);
  if (!file) {
    Logger::Get().Log("Game/Objects/Rounds/RoundGeneratorV2.cpp", __PRETTY_FUNCTION__, 162,
                      "RoundGenerator: Couldn't load local XML file (%s)", path.c_str());
    return;
  }
  file->ReadAll(text);
  delete file;
  if (!text.empty()) {
    ticpp::Document document;
    try {
      document.Parse(text, true, TIXML_ENCODING_UTF8);
      if (ParseGeneratorXML(document)) return;
    } catch (ticpp::Exception &e) {
      Logger::Get().Log("Game/Objects/Rounds/RoundGeneratorV2.cpp", __PRETTY_FUNCTION__, 180, "%s\n",
                        e.m_details.c_str());
    }
  } else {
    Logger::Get().Log("Game/Objects/Rounds/RoundGeneratorV2.cpp", __PRETTY_FUNCTION__, 186,
                      "RoundGenerator: XML exists, but is unreadable (%s)", path.c_str());
  }
}
