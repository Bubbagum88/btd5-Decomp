// The towers of a battle.
// MATCH 0x43e13c _GLOBAL__sub_I_TowerManager.cpp
// MATCH 0x43ed64 _ZN13CTowerManager3AddEP10CBaseTower
// MATCH 0x43ee94 _ZNK13CTowerManager5GetAtE4Vec2bb
// MATCH 0x43f068 _ZNK13CTowerManager4IsAtE4Vec2P10CBaseTowerRfff
// MATCH 0x43f294 _ZN13CTowerManager7OverlapEPK10CBaseTowerS2_
// MATCH 0x43f4ac _ZNK13CTowerManager7IsTakenEPK10CBaseTower
// MATCH 0x43f558 _ZN13CTowerManager10HideRangesEv
// MATCH 0x43f594 _ZN13CTowerManager10AddPassiveEP10CBaseTower
// MATCH 0x43f6a4 _ZN13CTowerManager8AddLaterEP10CBaseTower
// MATCH 0x43f7b4 _ZN13CTowerManager5BuildEP10CBaseTowerf
// MATCH 0x43f9ec _ZN13CTowerManager12ClearPassiveEv
// MATCH 0x43f9f8 _ZN13CTowerManager13RemovePassiveEP10CBaseTower
// MATCH 0x43fa68 _ZN13CTowerManager5ClearEv
// MATCH 0x43fbbc _ZN13CTowerManager4DrawEv
// MATCH 0x43fc84 _ZNK13CTowerManager5MergeERK18CTowerStatModifierS2_
// MATCH 0x44026c _ZN13CTowerManager15UpdateModifiersEP10CBaseTower
// MATCH 0x4403dc _ZN13CTowerManager6UpdateERKf
// MATCH 0x440a44 _ZN13CTowerManager10SortTowersEv
// MATCH 0x440a60 _ZNK13CTowerManager4FindEi
// MATCH 0x440a8c _ZNK13CTowerManager10FindToComeEi
// MATCH 0x440abc _ZN13CTowerManager7OnTouchEPvRK10TouchEvent
// MATCH 0x440c94 _ZNK13CTowerManager9GetInAreaE4Vec2ffRNSt6__ndk16vectorIP10CBaseTowerNS1_9allocatorIS4_EEEE
// MATCH 0x440e48 _ZNK13CTowerManager10GetInRangeE4Vec2fRNSt6__ndk16vectorIP10CBaseTowerNS1_9allocatorIS4_EEEE
// MATCH 0x440fd4 _ZNK13CTowerManager9GetByCostERNSt6__ndk16vectorIP10CBaseTowerNS0_9allocatorIS3_EEEE
// MATCH 0x441010 _ZN13CTowerManager7UpgradeEP10CBaseTowerjb
// MATCH 0x441360 _ZN13CTowerManager10AddTowerXPEmj
// MATCH 0x441480 _ZN13CTowerManager7ShareXPEij
// MATCH 0x44178c _ZN13CTowerManager10LoadSoundsEv
// MATCH 0x441914 _ZN13CTowerManager13PlaySellSoundEv
// MATCH 0x44192c _ZN13CTowerManager14PlayPlaceSoundEv
// MATCH 0x441944 _ZNK13CTowerManager5CountEv
// MATCH 0x441998 _ZNK13CTowerManager5CountERKm
// MATCH 0x4419f0 _ZNK13CTowerManager17GetHighestUpgradeEv
// MATCH 0x4419f8 _ZN13CTowerManager14CollectNetSyncER11NetSyncList
// MATCH 0x441a6c _ZN13CTowerManagerD0Ev
// MATCH 0x441a84 _ZN18CTowerSpawnedEventD0Ev
// MATCH 0x441a88 _ZN18CTowerRemovedEventD0Ev
// MATCH 0x441a8c _ZN19CTowerUpgradedEventD0Ev
// MATCH 0x441a90 _ZNSt6__ndk16vectorIP10CBaseTowerNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x441c00 _ZNSt6__ndk16__sortIR9WorthMorePP10CBaseTowerEEvT0_S6_T_
// MATCH 0x4422a8 _ZNSt6__ndk17__sort5IR9WorthMorePP10CBaseTowerEEjT0_S6_S6_S6_S6_T_
// MATCH 0x4424f4 _ZNSt6__ndk127__insertion_sort_incompleteIR9WorthMorePP10CBaseTowerEEbT0_S6_T_
// MATCH 0x4428b4 _ZNSt6__ndk16__sortIR9ActsFirstPP10CBaseTowerEEvT0_S6_T_
// MATCH 0x443130 _ZNSt6__ndk17__sort3IR9ActsFirstPP10CBaseTowerEEjT0_S6_S6_T_
// MATCH 0x4434f4 _ZNSt6__ndk17__sort4IR9ActsFirstPP10CBaseTowerEEjT0_S6_S6_S6_T_
// MATCH 0x443748 _ZNSt6__ndk17__sort5IR9ActsFirstPP10CBaseTowerEEjT0_S6_S6_S6_S6_T_
// MATCH 0x443a54 _ZNSt6__ndk118__insertion_sort_3IR9ActsFirstPP10CBaseTowerEEvT0_S6_T_
// MATCH 0x443c60 _ZNSt6__ndk127__insertion_sort_incompleteIR9ActsFirstPP10CBaseTowerEEbT0_S6_T_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "../constants/effect_names.h"
#include "math_helper.h"
#include "status_effect.h"
#include "tower_manager.h"
#include "aircraft.h"
#include "map.h"
#include "player_profile.h"
#include "weapon_task.h"
#include <algorithm>
#include <time.h>

