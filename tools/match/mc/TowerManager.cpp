// The towers of a battle.
// MATCH 0x76d358 _ZN13CTowerManager3AddEP10CBaseTower
// MATCH 0x76d4f8 _ZNK13CTowerManager5GetAtE5CVec2b
// NEAR  0x76d65c _ZNK13CTowerManager4IsAtE5CVec2P10CBaseTowerffRf
// MATCH 0x76d900 _ZNK13CTowerManager7IsTakenEPK10CBaseTower
// MATCH 0x76db84 _ZN13CTowerManager10HideRangesEv
// MATCH 0x76dbc0 _ZN13CTowerManager10AddPassiveEP10CBaseTower
// MATCH 0x76dc08 _ZN13CTowerManager8AddLaterEP10CBaseTower
// MATCH 0x76dc50 _ZN13CTowerManager5BuildEP10CBaseTowerf
// MATCH 0x76ddd8 _ZN13CTowerManager12ClearPassiveEv
// MATCH 0x76de00 _ZN13CTowerManager13RemovePassiveEP10CBaseTower
// MATCH 0x76de90 _ZN13CTowerManager5ClearEv
// NEAR  0x76dfd4 _ZN13CTowerManager13DeleteRemovedEv
// MATCH 0x76e154 _ZN13CTowerManager4DrawEj
// MATCH 0x76e274 _ZNK13CTowerManager5MergeERK13TowerModifierS2_
// MATCH 0x76e738 _ZN13CTowerManager15UpdateModifiersEP10CBaseTower
// MATCH 0x76ef10 _ZNK13CTowerManager4FindEi
// MATCH 0x76ef48 _ZNK13CTowerManager10FindToComeEi
// NEAR  0x76ef84 _ZN13CTowerManager7OnTouchEPvRK10TouchEvent
// MATCH 0x76f180 _ZNK13CTowerManager9GetInAreaE5CVec2ffRNSt6__ndk16vectorIP10CBaseTowerNS1_9allocatorIS4_EEEE
// MATCH 0x76f278 _ZNK13CTowerManager10GetInRangeE5CVec2fRNSt6__ndk16vectorIP10CBaseTowerNS1_9allocatorIS4_EEEE
// MATCH 0x76e8a0 _ZN13CTowerManager6UpdateERKf
// MATCH 0x76f34c _ZNK13CTowerManager9GetByCostERNSt6__ndk16vectorIP10CBaseTowerNS0_9allocatorIS3_EEEE
// MATCH 0x76f394 _ZN13CTowerManager7UpgradeEP10CBaseTowerjb
// MATCH 0x770108 _ZNSt6__ndk16__sortIR9WorthMorePP10CBaseTowerEEvT0_S6_T_
// MATCH 0x770684 _ZNSt6__ndk17__sort3IR9WorthMorePP10CBaseTowerEEjT0_S6_S6_T_
// MATCH 0x7707cc _ZNSt6__ndk17__sort4IR9WorthMorePP10CBaseTowerEEjT0_S6_S6_S6_T_
// MATCH 0x7708cc _ZNSt6__ndk17__sort5IR9WorthMorePP10CBaseTowerEEjT0_S6_S6_S6_S6_T_
// MATCH 0x770a0c _ZNSt6__ndk127__insertion_sort_incompleteIR9WorthMorePP10CBaseTowerEEbT0_S6_T_
// MATCH 0x76fe14 _ZNSt6__ndk16vectorI11TowerToComeNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x76ff70 _ZNSt6__ndk16vectorIP10CBaseTowerNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x76fe00 _ZN18CTowerSpawnedEventD0Ev
// MATCH 0x76fe08 _ZN18CTowerRemovedEventD0Ev
// MATCH 0x76fe10 _ZN19CTowerUpgradedEventD0Ev
#include "game_profile.h"
#include "math_helper.h"
#include "status_effect.h"
#include "tower_manager.h"
#include "track_screen.h"
#include "weapon_task.h"

// Towers that others can stand on act first, then from left to right.
struct ActsFirst {
  bool operator()(const CBaseTower *a, const CBaseTower *b) const;
};
void CTowerManager::Add(CBaseTower *t) {
  ObjectManager<CBaseTower *>::Add(t);
  all.push_back(t);
  t->Start();
  systems->events->Send(new CTowerSpawnedEvent(t));
  for (unsigned i = 0; i < t->weapons.size(); ++i) {
    CWeaponSlot *slot = t->weapons[i];
    if (slot && slot->GetWeapon() && slot->GetWeapon()->manual) {
      if (t->modifiers.SlotEnabled(slot->IsEnabled(), i, slot) && t->type != 1ul << 50 && t->type != 1ul << 51)
        systems->events->Send(new CTipPopupEvent(0x100));
    }
  }
}

