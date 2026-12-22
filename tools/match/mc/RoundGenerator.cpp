// Parts of CRoundGeneratorV2, the tile round generator. The class name is in the
// binary; member and method names are ours.
// MATCH 0x84d814 _ZN17CRoundGeneratorV216GroupLessByBloonERK10BloonGroupS2_
// MATCH 0x843f58 _ZNK17CRoundGeneratorV210RoundCountEf
// NEAR 0x843e4c _ZNK17CRoundGeneratorV29PickThemeEfj
// MATCH 0x84d724 _ZNK17CRoundGeneratorV216AffordableBloonsEi
// MATCH 0x84b1a8 _ZNK17CRoundGeneratorV212RoundBudgetsEiff
#include <vector>
#include "mc_min.h"

struct BloonGroup {
  int bloon;
};

struct RoundTheme {
  int id;
  char pad4[0x1c];
  float weight;           // +0x20
  float minDifficulty;    // +0x24
  char pad28[0x200];
};

struct RoundThemes {
  RoundTheme theme[15];
};

class CRoundGeneratorV2 {
public:
  static bool GroupLessByBloon(const BloonGroup &a, const BloonGroup &b);
  int RoundCount(float difficulty) const;
  int PickTheme(float difficulty, unsigned random) const;
  std::vector<int> AffordableBloons(int budget) const;
  std::vector<int> RoundBudgets(int rounds, float difficulty, float scale) const;

  char pad0[0x28];
  RoundThemes *themes;       // +0x28
  char pad30[0x7c];
  int bloonCost[17];         // +0xac
  char padf0[0x178];
  float roundsBase, roundsPerDifficulty;                      // +0x268
  float roundsKnee, roundsKneeStart, roundsKneePerDifficulty; // +0x270
  float budgetBase, budgetPerDifficulty, budgetStep;          // +0x27c
  float budgetGrowthPerDifficulty, budgetGrowth;              // +0x288
  float lateGrowthScale, lateStepScale;                       // +0x290
};

bool CRoundGeneratorV2::GroupLessByBloon(const BloonGroup &a, const BloonGroup &b) { return a.bloon < b.bloon; }

int CRoundGeneratorV2::RoundCount(float difficulty) const {
  if (difficulty == 1.f) return 3;
  float rounds = roundsBase + roundsPerDifficulty * difficulty;
  if (rounds > roundsKnee) rounds = roundsKnee + (difficulty - roundsKneeStart) * roundsKneePerDifficulty;
  return __builtin_floorf(rounds);
}

// The original converts roll to float before the first loop, this one after it.
int CRoundGeneratorV2::PickTheme(float difficulty, unsigned random) const {
  float roll = random % 100;
  float total = 0;
  for (int i = 0; i < 15; ++i) {
    const RoundTheme &t = themes->theme[i];
    if (t.weight > 0 && t.minDifficulty <= difficulty) total += t.weight;
  }
  float pick = roll / 100.f * total;
  float sum = 0;
  for (int i = 0; i < 15; ++i) {
    const RoundTheme &t = themes->theme[i];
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
    if (bloonCost[i] > budget)
      out.push_back(0);
    else
      out.push_back(bloonCost[i]);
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
