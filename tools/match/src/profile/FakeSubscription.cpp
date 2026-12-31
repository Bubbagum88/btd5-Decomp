// CFakeSubscriptions: rewards that a player can collect once a day for a number of days. Names are ours.
// MATCH 0x4133f0 _GLOBAL__sub_I_FakeSubscription.cpp
// MATCH 0x413c24 _ZN18CFakeSubscriptionsC2EP19CGameSystemPointers
// MATCH 0x413c2c _ZN18CFakeSubscriptions5StartEi
// MATCH 0x413da4 _ZN16FakeSubscriptionC2Ev
// MATCH 0x413ec0 _ZN18CFakeSubscriptions10GetRewardsEv
// MATCH 0x4140bc _ZN18CFakeSubscriptions7IsReadyEi
// MATCH 0x414188 _ZN18CFakeSubscriptions10IsAnyReadyEv
// MATCH 0x4141b8 _ZN18CFakeSubscriptions10CollectAllEv
// MATCH 0x414218 _ZN18CFakeSubscriptions7CollectEib
// MATCH 0x41450c _ZN18CFakeSubscriptions13GetAwardsLeftEi
// MATCH 0x414534 _ZN10ObfuscatedImEC2ERKmPKc
// MATCH 0x4146bc _ZN10MaskedCopyIiEC2Ev
// MATCH 0x41488c _ZN10ObfuscatedImE3SetERKm
// MATCH 0x414a08 _ZN10MaskedCopyImE8FillKeysEv
// MATCH 0x414c3c _ZNK10ObfuscatedIiE3GetEv
// MATCH 0x414d44 _ZNK10ObfuscatedImE3GetEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../boss/special_events.h"
#include "player_profile.h"
#include "../loaders/json_reader.h"
#include "../ability/event_base.h"
#include "../ability/events.h"
#include "profile_systems.h"

class CGameRewardData {
public:
  typedef std::map<unsigned long, unsigned> Towers;
  CGameRewardData();                                                              // 0x4ac070
  void Give(CPlayerProfileV1 *profile, CGameSystemPointers &systems) const;       // 0x4aca20
  void Add(const CGameRewardData &o);                                             // 0x4ae4e0
  unsigned monkeyMoney, tokens, multiplier, multiplierHours;
  int specialItem;
  Towers agents, towers;
};

class CFakeSubscriptions {
public:
  enum { kNone = 0, kDailyMoney = 1 };
  CFakeSubscriptions(CGameSystemPointers *s);                                     // 0x413c24
  void Start(int type);                                                           // 0x413c2c
  CGameRewardData GetRewards();                                                   // 0x413ec0, everything that is ready
  bool IsReady(int type);                                                         // 0x4140bc
  bool IsAnyReady();                                                              // 0x414188
  void CollectAll();                                                              // 0x4141b8
  void Collect(int type, bool save);                                              // 0x414218
  int GetAwardsLeft(int type);                                                    // 0x41450c

private:
  static CGameRewardData GetReward(int type) {
    CGameRewardData reward;
    if (type == kDailyMoney) reward.monkeyMoney = 200;
    return reward;
  }
  CGameSystemPointers *systems;
};

CFakeSubscriptions::CFakeSubscriptions(CGameSystemPointers *s) : systems(0) {}

void CFakeSubscriptions::Start(int type) {
  FakeSubscription *s = new FakeSubscription;
  s->type = type;
  if (type == kDailyMoney) {
    s->awards = 30;
    systems->profile->RemoveFakeSubscription(kDailyMoney);
    systems->profile->AddFakeSubscription(s);
    systems->profile->Save(systems->files, true, true);
  } else {
    delete s;
  }
}

FakeSubscription::FakeSubscription() : type(0), awards(0), lastCollected(0, "FakeSubLastCollected") {}

CGameRewardData CFakeSubscriptions::GetRewards() {
  CGameRewardData rewards;
  for (int type = kNone; type <= kDailyMoney; ++type) {
    if (IsReady(type)) {
      const CGameRewardData reward = GetReward(type);
      rewards.Add(CGameRewardData(reward));
    }
  }
  return rewards;
}

bool CFakeSubscriptions::IsReady(int type) {
  FakeSubscription *s = systems->profile->GetFakeSubscription(type);
  if (s && s->awards.Get() > 0) {
    unsigned long now = ServerClock::Get()->Now();
    if (s->lastCollected.Get() < now) {
      unsigned long passed = now - s->lastCollected.Get();
      return s->type == kDailyMoney && passed >= 86400000;
    }
  }
  return false;
}

bool CFakeSubscriptions::IsAnyReady() { return IsReady(0) || IsReady(1); }

void CFakeSubscriptions::CollectAll() {
  if (IsReady(0)) Collect(0, false);
  if (IsReady(1)) Collect(1, false);
  systems->profile->Save(systems->files, true, true);
}

void CFakeSubscriptions::Collect(int type, bool save) {
  CGameRewardData reward;
  FakeSubscription *s = systems->profile->GetFakeSubscription(type);
  if (s) {
    if (s->awards.Get() > 0) {
      reward = GetReward(type);
      s->awards.Set(s->awards.Get() - 1);
      s->lastCollected.Set(ServerClock::Get()->Now());
    }
    if (s->awards.Get() <= 0) systems->profile->RemoveFakeSubscription(type);
  }
  reward.Give(systems->profile, *systems);
  if (save) systems->profile->Save(systems->files, true, true);
}

int CFakeSubscriptions::GetAwardsLeft(int type) {
  FakeSubscription *s = systems->profile->GetFakeSubscription(type);
  return s ? s->awards.Get() : 0;
}