// Towers that others can stand on act first, then from left to right.
// Portable lakes and pontoons come first because others stand on them, then what is higher up on the screen.
static inline bool IsGround(const CBaseTower *t) {
  switch (t->type) {
  case 1ul << 28:
  case 1ul << 29:
  case 1ul << 30:
  case 1ul << 31:
    return true;
  }
  return false;
}
struct ActsFirst {
  bool operator()(const CBaseTower *a, const CBaseTower *b) const {
    if (a->type != b->type) {
      if (IsGround(a)) return true;
      if (IsGround(b)) return false;
    }
    return a->GetY() < b->GetY();
  }
};
struct WorthMore {
  bool operator()(const CBaseTower *a, const CBaseTower *b) const { return a->worth > b->worth; }
};

// What the clock gives to everything that moves.
struct GameTime {
  GameTime() : step(0), unknown8(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  operator const float &() const { return step; }
  float step;
  double unknown8;
  bool unknown10;
  time_t now;                         // +0x18
  long unknown20, unknown28;
};

void CTowerManager::Add(CBaseTower *t) {
  ObjectManager<CBaseTower *>::Add(t);
  all.push_back(t);
  t->Start();
  systems->events->Send(new CTowerSpawnedEvent(t));
}

CBaseTower *CTowerManager::GetAt(Vec2 at, bool passive, bool own) const {
  CBaseTower *best = 0;
  float distance = 1e37f, least = 1e37f;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i) {
    if (!passive && (*i)->showsRange) continue;
    if (own && (*i)->player != systems->mode->side) continue;
    if (IsAt(at, *i, distance, 1, 20) && distance < least) {
      best = *i;
      least = distance;
    }
  }
  return best;
}

bool CTowerManager::IsAt(Vec2 at, CBaseTower *t, float &distance, float scale, float extra) const {
  if (t->isRound) {
    if (IsInCircle(at, t->radius * scale + extra, t->GetPosition())) {
      distance = (at - t->GetPosition()).LengthSquared();
      return true;
    }
  } else {
      PlaceRect p = t->GetPlace();
      float right = p.x + p.width;
    std::vector<Vec2> points;
    if ((at.x > p.x && at.x < right && at.y > p.y && at.y < p.y + p.height) ||
        LineMeetsCircle(Vec2(p.x, p.y), Vec2(right, p.y), true, at, extra, points) ||
        LineMeetsCircle(Vec2(p.x, p.y), Vec2(p.x, p.y + p.height), true, at, extra, points) ||
        LineMeetsCircle(Vec2(right, p.y), Vec2(right, p.y + p.height), true, at, extra, points) ||
        LineMeetsCircle(Vec2(p.x, p.y + p.height), Vec2(right, p.y + p.height), true, at, extra, points)) {
      distance = (at - t->GetPosition()).LengthSquared();
      return true;
    }
  }
  return false;
}

