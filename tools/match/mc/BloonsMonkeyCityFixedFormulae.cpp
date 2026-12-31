// Game/BloonsMonkeyCityFixedFormulae.cpp (path from the assert string). The
// namespace CITY_FORMULA is in the binary; function names are ours. Arguments
// are const references, as the loads show.
// MATCH 0x681bd4 _ZN12CITY_FORMULA12AddEventNameERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x681cc8 _ZN12CITY_FORMULA13GetEventNamesEv
// MATCH 0x681d18 _ZN12CITY_FORMULA8EvenHalfEj
// MATCH 0x681d98 _ZN12StringHelper6FormatIjEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_
// MATCH 0x6821a4 _ZN12CITY_FORMULA11BattleWorthEibjPiS0_S0_
// NEAR  0x682350 _ZN12CITY_FORMULA20CalculateEventRewardERKN14CSpecialEvents12SpecialEventEP14CPlayerProfile
// MATCH 0x682850 _ZN12CITY_FORMULA15GiveEventRewardERKN14CSpecialEvents12SpecialEventEP14CPlayerProfile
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
// MATCH 0x65eff0 _ZN5boost12basic_formatIcNSt6__ndk111char_traitsIcEENS1_9allocatorIcEEE5parseERKNS1_12basic_stringIcS3_S5_EE
// MATCH 0x65f5e0 _ZN5boost12basic_formatIcNSt6__ndk111char_traitsIcEENS1_9allocatorIcEEED2Ev
// MATCH 0x65fee8 _ZN5boost2io6detail24upper_bound_from_fstringINSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEENS3_5ctypeIcEEEEiRKT_NSC_10value_typeERKT0_h
// MATCH 0x660058 _ZN5boost12basic_formatIcNSt6__ndk111char_traitsIcEENS1_9allocatorIcEEE18make_or_reuse_dataEm
// MATCH 0x66038c _ZN5boost2io6detail22parse_printf_directiveIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEENS3_11__wrap_iterIPKcEENS3_5ctypeIcEEEEbRT2_RKSE_PNS1_11format_itemIT_T0_T1_EERKT3_mh
// MATCH 0x660e38 _ZN5boost15throw_exceptionINS_2io17bad_format_stringEEEvRKT_
// MATCH 0x660f04 _ZNSt6__ndk16vectorIN5boost2io6detail11format_itemIcNS_11char_traitsIcEENS_9allocatorIcEEEENS7_IS9_EEE6resizeEmRKS9_
// MATCH 0x660fc4 _ZNSt6__ndk16vectorIN5boost2io6detail11format_itemIcNS_11char_traitsIcEENS_9allocatorIcEEEENS7_IS9_EEE6assignEmRKS9_
// MATCH 0x6611f8 _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE6resizeEmb
// MATCH 0x661510 _ZN5boost2io6detail11format_itemIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEEEaSERKS8_
// MATCH 0x6615f4 _ZN5boost2io6detail11format_itemIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEEEC2ERKS8_
// MATCH 0x6617c0 _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE7reserveEm
// MATCH 0x661894 _ZNSt6__ndk16vectorIbNS_9allocatorIbEEE18__construct_at_endINS_14__bit_iteratorIS3_Lb0ELm0EEEEENS_9enable_ifIXsr21__is_forward_iteratorIT_EE5valueEvE4typeES8_S8_
// MATCH 0x661a5c _ZNSt6__ndk116__copy_unalignedINS_6vectorIbNS_9allocatorIbEEEELb0EEENS_14__bit_iteratorIT_Lb0EXLi0EEEENS5_IS6_XT0_EXLi0EEEES8_S7_
// MATCH 0x661e88 _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendINS_11__wrap_iterIPKcEEEENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr38__libcpp_string_gets_noexcept_iteratorISC_EE5valueERS5_E4typeESC_SC_
// MATCH 0x662074 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io17bad_format_stringEEEED1Ev
// MATCH 0x662114 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io17bad_format_stringEEEEC1ERKS5_
// MATCH 0x662794 _ZNSt6__ndk16vectorIN5boost2io6detail11format_itemIcNS_11char_traitsIcEENS_9allocatorIcEEEENS7_IS9_EEE8__appendEmRKS9_
// MATCH 0x662adc _ZNK5boost12basic_formatIcNSt6__ndk111char_traitsIcEENS1_9allocatorIcEEE3strEv
// MATCH 0x662db4 _ZN5boost15throw_exceptionINS_2io12too_few_argsEEEvRKT_
// MATCH 0x662fe0 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io12too_few_argsEEEED1Ev
// MATCH 0x663080 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io12too_few_argsEEEEC1ERKS5_
// MATCH 0x663700 _ZN5boost2io6detail10distributeIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEERKNS1_10put_holderIcS5_EEEEvRNS_12basic_formatIT_T0_T1_EET2_
// MATCH 0x663808 _ZN5boost15throw_exceptionINS_2io13too_many_argsEEEvRKT_
// MATCH 0x6638d4 _ZN5boost2io6detail3putIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEERKNS1_10put_holderIcS5_EEEEvT2_RKNS1_11format_itemIT_T0_T1_EERNS_12basic_formatISE_SF_SG_E11string_typeERNSL_20internal_streambuf_tEPNS3_6localeE
// MATCH 0x664214 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io13too_many_argsEEEED1Ev
// MATCH 0x6642b4 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_2io13too_many_argsEEEEC1ERKS5_
// MATCH 0x664934 _ZN5boost2io22basic_oaltstringstreamIcNSt6__ndk111char_traitsIcEENS2_9allocatorIcEEEC1EPNS0_18basic_altstringbufIcS4_S6_EE
// MATCH 0x664a74 _ZNK5boost2io6detail19stream_format_stateIcNSt6__ndk111char_traitsIcEEE8apply_onERNS3_9basic_iosIcS5_EEPNS3_6localeE
// MATCH 0x664c14 _ZN5boost2io6detail6mk_strIcNSt6__ndk111char_traitsIcEENS3_9allocatorIcEEEEvRNS3_12basic_stringIT_T0_T1_EEPKS9_NSC_9size_typeElS9_jS9_b
// MATCH 0x66b3d0 _ZNSt6__ndk113__vector_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEED2Ev
// MATCH 0x683660 _ZN5boost2io6detail13call_put_headIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x683664 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEEjEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x68366c _ZNSt6__ndk113basic_ostreamIcNS_11char_traitsIcEEElsEj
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
    case kPrizeMonkeyKnowledge: profile->packs[0] += (unsigned)prize.amount; break;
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
