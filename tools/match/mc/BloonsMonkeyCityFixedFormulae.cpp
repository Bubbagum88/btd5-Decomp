// Game/BloonsMonkeyCityFixedFormulae.cpp (path from the assert string). The
// namespace CITY_FORMULA is in the binary; function names are ours. Arguments
// are const references, as the loads show.
// MATCH 0x6815d8 _ZN12CITY_FORMULA18BloonstoneSkipCostERKl
// MATCH 0x6816f8 _ZN12CITY_FORMULA17BloonstonesToCashERKi
// MATCH 0x68173c _ZN12CITY_FORMULA9CaptureXPERKiS1_RKfRKj
// MATCH 0x6817e0 _ZN12CITY_FORMULA11CaptureCashERKiRKfS1_S1_S1_
// MATCH 0x681818 _ZN12CITY_FORMULA7ProductERKiS1_
// MATCH 0x681828 _ZN12CITY_FORMULA18CaptureBloonstonesERKiRKfS1_
// MATCH 0x68184c _ZN12CITY_FORMULA18CaptureBloontoniumERKiRKbRKfS1_
// MATCH 0x681854 _ZN12CITY_FORMULA13SumDifficultyERKjRKfS3_
// MATCH 0x681870 _ZN12CITY_FORMULA11CaptureTierERKmRKfS3_S3_
// MATCH 0x6819c4 _ZN12CITY_FORMULA14CaptureTierOneERKjRKfS1_S3_
// MATCH 0x681b14 _ZN12CITY_FORMULA17DifficultyForTierERKiRKmRKf
// MATCH 0x681b9c _ZN12CITY_FORMULA8GetFlagAEv
// MATCH 0x681ba8 _ZN12CITY_FORMULA8SetFlagAEb
// MATCH 0x681bb8 _ZN12CITY_FORMULA8GetFlagBEv
// MATCH 0x681bc4 _ZN12CITY_FORMULA8SetFlagBEb
// MATCH 0x681cdc _ZN12CITY_FORMULA10DurationMsEj
// MATCH 0x681d08 _ZN12CITY_FORMULA5EightEv
// MATCH 0x6822b8 _ZN12CITY_FORMULA15BloontoniumMadeERKdf
// MATCH 0x6822dc _ZN12CITY_FORMULA18DifficultyForLevelERKmRKb
// MATCH 0x681d10 _ZN12CITY_FORMULA4FourEv
// MATCH 0x682194 _ZN12CITY_FORMULA8HonorWonEv
// MATCH 0x68219c _ZN12CITY_FORMULA9HonorLostEv
// MATCH 0x682248 _ZN12CITY_FORMULA21BloontoniumForDefenceEbjj
// MATCH 0x6822ac _ZN12CITY_FORMULA16CashPerCityLevelEm
// MATCH 0x6822d4 _ZN12CITY_FORMULA7HundredEv
// MATCH 0x1e61a0 _GLOBAL__sub_I_BloonsMonkeyCityFixedFormulae.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/territory_colours.h"
#include "constants/empty_string.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/game_constants.h"
#include "constants/pixel_formats.h"
#include "constants/easing_names.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "fixed_formulae.h"

// Cash per Bloonstone, a protected value (0x1573f20).
extern ObfuscatedUInt g_cashPerBloonstone;
// Most that a contested Monkey vs Monkey tile adds to its difficulty (0x1573fb0).
extern ObfuscatedInt g_maxExtraDifficulty;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