CBaseTower *CTowerManager::GetAt(CVec2 at, bool selected) const {
  CBaseTower *best = 0;
  float distance = 1e37f, least = 1e37f;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i) {
    if (!selected && (*i)->showsRange) continue;
    bool own = (*i)->side == systems->mode->side;
    bool off = !IsAt(at, *i, 1, 20, distance);
    if ((!own || off) | !(distance < least)) continue;
    best = *i;
    least = distance;
  }
  return best;
}

bool CTowerManager::IsAt(CVec2 at, CBaseTower *t, float scale, float extra, float &distance) const {
  if (t->isRound) {
    if (IsInCircle(at, t->GetRadius() * scale + extra, t->GetPosition())) {
      distance = (at - t->GetPosition()).LengthSquared();
      return true;
    }
  } else {
      PlaceRect p = t->GetPlace();
      float right = p.x + p.width;
    std::vector<CVec2> points;
    if ((at.x > p.x && at.x < right && at.y > p.y && at.y < p.y + p.height) ||
        LineMeetsCircle(CVec2(p.x, p.y), CVec2(right, p.y), true, at, extra, points) ||
        LineMeetsCircle(CVec2(p.x, p.y), CVec2(p.x, p.y + p.height), true, at, extra, points) ||
        LineMeetsCircle(CVec2(right, p.y), CVec2(right, p.y + p.height), true, at, extra, points) ||
        LineMeetsCircle(CVec2(p.x, p.y + p.height), CVec2(right, p.y + p.height), true, at, extra, points)) {
      distance = (at - t->GetPosition()).LengthSquared();
      return true;
    }
  }
  return false;
}

bool CTowerManager::IsTaken(const CBaseTower *t) const {
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i) {
    bool round = t->isRound;
    if (*i == t || (*i)->ignoredByOthers) continue;
    if ((*i)->isRound && round) {
      if (CirclesTouch(t->GetPosition(), t->GetRadius(), (*i)->GetPosition(), (*i)->GetRadius())) return true;
    } else if (round) {
      AABoundingBox2D box((*i)->GetPlace());
      BoundingCircle2D circle(t->GetX(), t->GetY(), t->GetRadius());
      if (BoxMeetsCircle(box, circle)) return true;
    } else if ((*i)->isRound) {
      AABoundingBox2D box(t->GetPlace());
      BoundingCircle2D circle((*i)->GetX(), (*i)->GetY(), (*i)->GetRadius());
      if (BoxMeetsCircle(box, circle)) return true;
    } else {
      AABoundingBox2D a(t->GetPlace());
      AABoundingBox2D b((*i)->GetPlace());
      if (a.Meets(b)) return true;
    }
  }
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
    t->SetTimer(spinner);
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

static inline void Take(CTowerManager &m, CBaseTower *t) {
  for (std::vector<CBaseTower *>::iterator i = m.objects.begin(); i != m.objects.end(); ++i) {
    if (*i == t) {
      m.systems->events->Send(new CTowerRemovedEvent(t));
      t->RemoveUser();
      t->OnRemoved();
      m.objects.erase(i);
      break;
    }
  }
}
void CTowerManager::DeleteRemoved() {
  for (std::vector<CBaseTower *>::iterator i = all.begin(); i != all.end();) {
    if ((*i)->users <= 0) {
      Take(*this, *i);
      if (*i == touched) touched = 0;
      if (*i) {
        delete *i;
        *i = 0;
      }
      i = all.erase(i);
    } else {
      ++i;
    }
  }
}

void CTowerManager::Draw(unsigned passes) {
  std::vector<CBaseTower *>::iterator i = objects.begin(), end = objects.end();
  for (; i != end; ++i)
    if ((*i)->showsRange && ((*i)->drawPasses & passes)) (*i)->DrawRange();
  for (i = objects.begin(); i != end; ++i)
    if ((*i)->drawPasses & passes) (*i)->DrawTower();
  for (unsigned i = 0; i < toCome.size(); ++i) toCome[i].tower->DrawTower();
  if (touched) touched->DrawTower();
  for (std::vector<CBaseTower *>::iterator i = passive.begin(), end = passive.end(); i != end; ++i) {
    if ((*i)->drawPasses & passes) {
      (*i)->DrawRange();
      (*i)->DrawTower();
    }
  }
}