bool CTowerManager::Overlap(const CBaseTower *a, const CBaseTower *b) {
  bool aRound = a->isRound, bRound = b->isRound;
  if (aRound && bRound) {
    if (CirclesOverlap(a->GetPosition(), a->GetPlacementRadius(), b->GetPosition(), b->GetPlacementRadius())) return true;
  } else if (aRound) {
    AABoundingBox2D box(b->GetPlace());
    BoundingCircle2D circle(a->GetX(), a->GetY(), a->GetPlacementRadius());
    if (BoxMeetsCircle(box, circle)) return true;
  } else if (bRound) {
    AABoundingBox2D box(a->GetPlace());
    BoundingCircle2D circle(b->GetX(), b->GetY(), b->GetPlacementRadius());
    if (BoxMeetsCircle(box, circle)) return true;
  } else {
    AABoundingBox2D first(a->GetPlace());
    AABoundingBox2D second(b->GetPlace());
    if (first.Meets(second)) return true;
  }
  return false;
}

bool CTowerManager::IsTaken(const CBaseTower *t) const {
  if (t->ground.track) return false;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i)
    if (*i != t && !(*i)->ignoredByOthers && Overlap(t, *i)) return true;
  for (std::vector<TowerToCome>::const_iterator i = toCome.begin(); i != toCome.end(); ++i)
    if (i->tower != t && !i->tower->ignoredByOthers && Overlap(t, i->tower)) return true;
  return false;
}

void CTowerManager::HideRanges() {
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->ShowRange(false);
}
void CTowerManager::AddPassive(CBaseTower *t) { passive.push_back(t); }
void CTowerManager::AddLater(CBaseTower *t) { later.push_back(t); }

void CTowerManager::Build(CBaseTower *t, float until) {
  if (!t) return;
  if (showsTimers) {
    CSpinner *spinner = new CSpinner(systems->textures->GetSpriteInfoPtr("in_game_hud", "building_animation"), 0.05f, 30);
    CBaseTower *on = t;
    if (!t->made.empty()) on = t->made[0];
    on->timer = spinner;
  }
  toCome.push_back(TowerToCome(until, t));
}

void CTowerManager::ClearPassive() { passive.clear(); }
void CTowerManager::RemovePassive(CBaseTower *t) {
  std::vector<CBaseTower *>::iterator i = std::find(passive.begin(), passive.end(), t);
  if (i != passive.end()) passive.erase(i);
}

void CTowerManager::Clear() {
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->RemoveUser();
  objects.clear();
  passive.clear();
  for (unsigned i = 0; i < toCome.size(); ++i) {
    if (toCome[i].tower) toCome[i].tower->RemoveTimer();
    delete toCome[i].tower;
  }
  toCome.clear();
  DeleteRemoved();
}

void CTowerManager::Draw() {
  for (std::vector<CBaseTower *>::iterator i = objects.begin(), end = objects.end(); i != end; ++i)
    if ((*i)->showsRange) (*i)->DrawRange();
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Draw();
  for (unsigned i = 0; i < toCome.size(); ++i) toCome[i].tower->Draw();
  if (touched) touched->Draw();
  for (std::vector<CBaseTower *>::iterator i = passive.begin(), end = passive.end(); i != end; ++i) {
    (*i)->DrawRange();
    (*i)->Draw();
  }
}

