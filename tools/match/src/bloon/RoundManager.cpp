// The battle's round counter, and what specialty buildings give every so many rounds.
// MATCH 0x430b7c _GLOBAL__sub_I_RoundManager.cpp
// MATCH 0x4310c0 _ZN13CRoundManagerC2Ev
// MATCH 0x4310e4 _ZN13CRoundManagerD2Ev
// MATCH 0x4311a0 _ZN13CRoundManager5ClearEv
// MATCH 0x4312ac _ZNSt6__ndk13mapIjP11CRoundBonusNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEED2Ev
// MATCH 0x4312b4 _ZNK13CRoundManager6IsDoneEv
// MATCH 0x4312c8 _ZN13CRoundManager7AddFileERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x43142c _ZN13CRoundManager6UpdateERKf
// MATCH 0x43144c _ZN13CRoundManager5BeginEb
// MATCH 0x4314e4 _ZN13CRoundManager10SetBonusesEb
// MATCH 0x431c64 _ZN13CRoundManager14ApplyFreeTowerEj
// MATCH 0x431e4c _ZN13CRoundManager12ApplyBonusesEj
// MATCH 0x431ef8 _ZN13CRoundManager9NextRoundEv
// MATCH 0x431f18 _ZN13CRoundManager10StartRoundERKi
// MATCH 0x432138 _ZNK13CRoundManager11GetDurationEv
// MATCH 0x43214c _ZNK13CRoundManager13GetBloonCountEv
// MATCH 0x432164 _ZN11CRoundBonusD0Ev
// MATCH 0x432168 _ZN18CRoundStartedEventD0Ev
// MATCH 0x43216c _ZNSt6__ndk16__treeINS_12__value_typeIjP11CRoundBonusEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// MATCH 0x36c790 _ZNSt6__ndk113__vector_baseINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "round_manager.h"
#include "round_factory.h"
#include "specialty.h"
#include "battle_state.h"
#include "events.h"

CRoundManager::CRoundManager()
    : current(0), round(0), bloonCount(0), duration(0), started(false) {}

CRoundManager::~CRoundManager() { Clear(); }

void CRoundManager::Clear() {
  if (current) {
    delete current;
    current = 0;
  }
  files.clear();
  started = false;
  for (std::map<unsigned, CRoundBonus *>::iterator i = bonuses.begin(); i != bonuses.end(); ++i)
    if (i->second) {
      delete i->second;
      i->second = 0;
    }
  bonuses.clear();
}

bool CRoundManager::IsDone() const { return current ? current->IsDone() : true; }

void CRoundManager::AddFile(const std::string &name) {
  for (size_t i = 0; i < files.size(); ++i)
    if (files[i] == name) return;
  files.push_back(name);
}

void CRoundManager::Update(const float &dt) {
  if (!systems->state->paused && current) current->Update(dt);
}

void CRoundManager::Begin(bool newGame) {
  systems->roundFactory->data->infos.clear();
  SetBonuses(newGame);
}

void CRoundManager::SetBonuses(bool newGame) {
  CGameProfile *profile = systems->profile;
  CSpecialtyFactory *specialties = systems->specialties;
  std::vector<std::string> names = profile->GetSpecialtyList();
  unsigned n = names.size();
  for (unsigned i = 0; i < n; ++i) {
    CSpecialtyInfo *info = specialties->GetInfo(names[i]);
    int level = profile->GetSpecialtyLevel(names[i]);
    const std::vector<SpecialtyEffect *> &effects = info->GetActiveEffects(level);
    unsigned m = effects.size();
    for (unsigned j = 0; j < m; ++j) {
      SpecialtyEffect *effect = effects[j];
      if (newGame) {
        unsigned count = effect->atStart.size();
        for (unsigned k = 0; k < count; ++k) effect->atStart[k]->Apply();
      }
      for (std::map<unsigned, CInventoryTowerRoundBonus *>::iterator b = effect->bonuses.begin(); b != effect->bonuses.end(); ++b)
        bonuses[b->first] = new CInventoryTowerRoundBonus(*b->second);
    }
  }
  if (systems->rules->freeTowersSecondRound) {
    int round = systems->rules->startRoundOffset;
    if (newGame) systems->state->AddFreeTower(2);
    round += 2;
    for (unsigned long tower = 4; tower < 1ul << 24; tower <<= 1) {
      if (tower == 0x80000 || tower == 0x100000) continue;
      freeTowers[round] = new CInventoryTowerRoundBonus(systems, tower, 1);
      round += 2;
    }
  }
}

void CRoundManager::ApplyFreeTower(unsigned round) {
  if (systems->rules->freeTowersSecondRound && !freeTowers.empty() && freeTowers[round]) freeTowers[round]->Apply();
}

void CRoundManager::ApplyBonuses(unsigned round) {
  for (std::map<unsigned, CRoundBonus *>::iterator i = bonuses.begin(); i != bonuses.end(); ++i)
    if (round % i->first == 0) i->second->Apply();
}

void CRoundManager::NextRound() { StartRound(round + 1); }

void CRoundManager::StartRound(const int &r) {
  if (r < 0) return;
  CRoundFactory *factory = systems->roundFactory;
  int which = 1 + systems->rules->roundStep * (r - 1);
  factory->round = which;
  CRound *next = 0;
  if (systems->state->mode == 1)
    next = factory->GenerateEndless();
  else {
    for (std::vector<std::string>::iterator i = files.begin(); files.end() != i && !next; ++i)
      next = factory->Make(*i, 0);
    if (!next) next = factory->GenerateFreeplay();
  }
  if (next) {
    if (current) delete current;
    current = next;
    round = r;
  } else {
    factory->round = which;
  }
  duration = current ? current->GetDuration() : 0;
  bloonCount = current ? current->spawnCount : 0;
  started = true;
  CRoundStartedEvent *event = new CRoundStartedEvent(round, duration);
  systems->events->Send(event);
}

float CRoundManager::GetDuration() const { return current ? current->GetDuration() : 0; }

int CRoundManager::GetBloonCount() const { return current ? current->spawnCount : 0; }