TowerModifier CTowerManager::Merge(const TowerModifier &a, const TowerModifier &b) const {
  TowerModifier m;
  // How far each changes a value of 100. Less than a hundredth doesn't count.
  float costA = Abs(a.Cost(100) - 100);
  float targetRangeA = Abs(a.TargetRange(100, 0) - 100);
  float fireDelayA = Abs(a.FireDelay(100) - 100);
  float cooldownA = Abs(a.Cooldown(100, 0) - 100);
  float abilityCooldownA = Abs(a.AbilityCooldown(100) - 100);
  float cashPerPopA = Abs(a.CashPerPop(100) - 100);
  float poppingPowerA = Abs(a.PoppingPower(100, 0) - 100);
  ModifierFlags flagsA = a.GetFlags();
  bool popAllA = flagsA.changesPopAll;
  float costB = Abs(b.Cost(100) - 100);
  float targetRangeB = Abs(b.TargetRange(100, 0) - 100);
  float fireDelayB = Abs(b.FireDelay(100) - 100);
  float cooldownB = Abs(b.Cooldown(100, 0) - 100);
  float abilityCooldownB = Abs(b.AbilityCooldown(100) - 100);
  float cashPerPopB = Abs(b.CashPerPop(100) - 100);
  float poppingPowerB = Abs(b.PoppingPower(100, 0) - 100);
  ModifierFlags flagsB = b.GetFlags();
  if (costA > 0.01f) m.cost.Set(a.cost);
  else if (costB > 0.01f) m.cost.Set(b.cost);
  if (targetRangeA > 0.01f) m.targetRange.Set(a.targetRange);
  else if (targetRangeB > 0.01f) m.targetRange.Set(b.targetRange);
  if (fireDelayA > 0.01f) m.fireDelay.Set(a.fireDelay);
  else if (fireDelayB > 0.01f) m.fireDelay.Set(b.fireDelay);
  if (cooldownA > 0.01f) m.cooldown.Set(a.cooldown);
  else if (cooldownB > 0.01f) m.cooldown.Set(b.cooldown);
  if (abilityCooldownA > 0.01f) m.abilityCooldown.Set(a.abilityCooldown);
  else if (abilityCooldownB > 0.01f) m.abilityCooldown.Set(b.abilityCooldown);
  if (cashPerPopA > 0.01f) m.cashPerPop.Set(a.cashPerPop);
  else if (cashPerPopB > 0.01f) m.cashPerPop.Set(b.cashPerPop);
  if (poppingPowerA > 0.01f) m.poppingPower.Set(a.poppingPower);
  else if (poppingPowerB > 0.01f) m.poppingPower.Set(b.poppingPower);
  if (flagsA.changesCamo) {
    m.Flags().changesCamo = a.Flags().changesCamo;
    m.Flags().camo = a.Flags().camo;
  } else if (flagsB.changesCamo) {
    m.Flags().changesCamo = flagsB.changesCamo;
    m.Flags().camo = flagsB.camo;
  }
  if (popAllA) {
    m.Flags().changesPopAll = a.Flags().changesPopAll;
    m.Flags().popAll = a.Flags().popAll;
  } else if (flagsB.changesPopAll) {
    m.Flags().changesPopAll = flagsB.changesPopAll;
    m.Flags().popAll = flagsB.popAll;
  }
  return m;
}

