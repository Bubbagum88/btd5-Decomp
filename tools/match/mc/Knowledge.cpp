// Monkey Knowledge ranks. Names are ours.
// MATCH 0x803d14 _ZNK14CPlayerProfile16GetKnowledgeRankEj
// MATCH 0x803d34 _ZNK14CPlayerProfile13RankForPointsEi
#include "profile.h"

// Points needed for rank 1 to 15 (0x15b5450).
extern ObfuscatedInt g_knowledgeRanks[15];

int CPlayerProfile::GetKnowledgeRank(unsigned kind) const { return RankForPoints(knowledgePoints[kind].Get()); }

int CPlayerProfile::RankForPoints(int points) const {
  if (g_knowledgeRanks[14].Get() <= points) return 15;
  if (g_knowledgeRanks[13].Get() <= points) return 14;
  if (g_knowledgeRanks[12].Get() <= points) return 13;
  if (g_knowledgeRanks[11].Get() <= points) return 12;
  if (g_knowledgeRanks[10].Get() <= points) return 11;
  if (g_knowledgeRanks[9].Get() <= points) return 10;
  if (g_knowledgeRanks[8].Get() <= points) return 9;
  if (g_knowledgeRanks[7].Get() <= points) return 8;
  if (g_knowledgeRanks[6].Get() <= points) return 7;
  if (g_knowledgeRanks[5].Get() <= points) return 6;
  if (g_knowledgeRanks[4].Get() <= points) return 5;
  if (g_knowledgeRanks[3].Get() <= points) return 4;
  if (g_knowledgeRanks[2].Get() <= points) return 3;
  if (g_knowledgeRanks[1].Get() <= points) return 2;
  return g_knowledgeRanks[0].Get() <= points;
}
