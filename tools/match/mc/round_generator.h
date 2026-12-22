// CRoundGeneratorV2, the tile round generator. Class names are in the binary, the rest is ours.
#pragma once
#include <math.h>
#include <string>
#include <vector>
#include "json_reader.h"
#include "profile.h"
#include "rndm.h"

namespace ticpp { class Document; }
class CFilePolicy;

enum Bloon {
  kRed, kBlue, kGreen, kYellow, kPink, kBlack, kWhite, kZebra, kLead, kRainbow, kCeramic,
  kMOAB, kBFB, kZOMG, kDDT, kMOABCluster, kBFBCluster
};
enum Spacing { kUltraClose, kSuperClose, kClose, kNormal, kLoose };
enum GroupType { kSingle, kSmall, kLarge, kXLarge };

enum RoundThemeId {
  kStandard, kZOMGZurprise = 11, kPackedBFB = 14
};

struct SMonkeyCityRoundsData {
  SMonkeyCityRoundsData()
      : difficulty(1), maxBloon(2), seed(0), c(3), theme(kStandard), contested(false), skipEven(false),
        skipEven2(false), longGame(false) {}
  int difficulty;
  int maxBloon;           // a flag, 1 << index for most of them
  unsigned seed;
  int c;
  RoundThemeId theme;
  bool contested;         // +0x14
  bool skipEven, skipEven2;   // even rounds are left out
  bool longGame;          // like contested: 200 more rounds
};

struct SRoundMods {
  SRoundMods()
      : start(0), rounds(0), budgetScale(1), unknownc(0), customWaves("[]"), customRounds("[]"), camo(1), regen(1) {}
  int start, rounds;
  float budgetScale;
  int unknownc;
  std::string customWaves;   // +0x10, JSON, "[]" for none: waves put on top of the made ones
  std::string customRounds;  // +0x28, JSON, "[]" for none: used in place of made rounds
  std::vector<int> list40;
  int camo, regen;        // +0x58, 0 never, 1 as generated, 2 always
};

struct Wave {
  std::string bloon;
  bool camo, regen;       // +0x18
  int count;              // +0x1c
  float start, duration;  // +0x20
  std::string spacing;    // +0x28
};

struct Round {
  std::string name;
  std::vector<Wave> waves;  // +0x18
};

struct BloonGroup {
  int bloon;
  int count;
  Spacing spacing;
  bool camo, regen, early, delay;
  int budget;
};

// What a pop pays from a round on.
struct CashStep {
  CashStep() : startsAt(0), multiplier(1) {}
  int startsAt;
  float multiplier;
};

struct RoundTheme {
  int id;
  std::string name;
  float weight;           // +0x20
  float minDifficulty;    // +0x24
  float bloonChance[17];     // +0x28
  int bloonCost[17];         // +0x6c
  int bloonValue[17];        // +0xb0
  float groupProbability[4]; // +0xf4
  int smallMin, smallRandom, largeMin, largeRandom, xlargeMin, xlargeRandom;  // +0x104
  float lowerBloonChance;    // +0x11c
  float spacingFactor[5];    // +0x120
  float spacingValue[5];     // +0x134
  float spacingProbability[5];  // +0x148
  float camoCost, regenCost, earlyCost, delayCost;  // +0x15c
  float delayLength;         // +0x16c
  float camoProbability, regenProbability, earlyProbability, delayProbability;  // +0x170
  int camoDifficulty, regenDifficulty;  // +0x180
  int minCamoRound, minRegenRound;      // +0x188
  float jumbleChance;        // +0x190
  bool orderByRank;          // +0x194
  int easyThreshold;         // +0x198
  int easyMaxDifficulty;     // +0x19c
  int minMOABRound;          // +0x1a0
  bool isMVM, isMVB;         // +0x1a4, Monkey vs Monkey, Monkey vs Boss
  int requiredResearch;      // +0x1a8, bloon research level
  CashStep cash[5][3];       // +0x1ac, per step: Normal, Hardcore, BloonBeacon
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct ContestedLevel {
  int minCityLevel;
  float difficulty;
};

class CRoundGeneratorV2 {
public:
  json_spirit::mObject GenerateRounds(SMonkeyCityRoundsData data, SRoundMods mods);
  Round GenerateRound(int budget, int round, const SMonkeyCityRoundsData &data, const SRoundMods &mods, int total, int *firstZOMG);
  double EasyBoost(int difficulty, int round) const { return sqrt((double)(MIN(theme.easyMaxDifficulty, difficulty) * 2)) - round; }
  Spacing PickSpacing() const {
    double r = random->Unit();
    Spacing spacing = kNormal;
    if (r < theme.spacingProbability[0]) spacing = kUltraClose;
    else if (r < theme.spacingProbability[1]) spacing = kSuperClose;
    else if (r < theme.spacingProbability[2]) spacing = kClose;
    else if (r < theme.spacingProbability[3]) spacing = kNormal;
    else if (r < theme.spacingProbability[4]) spacing = kLoose;
    return spacing;
  }
  void SpreadMOABs(std::vector<BloonGroup> &groups);
  static bool GroupLessByBloon(BloonGroup a, BloonGroup b);
  int RoundCount(float difficulty) const;
  float ContestedDifficulty(int level) const {
    return contestedLevels[level < (int)contestedLevels.size() ? level : contestedLevels.size() - 1].difficulty;
  }
  int PickTheme(float difficulty, unsigned random) const;
  std::vector<int> AffordableBloons(int budget) const;
  std::vector<int> RoundBudgets(int rounds, float difficulty, float scale) const;

  CRoundGeneratorV2();
  virtual ~CRoundGeneratorV2();
  void LoadLocalGeneratorXML(std::string path, CFilePolicy policy);
  bool ParseGeneratorXML(ticpp::Document &document);
  Bloon BloonFromString(std::string name);          // 17 when unknown
  GroupType GroupTypeFromString(std::string name);  // 4 when unknown
  Spacing SpacingFromString(std::string name);      // 5 when unknown

  GameSystems *systems;
  CRndm *random;             // +0x10
  bool loaded;
  void *unknown20;
  std::vector<RoundTheme> themes;  // +0x28
  RoundTheme theme;          // +0x40, the one in use
  float roundsBase, roundsPerDifficulty;                      // +0x268
  float roundsKnee, roundsKneeStart, roundsKneePerDifficulty; // +0x270
  float budgetBase, budgetPerDifficulty, budgetStep;          // +0x27c
  float budgetGrowthPerDifficulty, budgetGrowth;              // +0x288
  float lateGrowthScale, lateStepScale;                       // +0x290
  int contestedStep;                                          // +0x298
  float contestedMOABHealth, contestedSpeed, contestedCeramicHealth;  // +0x29c, per round
  std::vector<ContestedLevel> contestedLevels;                // +0x2a8
};
