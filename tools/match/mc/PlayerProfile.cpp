// CPlayerProfile: saving, purchases, stored buildings, Bloonstones and counts. The class names are in the binary,
// member names are ours.
// MATCH 0x6b44c4 _ZNK14CPlayerProfile8FilePathERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x7fd90c _ZN14CPlayerProfile10SetSystemsEP11GameSystems
// MATCH 0x7fd930 _ZN14CPlayerProfile7AddCityEv
// MATCH 0x7fe3fc _ZN14CPlayerProfile4LoadEP5CFileb
// NEAR  0x7fe564 _ZN14CPlayerProfile4SaveEi
// MATCH 0x7fe5a0 _ZN14CPlayerProfile7SaveNowEv
// MATCH 0x7fe5c0 _ZN14CPlayerProfile7SetUserERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEi
// MATCH 0x7fe6cc _ZN14CPlayerProfile5SetIdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7fe7d0 _ZNK14CPlayerProfile7HasFileEv
// MATCH 0x7fe87c _ZN14CPlayerProfile4LockEv
// MATCH 0x7fe99c _ZNK14CPlayerProfile9NeedsSaveEv
// MATCH 0x7fe9a8 _ZN14CPlayerProfile15SwitchInputKindEv
// MATCH 0x7fea08 _ZNK14CPlayerProfile12GetInputKindEv
// MATCH 0x7fea40 _ZN14CPlayerProfile11AddPurchaseERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7feb28 _ZNK14CPlayerProfile11HasPurchaseEv
// MATCH 0x7feb38 _ZNK14CPlayerProfile12NextPurchaseEv
// MATCH 0x7feb40 _ZN14CPlayerProfile14RemovePurchaseEv
// MATCH 0x7fec10 _ZN14CPlayerProfile9AddUnlockERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7fec1c _ZNK14CPlayerProfile9HasUnlockERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7fecdc _ZN14CPlayerProfile18AddStoredBuildingsEji
// MATCH 0x7ff144 _ZN14CPlayerProfile21RemoveStoredBuildingsEjj
// MATCH 0x7ff328 _ZN14CPlayerProfile15SetCrateRequestEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ff838 _ZNK14CPlayerProfile18CountCrateRequestsEj
// MATCH 0x7ff910 _ZNK14CPlayerProfile15HasCrateRequestEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ff4d8 _ZN14CPlayerProfile12SetCrateSentEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ff880 _ZNK14CPlayerProfile15CountCratesSentEj
// MATCH 0x7ffa64 _ZNK14CPlayerProfile12HasCrateSentEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ff688 _ZN14CPlayerProfile11SetGiftSentEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ff8c8 _ZNK14CPlayerProfile14CountGiftsSentEj
// MATCH 0x7ffbb8 _ZNK14CPlayerProfile11HasGiftSentEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ffd0c _ZN14CPlayerProfile14ClearGiftsSentEv
// MATCH 0x7ffe1c _ZN14CPlayerProfile16SpendBloonstonesERKjRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_SA_
// MATCH 0x800264 _ZN14CPlayerProfile13CountSpendingEjRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEl
// MATCH 0x8004f4 _ZN14CPlayerProfile17GiveFestivalPacksEv
// MATCH 0x800c54 _ZN14CPlayerProfile16AddEventCurrencyEi
// MATCH 0x800d8c _ZN14CPlayerProfile18SpendEventCurrencyEj
// MATCH 0x800eec _ZN14CPlayerProfile11SpendCratesERKj
// MATCH 0x800f58 _ZNK14CPlayerProfile19IsAchievementViewedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x801048 _ZN14CPlayerProfile20SetAchievementViewedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x8012fc _ZN14CPlayerProfile8CountPopEPK6CBloon
// MATCH 0x8013d4 _ZN14CPlayerProfile12CountMvMSentEb
// MATCH 0x8013f4 _ZN14CPlayerProfile11CountMvMEndEbbbi
// MATCH 0x801450 _ZN14CPlayerProfile12CountDefenseEb
// MATCH 0x801488 _ZN14CPlayerProfile19SetAchievementValueERK16AchievementValue
// MATCH 0x65d718 _ZN9GameEventD2Ev
// MATCH 0x65e064 _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
// MATCH 0x65e8c0 _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
// MATCH 0x65ea08 _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
// MATCH 0x65ee68 _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
// MATCH 0x665580 _ZNSt6__ndk1plIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_12basic_stringIT_T0_T1_EERKS9_PKS6_
// MATCH 0x6681bc _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x668cd8 _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEC2ERKS8_
// MATCH 0x68380c _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// MATCH 0x6a3f44 _ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x7f4958 _ZN10MaskedCopyIdE7PrepareEv
// MATCH 0x81f0c0 _ZN5boost9unordered6detail5tableINS1_3setINSt6__ndk19allocatorINS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEEESA_NS_4hashISA_EENS4_8equal_toISA_EEEEE14create_bucketsEm
// MATCH 0x8203c8 _ZNSt6__ndk16vectorI10ObfuscatedImENS_9allocatorIS2_EEEC2ERKS5_
// MATCH 0x820808 _ZNSt6__ndk16__treeINS_12__value_typeImNS_6vectorIiNS_9allocatorIiEEEEEENS_19__map_value_compareImS6_NS_4lessImEELb1EEENS3_IS6_EEE12__find_equalImEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS6_PNS_11__tree_nodeIS6_SF_EElEESI_RKT_
// MATCH 0x8209e0 _ZNSt6__ndk16__treeINS_12__value_typeImNS_6vectorIiNS_9allocatorIiEEEEEENS_19__map_value_compareImS6_NS_4lessImEELb1EEENS3_IS6_EEE16__construct_nodeIJRKNS_4pairIKmS5_EEEEENS_10unique_ptrINS_11__tree_nodeIS6_PvEENS_22__tree_node_destructorINS3_ISM_EEEEEEDpOT_
// MATCH 0x820b2c _ZN11BattleMatchC2ERKS_
// MATCH 0x82e2f4 _ZN5boost6detail18sp_counted_impl_pdIPN14CPlayerProfile18SPlayerProfileLockENS0_13sp_ms_deleterIS3_EEE7disposeEv
// MATCH 0x82e580 _ZNK5boost9unordered6detail10table_implINS1_3setINSt6__ndk19allocatorINS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEEESA_NS_4hashISA_EENS4_8equal_toISA_EEEEE14find_node_implISA_SF_EEPNS1_8ptr_nodeISA_EEmRKT_RKT0_
// MATCH 0x82e338 _ZN5boost9unordered6detail10table_implINS1_3setINSt6__ndk19allocatorINS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEEESA_NS_4hashISA_EENS4_8equal_toISA_EEEEE12emplace_implIJRKSA_EEENS4_4pairINS0_15iterator_detail10c_iteratorINS1_8ptr_nodeISA_EEEEbEESK_DpOT_
// MATCH 0x82e760 _ZN5boost9unordered6detail5tableINS1_3setINSt6__ndk19allocatorINS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEEEESA_NS_4hashISA_EENS4_8equal_toISA_EEEEE18reserve_for_insertEm
// MATCH 0x82e8f8 _ZNSt6__ndk16__treeINS_12__value_typeIj10ObfuscatedIjEEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE16__construct_nodeIJNS_4pairIjS3_EEEEENS_10unique_ptrINS_11__tree_nodeIS4_PvEENS_22__tree_node_destructorINS9_ISI_EEEEEEDpOT_
// MATCH 0x82eba8 _ZNSt6__ndk116__rotate_forwardINS_16reverse_iteratorINS_11__wrap_iterIP8SpendingEEEEEET_S7_S7_S7_
// MATCH 0x82d6a8 _ZNSt6__ndk16vectorI5CCityNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x82e314 _ZN5boost6detail18sp_counted_impl_pdIPN14CPlayerProfile18SPlayerProfileLockENS0_13sp_ms_deleterIS3_EEE11get_deleterERKSt9type_info
// MATCH 0x82e330 _ZN5boost6detail18sp_counted_impl_pdIPN14CPlayerProfile18SPlayerProfileLockENS0_13sp_ms_deleterIS3_EEE19get_untyped_deleterEv
// MATCH 0x82e2c8 _ZN5boost6detail18sp_counted_impl_pdIPN14CPlayerProfile18SPlayerProfileLockENS0_13sp_ms_deleterIS3_EEED0Ev
// MATCH 0x82e298 _ZN5boost6detail18sp_counted_impl_pdIPN14CPlayerProfile18SPlayerProfileLockENS0_13sp_ms_deleterIS3_EEED2Ev
// MATCH 0x6a1f54 _ZN5CCityD2Ev
// MATCH 0x82d8f8 _ZN5CCityC2EOS_
// MATCH 0x7fe8a0 _ZN5boost11make_sharedIN14CPlayerProfile18SPlayerProfileLockEJPS1_EEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
#include <algorithm>
#include <boost/make_shared.hpp>
#include "json_wrapper.h"
#include "file_system.h"
#include "profile.h"
#include "report.h"
#include "special_events.h"


