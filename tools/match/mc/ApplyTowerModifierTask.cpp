// Buffs for the towers around, such as those of the Monkey Village.
// MATCH 0xa2e18c _ZN23CApplyTowerModifierTaskC2Ev
// MATCH 0xa2e344 _ZN23CApplyTowerModifierTaskD2Ev
// MATCH 0xa2e4f8 _ZThn400_N23CApplyTowerModifierTaskD1Ev
// MATCH 0xa2e500 _ZThn416_N23CApplyTowerModifierTaskD1Ev
// MATCH 0xa2e508 _ZThn432_N23CApplyTowerModifierTaskD1Ev
// MATCH 0xa2e510 _ZThn448_N23CApplyTowerModifierTaskD1Ev
// MATCH 0xa2e518 _ZN23CApplyTowerModifierTaskD0Ev
// MATCH 0xa2e53c _ZThn400_N23CApplyTowerModifierTaskD0Ev
// MATCH 0xa2e564 _ZThn416_N23CApplyTowerModifierTaskD0Ev
// MATCH 0xa2e58c _ZThn432_N23CApplyTowerModifierTaskD0Ev
// MATCH 0xa2e5b4 _ZThn448_N23CApplyTowerModifierTaskD0Ev
// MATCH 0xa2e5dc _ZN23CApplyTowerModifierTask5ApplyEP10CBaseTower
// MATCH 0xa2e96c _ZN23CApplyTowerModifierTask6FireAtERK5CVec2
// MATCH 0xa2eab4 _ZN23CApplyTowerModifierTask11HandleEventEP19CTowerUpgradedEventRb
// MATCH 0xa2eb08 _ZN23CApplyTowerModifierTask9RemoveAllEv
// MATCH 0xa2ec14 _ZThn400_N23CApplyTowerModifierTask11HandleEventEP19CTowerUpgradedEventRb
// MATCH 0xa2ec68 _ZN23CApplyTowerModifierTask11HandleEventEP18CTowerSpawnedEventRb
// MATCH 0xa2ece0 _ZN23CApplyTowerModifierTask7ReachesEP10CBaseTower
// MATCH 0xa2ee2c _ZN23CApplyTowerModifierTask10RemoveFromEP10CBaseTower
// MATCH 0xa2efc8 _ZThn416_N23CApplyTowerModifierTask11HandleEventEP18CTowerSpawnedEventRb
// MATCH 0xa2f040 _ZN23CApplyTowerModifierTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa2f1bc _ZThn432_N23CApplyTowerModifierTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa2f1c4 _ZN23CApplyTowerModifierTask11HandleEventEP16CTowerMovedEventRb
// MATCH 0xa2f238 _ZThn448_N23CApplyTowerModifierTask11HandleEventEP16CTowerMovedEventRb
// NEAR  0xa2f2ac _ZN23CApplyTowerModifierTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa2f7dc _ZN21CTowerTargetingFilterC2ERKS_
// MATCH 0xa2f9fc _ZN23CApplyTowerModifierTask6UpdateERKf
// MATCH 0xa2fa94 _ZN23CApplyTowerModifierTask4DrawEv
// MATCH 0xa2fa98 _ZNK23CApplyTowerModifierTask5CloneEv
// MATCH 0xa2fb24 _ZN9CObserverI16CTowerMovedEventE7ReceiveEP6IEventRb
// MATCH 0xa2fb60 _ZN9CObserverI16CTowerMovedEventE11ManagerGoneEv
// MATCH 0xa2fb68 _ZN9CObserverI16CTowerMovedEventE11HandleEventEPS0_
// MATCH 0xa2fbe8 _ZN23CApplyTowerModifierTaskC2ERKS_
// MATCH 0xa2ffe0 _ZN9CObserverI16CTowerMovedEventED2Ev
// MATCH 0xa3002c _ZN9CObserverI16CTowerMovedEventED0Ev
// MATCH 0x4e3f74 _GLOBAL__sub_I_ApplyTowerModifierTask.cpp
// MATCH 0xa2fb6c _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE7destroyEPNS_11__tree_nodeISA_PvEE
// MATCH 0xa30084 _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE12__find_equalIS3_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorISA_PNS_11__tree_nodeISA_SJ_EElEESM_RKT_
// MATCH 0xa3025c _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE16__construct_nodeIJRKNS5_IKS3_S9_EEEEENS_10unique_ptrINS_11__tree_nodeISA_PvEENS_22__tree_node_destructorINS7_ISP_EEEEEEDpOT_
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "tower_manager.h"

typedef std::map<CBaseTower *, std::vector<std::pair<int, int> > > Applied;

CApplyTowerModifierTask::CApplyTowerModifierTask()
    : duration(-1), time(0), towersLeft(-1), ownTower(false), newTowers(true), movedTowers(true), range(0), width(0),
      height(0), isArea(false), endsWithUpgrade(false), endsWithTargetMode(false), targetMode(0), list(0),
      atPlace(false), unknown401(false), firesSubtasks(true), replaces(false) {}

CApplyTowerModifierTask::CApplyTowerModifierTask(const CApplyTowerModifierTask &o) = default;

CApplyTowerModifierTask::~CApplyTowerModifierTask() {}

void CApplyTowerModifierTask::Apply(CBaseTower *t) {
  if (towersLeft == 0) return;
  if (list == 0) {
    t->MarkChanged();
    applied[t].push_back(std::pair<int, int>(0, 0));
  } else if (replaces) {
    t->modifiers.Clear(list);
    int id = t->modifiers.Add(modifier, list);
    applied[t].push_back(std::pair<int, int>(list, id));
  } else {
    int id = t->modifiers.Add(modifier, list);
    applied[t].push_back(std::pair<int, int>(list, id));
  }
  FireAt(t->GetPosition());
  if (towersLeft > 0) --towersLeft;
}