CTowerStatModifier CTowerManager::Merge(const CTowerStatModifier &a, const CTowerStatModifier &b) const {
  CTowerStatModifier m;
  // How far each changes a value of 100. Less than a hundredth doesn't count.
  float costA = Abs(a.GetCost(100) - 100);
  float targetRangeA = Abs(a.GetTargetRange(100) - 100);
  float fireDelayA = Abs(a.GetFireDelay(100) - 100);
  float cooldownA = Abs(a.GetCooldown(100) - 100);
  float abilityCooldownA = Abs(a.GetAbilityCooldown(100) - 100);
  float cashPerPopA = Abs(a.GetCashPerPop(100) - 100);
  float poppingPowerA = Abs(float(a.GetPoppingPower(100) - 100));
  bool camoA = a.canTargetCamo.present;
  bool popAllA = a.canPopAllBloons.present;
  float costB = Abs(b.GetCost(100) - 100);
  float targetRangeB = Abs(b.GetTargetRange(100) - 100);
  float fireDelayB = Abs(b.GetFireDelay(100) - 100);
  float cooldownB = Abs(b.GetCooldown(100) - 100);
  float abilityCooldownB = Abs(b.GetAbilityCooldown(100) - 100);
  float cashPerPopB = Abs(b.GetCashPerPop(100) - 100);
  float poppingPowerB = Abs(float(b.GetPoppingPower(100) - 100));
  if (costA > 0.01f || costB > 0.01f) m.cost = (costA > 0.01f ? a : b).cost;
  if (targetRangeA > 0.01f || targetRangeB > 0.01f) m.targetRange = (targetRangeA > 0.01f ? a : b).targetRange;
  if (fireDelayA > 0.01f || fireDelayB > 0.01f) m.fireDelay = (fireDelayA > 0.01f ? a : b).fireDelay;
  if (cooldownA > 0.01f || cooldownB > 0.01f) m.cooldown = (cooldownA > 0.01f ? a : b).cooldown;
  if (abilityCooldownA > 0.01f || abilityCooldownB > 0.01f) m.abilityCooldown = (abilityCooldownA > 0.01f ? a : b).abilityCooldown;
  if (cashPerPopA > 0.01f || cashPerPopB > 0.01f) m.cashPerPop = (cashPerPopA > 0.01f ? a : b).cashPerPop;
  if (poppingPowerA > 0.01f || poppingPowerB > 0.01f) m.poppingPower = (poppingPowerA > 0.01f ? a : b).poppingPower;
  if (camoA) m.canTargetCamo = a.canTargetCamo;
  else if (b.canTargetCamo.present) m.canTargetCamo = b.canTargetCamo;
  if (popAllA) m.canPopAllBloons = a.canPopAllBloons;
  else if (b.canPopAllBloons.present) m.canPopAllBloons = b.canPopAllBloons;
  return m;
}

void CTowerManager::UpdateModifiers(CBaseTower *t) {
  t->modifiers.Clear(0);
  CTowerStatModifier m;
  CWeaponTaskManager *tasks = systems->tasks;
  CBaseTower *at = t;
  unsigned n = tasks->objects.size();
  if (t->isAircraft) at = t->GetBase();
  for (unsigned i = 0; i < n; ++i) {
    CApplyTowerModifierTask *task = dynamic_cast<CApplyTowerModifierTask *>(tasks->objects[i]);
    if (task && !task->done && task->Reaches(at) && task->list == 0) m = Merge(m, task->modifier);
  }
  if (n) t->modifiers.Add(m, 0);
  t->changed = false;
}