class CBloon {
public:
  unsigned GetTypeFlag() const;     // 0x779c60
  char pad0[0x27d];
  unsigned char flags27d;
};

struct AchievementValue {
  std::string id;
  float value;                      // +0x18
};

class CProfileControl {
public:
  void SaveNow(CFileSystem *files, EventBus *bus);   // 0x7f5b30
  void Request(int u) {
    requested = true;
    urgency = std::max(urgency, u);
  }
  char pad0[8];
  bool requested;                   // +0x8
  char pad9[0x3f];
  int urgency;                      // +0x48
};

class CTouchInput {
public:
  bool HasMouse() const;            // 0xbcb8c0, a guess
};
static CTouchInput *Input(const GameSystems *systems) { return *(CTouchInput *const *)((const char *)systems + 0x18); }

void CPlayerProfile::SetSystems(GameSystems *s) {
  systems = s;
  for (std::vector<CCity>::iterator it = cities.begin(); it != cities.end(); ++it) it->systems = s;
}

void CPlayerProfile::AddCity() {
  cities.push_back(CCity());
  cities.back().systems = systems;
  cities.back().SetProfile(systems->files, this);
  cities.back().terrainVersion = 1;
}

bool CPlayerProfile::Load(CFile *file, bool now) {
  if (!file) return false;
  std::string text;
  file->ReadAll(text);
  return Load(text, now);
}

