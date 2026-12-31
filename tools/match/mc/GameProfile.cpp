// The state of a battle.
// MATCH 0x7eed8c _ZN12CGameProfileC2EP13BattleSystems
// MATCH 0x7ef484 _ZN12CGameProfileD2Ev
// MATCH 0x7ef5a4 _ZNK12CGameProfile13GetFreeTowersEm
// MATCH 0x7ef60c _ZN12CGameProfile12AddFreeTowerEm
// MATCH 0x7ef9e8 _ZN12CGameProfile11CountPlacedEm
// MATCH 0x7efdc0 _ZN12CGameProfile5CountEj
// MATCH 0x7f3a34 _ZN12CGameProfile7AddTimeERKf
// MATCH 0x7f45dc _ZN12CGameProfile10SpendMoneyEd
// MATCH 0x7f469c _ZN12CGameProfile13TakeFreeTowerEm
// MATCH 0x7f482c _ZN12CGameProfile9TakeCrateEv
// MATCH 0x7ef2f0 _ZN10ObfuscatedIdEC2ERKdPKc
// MATCH 0x7f3954 _ZNK12CGameProfile14GetAllowedTypeERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7f3c18 _ZN12CGameProfile5StartERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_iiiRK10SGameSetupb
// MATCH 0x6e9048 _ZN8OpponentD2Ev
#include <algorithm>
#include "events.h"
#include "game_event.h"
#include "game_profile.h"
#include "game_setup.h"
#include "profile.h"
#include "status_effect.h"
#include "tower_manager.h"

CGameProfile::CGameProfile(BattleSystems *s)
    : systems(s), loaded(false), time(0), counts(true), version(s->online->version), unknown28(""), unknown40(""), unknown58(""), unknown70(0), kind(4), unknown78(6), health(0),
      unknown8c(0), money(0.0, "Player Money"), startRound(0), crates(0), paused(false), unknown198(false),
      unknown199(false), side(0),
      unknown1d8("") {
  std::fill(counts110, counts110 + 20, 0);
}

CGameProfile::~CGameProfile() { side = 0; }

int CGameProfile::GetFreeTowers(unsigned long type) const {
  std::map<unsigned long, ObfuscatedUInt>::const_iterator it = freeTowers.find(type);
  if (it != freeTowers.end()) return it->second.Get();
  return 0;
}

void CGameProfile::AddFreeTower(unsigned long type) {
  std::map<unsigned long, ObfuscatedUInt>::iterator it = freeTowers.find(type);
  if (it != freeTowers.end())
    it->second += 1;
  else
    freeTowers.insert(std::pair<const unsigned long, ObfuscatedUInt>(type, ObfuscatedUInt(1)));
}

void CGameProfile::CountPlaced(unsigned long type) {
  std::map<unsigned long, ObfuscatedUInt>::iterator it = placedTowers.find(type);
  if (it != placedTowers.end())
    it->second += 1;
  else
    placedTowers.insert(std::pair<const unsigned long, ObfuscatedUInt>(type, ObfuscatedUInt(1)));
}

void CGameProfile::Count(unsigned what) { ++counts110[what]; }

void CGameProfile::AddTime(const float &dt) {
  if (counts) time += dt;
}

void CGameProfile::SpendMoney(double amount) {
  if (!(money.Get() < amount))
    money.Set(money.Get() - amount);
  else
    money.Set(0);
  systems->events->Send((IEvent *)new CMoneyUpdatedEvent(money.Get()));
}

bool CGameProfile::TakeFreeTower(unsigned long type) {
  std::map<unsigned long, ObfuscatedUInt>::iterator it = freeTowers.find(type);
  if (it != freeTowers.end() && it->second.Get() != 0) {
    it->second -= 1;
    return true;
  }
  return false;
}

bool CGameProfile::TakeCrate() {
  if (crates.Get() > 0) {
    crates -= 1;
    return true;
  }
  return false;
}

unsigned long CGameProfile::GetAllowedType(const std::string &name) const {
  unsigned long type = systems->towerTypes->Find(0, name);
  if (systems->towerTypes->IsPro(type)) {
    unsigned long normal = systems->towerTypes->GetNonProVersion(type);
    STowerInfo *info = systems->towerTypes->GetDefinition(normal);
    if (info) return systems->profile->CurrentCity().TowerXP(normal) < info->levels[0][0].second.Get() ? normal : type;
  }
  return type;
}

void CGameProfile::Start(const std::string &a, const std::string &b, const std::string &c, int d, int e, int k, const SGameSetup &setup,
                         bool f) {
  time = 0;
  unknown58 = a;
  unknown28 = b;
  unknown40 = c;
  kind = k;
  unknown70 = d;
  unknown78 = e;
  if (!loaded) {
    health.Set(setup.health);
    unknown8c = 0;
    money.Set(setup.money + setup.bonusMoney);
    startRound.Set(setup.startRound);
    crates.Set(setup.cratesUsed);
  }
  unknown199 = f;
  if (!loaded) {
    placedTowers.clear();
    freeTowers.clear();
    for (size_t i = 0; i < setup.inventory.size(); ++i) {
      std::string name = systems->towerTypes->Name(0, setup.inventory[i].first);
      unsigned long type = GetAllowedType(name);
      unsigned count = setup.inventory[i].second;
      std::map<unsigned long, ObfuscatedUInt>::iterator it = freeTowers.find(type);
      if (it != freeTowers.end())
        it->second += count;
      else
        freeTowers.insert(std::pair<const unsigned long, ObfuscatedUInt>(type, ObfuscatedUInt(count)));
    }
    if (setup.extraTowers != 1) AddFreeTower(setup.extraTowers);
  }
}