void CTowerManager::Update(const float &dt) {
  bool sort = false;
  for (unsigned i = 0; i < toCome.size();) {
    if (toCome[i].time >= 0 && toCome[i].time <= systems->mode->time) {
      Add(toCome[i].tower);
      if (toCome[i].tower) toCome[i].tower->RemoveTimer();
      if (!toCome[i].tower->made.empty()) {
        for (unsigned j = 0; j < toCome[i].tower->made.size(); ++j) {
          systems->aircraft->Add(toCome[i].tower->made[j]);
          systems->aircraft->RemoveToCome(toCome[i].tower->made[j]);
        }
      }
      toCome.erase(toCome.begin() + i);
      sort = true;
    } else if (toCome[i].tower->removed) {
      systems->events->Send(new CTowerRemovedEvent(toCome[i].tower));
      if (toCome[i].tower) toCome[i].tower->RemoveTimer();
      if (!toCome[i].tower->made.empty()) {
        for (unsigned j = 0; j < toCome[i].tower->made.size(); ++j)
          systems->aircraft->RemoveToCome(toCome[i].tower->made[j]);
      }
      toCome[i].tower->OnRemoved();
      delete toCome[i].tower;
      toCome.erase(toCome.begin() + i);
    } else {
      toCome[i].tower->UpdateTimer(dt);
      ++i;
    }
  }
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end();) {
    CBaseTower *t = *i;
    if (t->changed) UpdateModifiers(t);
    t->Update(dt);
    if (t->removed) {
      systems->events->Send(new CTowerRemovedEvent(t));
      t->RemoveUser();
      t->OnRemoved();
      i = objects.erase(i);
    } else {
      ++i;
    }
  }
  DeleteRemoved();
  bool add = changed;
  changed = false;
  for (unsigned i = 0, n = later.size(); i < n; ++i) {
    if (add) Add(later[i]);
    if (later[i]->changed) UpdateModifiers(later[i]);
  }
  if (add) {
    later.clear();
    sort = true;
  }
  for (unsigned i = 0, n = passive.size(); i < n; ++i)
    if (passive[i]->changed) UpdateModifiers(passive[i]);
  if (sort) SortTowers();
}

void CTowerManager::SortTowers() { std::sort(objects.begin(), objects.end(), ActsFirst()); }

CBaseTower *CTowerManager::Find(int id) const {
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i)
    if ((*i)->towerId == id) return *i;
  return 0;
}
CBaseTower *CTowerManager::FindToCome(int id) const {
  for (std::vector<TowerToCome>::const_iterator i = toCome.begin(); i != toCome.end(); ++i)
    if (i->tower->towerId == id) return i->tower;
  return 0;
}

void CTowerManager::OnTouch(void *unknown, const TouchEvent &event) {
  Vec2 at = event.input->GetPosition(0, 1);
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Highlight(false);
  if (event.input->IsState(0, 4)) {
    at = event.input->GetPosition(0, 2);
    touched = GetAt(at, true, true);
    if (touched) touched->Highlight(true);
  }
  if (systems->map->IsOutside(at, 1)) return;
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) {
    float distance;
    if ((*i)->player == systems->mode->side && (*i)->targetMode == 0x80 && !IsAt(at, *i, distance, 1, 20))
      (*i)->SetAim(at);
  }
}

void CTowerManager::GetInArea(Vec2 at, float width, float height, std::vector<CBaseTower *> &out) const {
  float w = width * 0.5f, h = height * 0.5f;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i) {
    // The original forgets to take `at` off, so this only finds towers near the top left corner.
    Vec2 d = (*i)->GetPosition();
    if (Abs((double)d.x) <= w && Abs((double)d.y) <= h && filter.Accepts(*i)) out.push_back(*i);
  }
}
void CTowerManager::GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const {
  float most = radius * radius;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i)
    if (((*i)->GetPosition() - at).LengthSquared() < most && filter.Accepts(*i)) out.push_back(*i);
}

void CTowerManager::GetByCost(std::vector<CBaseTower *> &out) const {
  out = objects;
  std::sort(out.begin(), out.end(), WorthMore());
}