void CPlayerProfile::Save(int urgency) {
  if (!systems->online130->GetFlags().offline && !systems->online130->GetFlags().d) control->Request(urgency);
}

void CPlayerProfile::SaveNow() {
  if (locks == 0) control->SaveNow(systems->files, systems->bus);
}

void CPlayerProfile::SetUser(const std::string &u, int kind) {
  if (user != u || userKind != kind) synced = false;
  user = u;
  userKind = kind;
}

void CPlayerProfile::SetId(const std::string &i) {
  if (id != i) synced = false;
  id = i;
}

bool CPlayerProfile::HasFile() const {
  CFileSystem *files = systems->files;
  return files->Exists(FilePath(), userKind == 1 ? systems->files->otherUserPolicy : systems->files->userPolicy);
}

boost::shared_ptr<CPlayerProfile::SPlayerProfileLock> CPlayerProfile::Lock() {
  return boost::make_shared<SPlayerProfileLock>(this);
}

bool CPlayerProfile::NeedsSave() const { return control->requested; }

int CPlayerProfile::SwitchInputKind() {
  int old = inputKind;
  bool mouse = Input(systems)->HasMouse();
  if (old == 0) {
    inputKind = mouse ? 2 : 1;
    return GetInputKind();
  }
  inputKind = 0;
  return GetInputKind();
}

int CPlayerProfile::GetInputKind() const {
  if (inputKind == 0) return 0;
  return Input(systems)->HasMouse() ? 2 : 1;
}

void CPlayerProfile::AddPurchase(const std::string &item) { purchases.push_back(item); }
bool CPlayerProfile::HasPurchase() const { return !purchases.empty(); }
const std::string &CPlayerProfile::NextPurchase() const { return purchases.front(); }
void CPlayerProfile::RemovePurchase() {
  if (!purchases.empty()) purchases.erase(purchases.begin());
}