namespace CITY_FORMULA {

struct Band {
  float minutes, perStone;
  Band(float m, float p) : minutes(m), perStone(p) {}
};

// NEAR: only the instruction order of the seconds -> minutes step differs. The
// inner `left > 0` is needed for the original's loop shape.
int BloonstoneSkipCost(const long &seconds) {
  static const Band bands[] = {Band(30.f, 1.f), Band(90.f, 3.f), Band(240.f, 6.f),
                               Band(1080.f, 12.f), Band(3.40282347e+38f, 18.f)};
  float cost = 0;
  float left = (float)(seconds / 60 + (seconds % 60 > 0 ? 1 : 0));   // minutes, rounded up
  for (unsigned i = 0; left > 0 && i < 5; ++i) {
    if (left > 0) {
      cost += Clamp<float>(left, 0.f, bands[i].minutes) / bands[i].perStone;
      left -= bands[i].minutes;
    }
  }
  return (int)Ceil<float>(cost);
}

int BloonstonesToCash(const int &cash) {
  int stones = cash / g_cashPerBloonstone.Get();
  return cash > 0 && stones < 1 ? 1 : stones;
}

static const float kTierXP[] = {0.5f, 1.f, 1.f, 1.f, 1.f, 1.f};
static const int kMaxXP = 500;

int CaptureXP(const int &base, const int &mult, const float &d, const unsigned &tier) {
  // The original passes (0, 5, tier): this is min(5, tier), not a clamp of tier to 0..5.
  int scaled = (int)(kTierXP[Clamp<int>(0, 5, tier)] * d);
  int xp = mult * (scaled < 1 ? 1 : scaled);
  return base + Clamp<int>(xp, 0, kMaxXP);
}

int CaptureCash(const int &fixed, const float &perD, const int &d, const int &a, const int &b) {
  return (int)((float)fixed + perD * (float)d + (float)(b * a));
}
int Product(const int &a, const int &b) { return b * a; }
int CaptureBloonstones(const int &fixed, const float &perD, const int &d) {
  return (int)((float)fixed + perD * (float)d);
}
int CaptureBloontonium(const int &, const bool &, const float &, const int &) { return 0; }

float SumDifficulty(const unsigned &a, const float &b, const float &c) { return a + b + c; }

int CaptureTier(const unsigned long &cityLevel, const float &d, const float &difficulty,
                const float &track) {
  if (difficulty <= 1.f) return 0;
  static const float lo[] = {0.f, .55f, .8f, 1.1f, 1.4f, 1.8f};
  static const float hi[] = {.55f, .8f, 1.1f, 1.4f, 1.8f, 3.40282347e+38f};
  float e = d * track;
  float level = (float)cityLevel;
  float ratio = e / level;
  for (unsigned i = 0; i < 6; ++i) {
    if (ratio >= lo[i] && ratio <= hi[i]) {
      if (level - e < 10.f && i == 0) i = 1;
      if (i > 3 && e < 6.f) i = 3;
      if (i == 5 && e < 10.f) i = 4;
      return i;
    }
  }
  return 0;
}

int CaptureTierOne(const unsigned &cityLevel, const float &d, const unsigned &difficulty,
                   const float &track) {
  return CaptureTier(cityLevel, d, difficulty, track) + 1;
}

float DifficultyForTier(const int &tier, const unsigned long &cityLevel, const float &scale) {
  // Capture tier bands as (low, high) pairs.
  static const float kRange[] = {0.f, .55f, .55f, .8f, .8f, 1.1f, 1.1f, 1.4f, 1.4f, 1.8f,
                                 1.8f, 3.40282347e+38f};
  int t = tier < 1 ? 1 : tier;
  float d = (float)cityLevel * scale;
  if (d < 6.f && t > 3) t = 3;
  if (d < 10.f && t > 4) t = 4;
  float hi = kRange[(unsigned)t * 2 + 1];
  float lo = kRange[(unsigned)t * 2];
  if (t == 0) return d * hi;
  if (t == 5) return d * lo;
  return d * (lo + hi) * 0.5f;
}

static bool s_flagA, s_flagB;   // 0x15740a0, 0x15740a1; meaning not traced
bool GetFlagA() { return s_flagA; }
void SetFlagA(bool v) { s_flagA = v; }
bool GetFlagB() { return s_flagB; }
void SetFlagB(bool v) { s_flagB = v; }

unsigned long DurationMs(unsigned n) {
  if (n < 2) return 14400000;   // 4 h
  if (n < 4) return 21600000;   // 6 h
  return 28800000;              // 8 h
}
unsigned Eight() { return 8; }
unsigned Four() { return 4; }

int BloontoniumMade(const double &seconds, float multiplier) { return (int)(seconds / (30.0 / (double)multiplier)); }

// Difficulty of a Monkey vs Monkey tile. The extra part is there while the tile is marked (+8 of the tile).
int DifficultyForLevel(const unsigned long &level, const bool &extra) {
  float more = MIN(g_maxExtraDifficulty.Get(), level * 0.2f);
  return level + (extra ? (int)more : 0);
}

int HonorWon() { return 10; }
int HonorLost() { return 2; }

// 50 to 55, or the part of it for the rounds that were beaten.
unsigned BloontoniumForDefence(bool won, unsigned rounds, unsigned allRounds) {
  unsigned full = rand() % 6 + 50;
  return won ? full : full * rounds / allRounds;
}

int CashPerCityLevel(unsigned long level) { return level * 75; }
int Hundred() { return 100; }   // use not traced
}