void CApplyTowerModifierTask::FireAt(const CVec2 &at) {
  if (!firesSubtasks) return;
  CWeaponFactory *weapons = systems->weapons;
  std::vector<CWeaponTask *> tasks;
  weapons->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(0, at, CVec2(1, 0));
  }
}

void CApplyTowerModifierTask::HandleEvent(CTowerUpgradedEvent *event, bool &stop) {
  if (event->tower == tower && endsWithUpgrade) {
    RemoveAll();
    Finish();
  }
}

void CApplyTowerModifierTask::RemoveAll() {
  typedef std::map<CBaseTower *, std::vector<std::pair<int, int> > >::iterator Iterator;
  for (Iterator i = applied.begin(); i != applied.end(); ++i) {
    if (list == 0) {
      i->first->MarkChanged();
    } else {
      for (std::vector<std::pair<int, int> >::iterator j = i->second.begin(), end = i->second.end(); j != end; ++j)
        i->first->modifiers.Remove(j->first, j->second);
    }
  }
  applied.clear();
}

void CApplyTowerModifierTask::HandleEvent(CTowerSpawnedEvent *event, bool &stop) {
  CBaseTower *t = event->tower;
  if (t != tower && Reaches(t->GetBase()) && filter.Accepts(t)) {
    RemoveFrom(t);
    Apply(t);
  }
}

bool CApplyTowerModifierTask::Reaches(CBaseTower *t) {
  if (tower == t && ownTower) return true;
  if (isArea) {
    float w = width * 0.5f, h = height * 0.5f;
    const CVec2 &a = t->GetPosition();
    const CVec2 &b = GetPosition();
    float dx = a.x - b.x, dy = a.y - b.y;
    return Abs((double)dx) <= w && Abs((double)dy) <= h;
  }
  CVec2 d = t->GetPosition() - GetPosition();
  float distance = d.x * d.x + d.y * d.y;
  int slot = weapon ? weapon->slot : 0;
  float r = modifiers.TargetRange(range, slot);
  return distance <= r * r;
}

void CApplyTowerModifierTask::RemoveFrom(CBaseTower *t) {
  std::map<CBaseTower *, std::vector<std::pair<int, int> > >::iterator i = applied.find(t);
  if (i == applied.end()) return;
  if (list == 0) {
    t->MarkChanged();
  } else {
    for (std::vector<std::pair<int, int> >::iterator j = i->second.begin(), end = i->second.end(); j != end; ++j)
      t->modifiers.Remove(j->first, j->second);
  }
  applied.erase(i);
}

void CApplyTowerModifierTask::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  CBaseTower *t = event->tower;
  if (tower && tower == t) {
    RemoveAll();
    Finish();
  }
  Applied::iterator i = applied.find(t);
  if (i != applied.end()) applied.erase(i);
  if (applied.empty() && atPlace) {
    RemoveAll();
    Finish();
  }
}

void CApplyTowerModifierTask::HandleEvent(CTowerMovedEvent *event, bool &stop) {
  CBaseTower *t = event->tower;
  if (t == tower) return;
  if (Reaches(t) && filter.Accepts(t)) Apply(t);
  else RemoveFrom(t);
}

void CApplyTowerModifierTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  int slot = 0;
  CWeapon *w = weapon;
  if (w) {
    SetTower(w->tower);
    slot = w->slot;
  }
  if (duration >= 0) duration = modifiers.StatusDuration(duration, slot);
  if (endsWithTargetMode) targetMode = tower->targetMode;
  if (atPlace) MoveTo(at);
  else MoveTo(tower->GetPosition());
  if (endsWithUpgrade) CObserver<CTowerUpgradedEvent>::Observe(systems->events);
  if (newTowers) CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  if (movedTowers) CObserver<CTowerMovedEvent>::Observe(systems->events);
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
  StatChange c = modifier.cost;
  modifier.cost = StatChange(modifiers.CostScale(c.scale), c.add);
  c = modifier.cooldown;
  modifier.cooldownScale = StatChange(modifiers.CooldownScale(c.scale), c.add);
  c = modifier.cashPerPop;
  modifier.cashPerPop = StatChange(modifiers.CashPerPopScale(c.scale), c.add);
  if (ownTower) Apply(tower);
  CTowerManager *manager = systems->towers;
  std::vector<CBaseTower *> towers;
  CTowerTargetingFilter f = filter;
  manager->SetFilter(f);
  if (isArea) {
    manager->GetInArea(GetPosition(), width, height, towers);
  } else {
    float r = modifiers.TargetRange(range, slot);
    manager->GetInRange(GetPosition(), r, towers);
  }
  manager->ClearFilter();
  for (std::vector<CBaseTower *>::iterator i = towers.begin(), end = towers.end(); i != end; ++i) {
    if (*i == tower) continue;
    Apply(*i);
    CBaseTower *t = *i;
    size_t n = t->made.size();
    for (size_t j = 0; j < n; ++j) Apply(t->made[j]);
    if (towersLeft == 0) break;
  }
}

void CApplyTowerModifierTask::Update(const float &dt) {
  if (duration > 0) {
    time += dt;
    if (time >= duration) {
      RemoveAll();
      Finish();
    }
  }
  if (endsWithTargetMode && tower && tower->targetMode != targetMode) {
    RemoveAll();
    Finish();
  }
}

void CApplyTowerModifierTask::Draw() {}

CWeaponTask *CApplyTowerModifierTask::Clone() const {
  CApplyTowerModifierTask *t = new CApplyTowerModifierTask(*this);
  if (modifier.sprite) t->modifier.sprite = new CCompoundSprite(CVec2(0, 0), modifier.sprite->def, 0);
  return t;
}
