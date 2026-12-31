// Game/BloonsMonkeyCityFixedFormulae.cpp (path from the assert string). The
// namespace CITY_FORMULA is in the binary; function names are ours. Arguments
// are const references, as the loads show.
// MATCH 0x681bd4 _ZN12CITY_FORMULA12AddEventNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x681cc8 _ZN12CITY_FORMULA13GetEventNamesEv
// MATCH 0x681d18 _ZN12CITY_FORMULA8EvenHalfEj
// MATCH 0x681d98 _ZN12StringHelper6FormatIjEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x6821a4 _ZN12CITY_FORMULA11BattleWorthEibjPiS0_S0_
// NEAR  0x682350 _ZN12CITY_FORMULA20CalculateEventRewardERKN14CSpecialEvents12SpecialEventEP7Profile
// MATCH 0x682850 _ZN12CITY_FORMULA15GiveEventRewardERKN14CSpecialEvents12SpecialEventEP7Profile
// MATCH 0x682cf8 _ZN12CITY_FORMULA17MonkeyTeamsRewardERK12BattleTowersRK13BattleSystems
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
#include "bloon.h"
#include "fixed_formulae.h"
#include "logger.h"
#include "profile.h"
#include "special_events.h"
#include "string_helper.h"
#include "tower_manager.h"

// Cash per Bloonstone, a protected value (0x1573f20).
extern ObfuscatedUInt g_cashPerBloonstone;
// Most that a contested Monkey vs Monkey tile adds to its difficulty (0x1573fb0).
extern ObfuscatedInt g_maxExtraDifficulty;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef Profile CPlayerProfile;   // the real name
// A member of the binary's library that starts with zeros and two factors of 1; what it is isn't traced.
struct Unknown0xbd3b50 {
  Unknown0xbd3b50();
  void Clear();                     // 0xbd3b68
  long pad0[4];
  bool flag20;
  float scaleX, scaleY;             // +0x24
};
struct BattleTowers {
  char pad0[8];
  bool unknown8;
  char pad9[0x17];
  std::set<unsigned long> towers;   // +0x20, the types that were used
};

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

// The list of game_constants.h, 0x1574118; use not traced.
void AddEventName(const std::string &name) { s_strings.push_back(name); }
const std::vector<std::string> GetEventNames() { return s_strings; }

std::string EvenHalf(unsigned n) {
  unsigned half = (n - 8) / 2;
  return StringHelper::Format("%lu", half);
}

// What a battle against another player is worth. The boxed numbers are protected.
extern ObfuscatedUInt g_bloontoniumWon, g_bloontoniumWonSmall;   // 0x1573fc0, 0x1573fd0
void BattleWorth(int level, bool part, unsigned rounds, int *cash, int *bloontonium, int *honor) {
  if (!part) {
    *cash = level * 150;
    *honor = 15;
    *bloontonium = g_bloontoniumWon.Get();
  } else if (rounds >= 6) {
    *cash = level * 100;
    *honor = 10;
    *bloontonium = g_bloontoniumWonSmall.Get();
  } else if (rounds >= 2) {
    *cash = level * 75;
    *honor = 5;
    *bloontonium = 0;
  } else {
    *cash = 0;
    *honor = 2;
    *bloontonium = 0;
  }
}

static PrizeType PrizeTypeFromString(const std::string &name) {
  if (name == "cash") return kPrizeCash;
  if (name == "bloonstones") return kPrizeBloonstones;
  if (name == "pack") return kPrizePack;
  if (name == "decoration") return kPrizeDecoration;
  if (name == "RedHotSpikes") return kPrizeRedHotSpikes;
  if (name == "TowerBoost") return kPrizeTowerBoost;
  if (name == "crates") return kPrizeCrates;
  if (name == "BonusSpin") return kPrizeBonusSpin;
  if (name == "MonkeyKnowledge") return kPrizeMonkeyKnowledge;
  return kNoPrize;
}