void CTowerManager::UpdateModifiers(CBaseTower *t) {
  t->modifiers.Clear(0);
  TowerModifier m;
  CWeaponTaskManager *tasks = systems->tasks;
  CBaseTower *at = t;
  if (t->isAircraft) at = static_cast<CAircraft *>(t)->base;
  for (unsigned i = 0; i < tasks->objects.size(); ++i) {
    CApplyTowerModifierTask *task = dynamic_cast<CApplyTowerModifierTask *>(tasks->objects[i]);
    if (task && !task->done && task->Reaches(at) && task->list == 0) m = Merge(m, task->modifier);
  }
  if (!tasks->objects.empty()) t->modifiers.Add(m, 0);
  t->changed = false;
}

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
  CVec2 at = event.input->GetPosition(0, 1);
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) (*i)->Highlight(false);
  if (event.input->IsState(0, 4)) {
    at = event.input->GetPosition(0, 2);
    touched = GetAt(at, true);
    if (touched) touched->Highlight(true);
  }
  if (systems->map->IsOutside(at, 1)) return;
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end(); ++i) {
    if ((*i)->side == systems->mode->side && (*i)->targetMode == 0x80) {
      float distance = 0;
      if (!IsAt(at, *i, 1, 20, distance)) (*i)->SetAim(at);
    }
  }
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
    } else {
      toCome[i].tower->UpdateTimer(dt);
      ++i;
    }
  }
  for (std::vector<CBaseTower *>::iterator i = objects.begin(); i != objects.end();) {
    CBaseTower *t = *i;
    if (t->changed) UpdateModifiers(t);
    t->Update(dt);
    if (t->eatenByBoss) {
      CBloon *boss = systems->bloons->FindFirstOnScreen();
      if (boss) {
        float x = boss->GetX() - t->GetX(), y = boss->GetY() - t->GetY();
        if (x * x + y * y < t->eatRadius * t->eatRadius) {
          t->removed = true;
          systems->track->ShowSmoke(t);
          boss->TakeDamage(25, 0, false);
          bool left = false;
          for (std::vector<CBaseTower *>::iterator j = objects.begin(); j != objects.end(); ++j)
            if (*j != t) left = (*j)->eatenByBoss || left;
          if (!left && systems->mode->placed.empty()) systems->events->Send(new CLostGameEvent(4, 3, 3, 1));
        }
      }
    }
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
  for (unsigned i = 0; i < later.size(); ++i) {
    if (add) Add(later[i]);
    if (later[i]->changed) UpdateModifiers(later[i]);
  }
  if (add) {
    later.clear();
    sort = true;
  }
  for (unsigned i = 0; i < passive.size(); ++i)
    if (passive[i]->changed) UpdateModifiers(passive[i]);
  if (sort || sortsAlways) std::sort(objects.begin(), objects.end(), ActsFirst());
}
struct WorthMore {
  bool operator()(const CBaseTower *a, const CBaseTower *b) const { return a->GetWorth() > b->GetWorth(); }
};
void CTowerManager::GetByCost(std::vector<CBaseTower *> &out) const {
  out = objects;
  std::sort(out.begin(), out.end(), WorthMore());
}
void CTowerManager::Upgrade(CBaseTower *t, unsigned path, bool paid) {
  CTowerFactory *factory = systems->towerTypes;
  STowerInfo *d = factory->GetDefinition(t->type);
  unsigned level = path == 0 ? t->upgrades[0] : t->upgrades[1];
  if (!factory->ApplyUpgrade(d, t, UpgradeChoice(path, level), path)) return;
  t->CountUpgrade(path);
  factory->SetSprite(t, d);
  if (paid) {
    const CGameRules *rules = systems->rules;
    int price = rules->GetUpgradePrice(reinterpret_cast<const Tower &>(*t), path == 0 ? level + 1 : 0, path == 1 ? level + 1 : 0, d->upgradeCost[path][level].Get());
    t->worth += price;
  }
  systems->events->Send(new CTowerUpgradedEvent(t));
  t->Announce();
  t->FireHeldWeapons(false);
  for (unsigned i = 0; i < t->made.size(); ++i) {
    t->made[i]->Announce();
    t->made.at(i)->FireHeldWeapons(false);
  }
  C_GameSFXManager::Get()->Play(upgradeSound);
  if (t->type == 1ul << 23 && systems->mode && t->side == systems->mode->side &&
      std::find(t->targetModes.begin(), t->targetModes.end(), 0x400) != t->targetModes.end())
    systems->events->Send(new CTipPopupEvent(0x4000));
  for (unsigned i = 0; i < t->weapons.size(); ++i) {
    CWeaponSlot *slot = t->weapons[i];
    if (slot && slot->GetWeapon() && slot->IsEnabled() && slot->GetWeapon()->manual && t->side == systems->mode->side &&
        t->type != 1ul << 50 && t->type != 1ul << 51)
      systems->events->Send(new CTipPopupEvent(0x100));
  }
}
void CTowerManager::GetInArea(CVec2 at, float width, float height, std::vector<CBaseTower *> &out) const {
  float w = width * 0.5f, h = height * 0.5f;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i) {
    // The original forgets to take `at` off, so this only finds towers near the top left corner.
    CVec2 d = (*i)->GetPosition();
    if (Abs((double)d.x) <= w && Abs((double)d.y) <= h && filter.Accepts(*i)) out.push_back(*i);
  }
}
void CTowerManager::GetInRange(CVec2 at, float radius, std::vector<CBaseTower *> &out) const {
  float most = radius * radius;
  for (std::vector<CBaseTower *>::const_iterator i = objects.begin(); i != objects.end(); ++i)
    if (((*i)->GetPosition() - at).LengthSquared() < most && filter.Accepts(*i)) out.push_back(*i);
}