void CTowerManager::Upgrade(CBaseTower *t, unsigned path, bool paid) {
  CTowerFactory *factory = systems->towerTypes;
  TowerInfo *info = factory->GetInfoByType(t->type);
  unsigned level = path == 0 ? t->upgrades[0] : t->upgrades[1];
  if (!factory->ApplyUpgrade(info, t, UpgradeChoice(path, level), path)) return;
  t->CountUpgrade(path);
  factory->SetSprite(t, info);
  if (paid) t->worth += systems->rules->GetUpgradePrice(t, info->upgradeCosts[path][level]);
  systems->events->Send(new CTowerUpgradedEvent(t));
  t->Update(GameTime());
  t->EnableWeapons();
  t->Announce();
  t->FireHeldWeapons(false);
  for (unsigned i = 0, n = t->made.size(); i < n; ++i) {
    t->made.at(i)->EnableWeapons();
    t->made.at(i)->Announce();
    t->made.at(i)->FireHeldWeapons(false);
  }
  C_GameSFXManager::Get()->Play(upgradeSound);
  if (t->type == 1ul << 23 && t->player == systems->mode->side &&
      std::find(t->targetModes.begin(), t->targetModes.end(), 0x400) != t->targetModes.end())
    systems->events->Send(new CTipPopupEvent(11, 0x8000));
  for (unsigned i = 0; i < t->weapons.size(); ++i) {
    CWeaponSlot *slot = t->weapons[i];
    if (slot && slot->GetWeapon() && slot->IsEnabled() && slot->GetWeapon()->manual && t->player == systems->mode->side &&
        t->type != 1ul << 34 && t->type != 1ul << 35)
      systems->events->Send(new CTipPopupEvent(11, 0x100));
  }
  unsigned most = unsigned(t->upgrades[0]) > unsigned(t->upgrades[1]) ? t->upgrades[0] : t->upgrades[1];
  if (most > highestUpgrade) highestUpgrade = most;
}

// A Pro tower's experience counts for the normal one. With enough of it the Pro version is unlocked.
void CTowerManager::AddTowerXP(unsigned long type, unsigned xp) {
  if (systems->towerTypes->IsPro(type)) type = systems->towerTypes->GetNonProVersion(type);
  TowerInfo *info = systems->towerTypes->GetInfoByType(type);
  if (systems->profile->GetTowerXP(type) >= info->levelXP[1]) return;
  systems->profile->AddTowerXP(type, xp);
  if (systems->profile->GetTowerXP(type) >= info->levelXP[1]) {
    unsigned long pro = systems->towerTypes->GetProVersion(type);
    systems->profile->UnlockTower(type, pro);
    systems->events->Send(new CTowerLeveledUpEvent(pro, 0, 0));
  }
}

// Experience of a round goes to the player's towers by what was paid for them.
void CTowerManager::ShareXP(int round, unsigned xp) {
  std::map<unsigned, float> spent;
  float all = 0;
  for (unsigned i = 0; i < objects.size(); ++i) {
    if (objects[i]->player == systems->mode->side) {
      unsigned long type = objects[i]->type;
      float worth = objects[i]->worth;
      all += worth;
      if (spent.count(type) == 0)
        spent[type] = worth;
      else
        spent[type] += worth;
    }
  }
  if (all == 0) return;
  float scale = round >= 70 ? 0.3f : 1.0f;
  for (std::map<unsigned, float>::iterator i = spent.begin(); i != spent.end(); ++i)
    systems->profile->AddTowerXP(i->first, scale * xp * (i->second / all));
}

void CTowerManager::LoadSounds() {
  placeSound = C_GameSFXManager::Get()->Find("TOWER_PLACE");
  sellSound = C_GameSFXManager::Get()->Find("TOWER_SELL");
  upgradeSound = C_GameSFXManager::Get()->Find("TOWER_UPGRADE");
  levelUpSound = C_GameSFXManager::Get()->Find("TOWER_LEVEL_UP");
}

void CTowerManager::PlaySellSound() { C_GameSFXManager::Get()->Play(sellSound); }
void CTowerManager::PlayPlaceSound() { C_GameSFXManager::Get()->Play(placeSound); }

int CTowerManager::Count() const {
  int n = 0;
  for (unsigned i = 0; i < objects.size(); ++i) {
    CBaseTower *t = objects[i];
    if (t && t->users > 0 && !t->source) ++n;
  }
  return n;
}

int CTowerManager::Count(const unsigned long &type) const {
  int n = 0;
  for (unsigned i = 0; i < objects.size(); ++i) {
    CBaseTower *t = objects[i];
    if (t && t->users > 0 && t->type == type) ++n;
  }
  return n;
}

unsigned CTowerManager::GetHighestUpgrade() const { return highestUpgrade; }

void CTowerManager::CollectNetSync(NetSyncList &out) {
  for (unsigned i = 0; i < objects.size(); ++i)
    if (objects[i]->player == systems->mode->side) objects[i]->SendAim(out);
}