void CPlayerProfile::AddUnlock(const std::string &item) { unlocks.insert(item); }
bool CPlayerProfile::HasUnlock(const std::string &item) const { return unlocks.find(item) != unlocks.end(); }

void CPlayerProfile::AddStoredBuildings(unsigned id, int count) {
  std::map<unsigned, ObfuscatedUInt>::iterator it = storedBuildings.find(id);
  if (it != storedBuildings.end())
    it->second += count;
  else
    storedBuildings.insert(std::make_pair(id, ObfuscatedUInt(count)));
}

void CPlayerProfile::RemoveStoredBuildings(unsigned id, unsigned count) {
  std::map<unsigned, ObfuscatedUInt>::iterator it = storedBuildings.find(id);
  if (it != storedBuildings.end()) {
    if (it->second.Get() <= count)
      storedBuildings.erase(it);
    else
      it->second -= count;
  }
}

// Sets the first entry that has another id, so there is never more than one other id in the list.
#define ID_NAMES(list, SetName, CountName, HasName)                                    \
  void CPlayerProfile::SetName(unsigned day, const std::string &name) {                \
    for (unsigned i = 0; i < list.days.size(); ++i) {                                  \
      if (list.days[i] != day) {                                                       \
        list.days[i] = day;                                                            \
        list.names[i] = name;                                                          \
        return;                                                                        \
      }                                                                                \
    }                                                                                  \
    list.days.push_back(day);                                                          \
    list.names.push_back(name);                                                        \
  }                                                                                    \
  int CPlayerProfile::CountName(unsigned day) const {                                  \
    int n = 0;                                                                         \
    for (unsigned i = 0; i < list.days.size(); ++i)                                    \
      if (list.days[i] == day) ++n;                                                    \
    return n;                                                                          \
  }                                                                                    \
  bool CPlayerProfile::HasName(unsigned day, const std::string &name) const {          \
    for (unsigned i = 0; i < list.days.size(); ++i)                                    \
      if (list.days[i] == day && list.names[i] == name) return true;                   \
    return false;                                                                      \
  }
ID_NAMES(crateRequests, SetCrateRequest, CountCrateRequests, HasCrateRequest)
ID_NAMES(cratesSent, SetCrateSent, CountCratesSent, HasCrateSent)
ID_NAMES(giftsSent, SetGiftSent, CountGiftsSent, HasGiftSent)

void CPlayerProfile::ClearGiftsSent() {
  giftsSent.days.clear();
  giftsSent.names.clear();
}

bool CPlayerProfile::SpendBloonstones(const unsigned &amount, const std::string &type, const std::string &on,
                                      const std::string &from) {
  if (amount == 0) return true;
  if (bloonstones.Get() < amount) return false;
  bloonstones -= amount;
  systems->bus->Post(new CBloonstonesUpdated());
  Reporter::Get()->Send(ReportEvent("usedBloonstones") << "amount_used" << amount << "use_type" << type << "used_from" << from
                                                       << "used_on" << on << "city_level" << CityLevel() << "city_index"
                                                       << currentCity,
                        1, 0, 2);
  CountSpending(amount, type, ServerClock::Get()->Now());
  return true;
}

void CPlayerProfile::CountSpending(unsigned amount, const std::string &on, long time) {
  if (systems->online->EventsActive() == 0) return;
  CSpecialEvents::SpecialEvent *active =
      SpecialEventManager::Get()->FindActive(kFestivalBloonstones, ServerClock::Get()->Now());
  const BMCSpecialEvents::MiniPrefabEvent *event = dynamic_cast<const BMCSpecialEvents::MiniPrefabEvent *>(active);
  if (event && (int)CurrentCity().level.Get() >= event->minLevel) {
    festivalSpent += amount;
    festivalSpentAncient += amount;
    GiveFestivalPacks();
    festivalEvent = event->name;
  }
  std::rotate(spendings.rbegin(), spendings.rbegin() + 1, spendings.rend());
  Spending &last = spendings[0];
  last.amount = amount;
  last.time = time;
  last.on = on;
}