// The prize of an event: the first set whose city level is above the player's, or the last one.
SRegularPrize CalculateEventReward(const BMCSpecialEvents::SpecialEvent &event, CPlayerProfile *const profile) {
  try {
    const BMCSpecialEvents::MiniPrefabEvent *mini = dynamic_cast<const BMCSpecialEvents::MiniPrefabEvent *>(&event);
    SRegularPrize prize(kNoPrize, 0, 0, std::string(), 0, std::string());
    if (!mini || mini->name == "") return std::move(prize);
    Unknown0xbd3b50 unknown;
    std::map<std::string, json_spirit::mValue> reward;
    if (!mini->levels.empty() && !mini->rewards.empty()) {
      size_t count = std::min(mini->rewards.size(), mini->levels.size());
      for (size_t i = 0; i < count; ++i)
        if ((int)profile->CurrentCity().level.Get() < mini->levels[i] || i == count - 1) {
          reward = mini->rewards[i];
          break;
        }
    }
    unknown.Clear();
    std::map<std::string, json_spirit::mValue>::const_iterator it = reward.begin();
    if (it != reward.end()) {
      prize.type = PrizeTypeFromString(it->first);
      prize.amount = it->second.type() == json_spirit::int_type ? it->second.get_int() : 0;
    }
    return std::move(prize);
  } catch (std::exception &e) {
    Logger::Get().Log("Game/BloonsMonkeyCityFixedFormulae.cpp", __PRETTY_FUNCTION__, 438, e.what());
  }
  return SRegularPrize(kNoPrize, 0, 0, std::string(), 0, std::string());
}

inline int UnsignedProduct(unsigned a, unsigned b) { return a * b; }

SRegularPrize GiveEventReward(const BMCSpecialEvents::SpecialEvent &event, CPlayerProfile *const profile) {
  SRegularPrize prize = CalculateEventReward(event, profile);
  switch (prize.type) {
    case kPrizeCash: {
      int cash = UnsignedProduct(prize.amount, profile->CurrentCity().level.Get());
      profile->CurrentCity().AddCash(cash);
      break;
    }
    case kPrizeBloonstones: profile->AddBloonstones(prize.amount); break;
    case kPrizeRedHotSpikes: profile->redHotSpikes += prize.amount; break;
    case kPrizeTowerBoost: profile->towerBoosts += prize.amount; break;
    case kPrizeCrates: profile->crates += prize.amount; break;
    case kPrizeBonusSpin: profile->bonusSpins += prize.amount; break;
    case kPrizeMonkeyKnowledge: profile->packs += (unsigned)prize.amount; break;
  }
  return prize;
}

enum : unsigned long { kRoadSpikes = 1ul << 19, kExplodingPineapple = 1ul << 20, kRedHotSpikes = 1ul << 39, kBananaFarmer = 1ul << 63 };
// The prize of the Monkey Teams event, for a tile won with the event's towers only. Spikes, pineapples and farmers don't count.
SRegularPrize MonkeyTeamsReward(const BattleTowers &battle, const BattleSystems &systems) {
  const CSpecialEvents::SpecialEvent *event = SpecialEventManager::Get()->FindActive(kMonkeyTeams, ServerClock::Get()->Now());
  const BMCSpecialEvents::MonkeyTeamsPrefabEvent *teams = dynamic_cast<const BMCSpecialEvents::MonkeyTeamsPrefabEvent *>(event);
  if (!battle.unknown8 && systems.online->EventsActive() && teams &&
      (int)systems.profile->CurrentCity().level.Get() >= teams->minLevel) {
    std::vector<unsigned long> allowed(teams->towers.size());
    for (size_t i = 0; i < teams->towers.size(); ++i) allowed[i] = systems.towerTypes->Find(0, teams->towers[i]);
    bool good = true;
    for (std::set<unsigned long>::const_iterator it = battle.towers.begin(); it != battle.towers.end(); it++) {
      unsigned long tower = *it;
      if (tower == kRoadSpikes || tower == kExplodingPineapple || tower == kRedHotSpikes || tower == kBananaFarmer) continue;
      bool found = false;
      for (size_t i = 0; i < allowed.size(); ++i) found |= tower == allowed[i];
      good &= found;
      if (!found) break;
    }
    if (good) return GiveEventReward(*event, systems.profile);
  }
  return SRegularPrize();
}
}