void CPlayerProfile::GiveFestivalPacks() {
  CSpecialEvents::SpecialEvent *active =
      SpecialEventManager::Get()->FindActive(kFestivalBloonstones, ServerClock::Get()->Now());
  const BMCSpecialEvents::FestivalBloonstonePrefabEvent *event =
      dynamic_cast<const BMCSpecialEvents::FestivalBloonstonePrefabEvent *>(active);
  if (!event || (int)CurrentCity().level.Get() < event->minLevel) return;
  BMCSpecialEvents::FestivalBloonstonePrefabEvent::Costs costs = event->GetCosts();
  int count = (int)festivalSpent.Get() / costs.pack;
  int ancient = (int)festivalSpentAncient.Get() / costs.ancientPack;
  if (count != 0) {
    festivalSpent.Set(festivalSpent.Get() % costs.pack);
    Reporter::Get()->Send(ReportEvent("miniEventReward") << "eventType" << active->id << "reward" << "mkPack", 1, 0, 2);
  }
  if (ancient != 0) {
    festivalSpentAncient.Set(festivalSpentAncient.Get() % costs.ancientPack);
    Reporter::Get()->Send(ReportEvent("miniEventReward") << "eventType" << active->id << "reward" << "mkPackAncient", 1, 0, 2);
  }
  packs += count;
  ancientPacks += ancient;
  if (count + ancient > 0) systems->bus->Post(new CShowBloonstoneEventRewardPanel());
}

void CPlayerProfile::AddEventCurrency(int amount) {
  eventCurrency += amount;
  systems->bus->Post(new CEventCurrencyUpdated());
}

bool CPlayerProfile::SpendEventCurrency(unsigned amount) {
  if (amount == 0) return true;
  if (eventCurrency.Get() < amount) return false;
  eventCurrency -= amount;
  systems->bus->Post(new CEventCurrencyUpdated());
  return true;
}

bool CPlayerProfile::SpendCrates(const unsigned &amount) {
  if (amount == 0) return true;
  if (crates.Get() < amount) return false;
  crates -= amount;
  return true;
}

bool CPlayerProfile::IsAchievementViewed(const std::string &id) const {
  return std::find(viewedAchievements.begin(), viewedAchievements.end(), id) != viewedAchievements.end();
}

void CPlayerProfile::SetAchievementViewed(const std::string &id, bool done) {
  std::vector<std::string>::iterator it = std::find(viewedAchievements.begin(), viewedAchievements.end(), id);
  if (done) {
    if (it == viewedAchievements.end()) viewedAchievements.push_back(id);
  } else if (it != viewedAchievements.end()) {
    viewedAchievements.erase(it);
  }
}

void CPlayerProfile::CountPop(const CBloon *bloon) {
  switch ((int)bloon->GetTypeFlag()) {
  case 0x4000: ++popsZOMG; break;
  case 0x8000: ++popsDDT; break;
  case 0x1000: ++popsMOAB; break;
  case 0x2000: ++popsBFB; break;
  case 0x800: ++popsCeramic; break;
  case 0x200: ++popsLead; break;
  }
  if (bloon->flags27d & 4) ++popsCamo;
  ++pops;
}

void CPlayerProfile::CountMvMSent(bool ranked) {
  ++sentAttacks;
  if (ranked) ++sentRevenge;
}

void CPlayerProfile::CountMvMEnd(bool ranked, bool won, bool streak, int honor) {
  if (won) {
    ++wonAttacks;
    if (ranked) ++wonRevenge;
    if (streak) {
      ++attackStreak;
      if (attackStreak > bestAttackStreak) bestAttackStreak = attackStreak;
    }
  } else if (streak) {
    attackStreak = 0;
  }
  honorPillaged += honor;
}

void CPlayerProfile::CountDefense(bool won) {
  if (won) {
    ++defensesWon;
    ++defenseStreak;
    if (defenseStreak > bestDefenseStreak) bestDefenseStreak = defenseStreak;
  } else {
    defenseStreak = 0;
  }
}

void CPlayerProfile::SetAchievementValue(const AchievementValue &v) { achievements[v.id] = v.value; }
