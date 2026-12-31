// Buffs for the towers around, such as those of the Monkey Village.
// MATCH 0x562360 _GLOBAL__sub_I_ApplyTowerModifierTask.cpp
// MATCH 0x56292c _ZN23CApplyTowerModifierTaskC2EP14CWeaponFactory
// MATCH 0x562a44 _ZN23CApplyTowerModifierTaskD2Ev
// MATCH 0x562b74 _ZThn416_N23CApplyTowerModifierTaskD1Ev
// MATCH 0x562b7c _ZThn432_N23CApplyTowerModifierTaskD1Ev
// MATCH 0x562b84 _ZThn448_N23CApplyTowerModifierTaskD1Ev
// MATCH 0x562b8c _ZThn464_N23CApplyTowerModifierTaskD1Ev
// MATCH 0x562b94 _ZN23CApplyTowerModifierTaskD0Ev
// MATCH 0x562bac _ZThn416_N23CApplyTowerModifierTaskD0Ev
// MATCH 0x562bc8 _ZThn432_N23CApplyTowerModifierTaskD0Ev
// MATCH 0x562be4 _ZThn448_N23CApplyTowerModifierTaskD0Ev
// MATCH 0x562c00 _ZThn464_N23CApplyTowerModifierTaskD0Ev
// MATCH 0x562c1c _ZN23CApplyTowerModifierTask5ApplyEP10CBaseTower
// MATCH 0x563074 _ZN23CApplyTowerModifierTask6FireAtERK4Vec2
// MATCH 0x56315c _ZN23CApplyTowerModifierTask2OnEP19CTowerUpgradedEventPb
// MATCH 0x56319c _ZN23CApplyTowerModifierTask9RemoveAllEv
// MATCH 0x5632c4 _ZThn416_N23CApplyTowerModifierTask2OnEP19CTowerUpgradedEventPb
// MATCH 0x563308 _ZN23CApplyTowerModifierTask2OnEP18CTowerSpawnedEventPb
// MATCH 0x56337c _ZN23CApplyTowerModifierTask7ReachesEP10CBaseTower
// MATCH 0x5634c0 _ZN23CApplyTowerModifierTask10RemoveFromEP10CBaseTower
// MATCH 0x563628 _ZThn432_N23CApplyTowerModifierTask2OnEP18CTowerSpawnedEventPb
// MATCH 0x56369c _ZN23CApplyTowerModifierTask2OnEP18CTowerRemovedEventPb
// MATCH 0x5637d0 _ZThn448_N23CApplyTowerModifierTask2OnEP18CTowerRemovedEventPb
// MATCH 0x5637d8 _ZN23CApplyTowerModifierTask2OnEP16CTowerMovedEventPb
// MATCH 0x563b50 _ZThn464_N23CApplyTowerModifierTask2OnEP16CTowerMovedEventPb
// MATCH 0x563b58 _ZN23CApplyTowerModifierTask4FireEP6CBloon4Vec2S2_
// MATCH 0x563edc _ZN23CApplyTowerModifierTask6UpdateERKf
// MATCH 0x563f64 _ZN23CApplyTowerModifierTask4DrawEv
// MATCH 0x563f68 _ZNK23CApplyTowerModifierTask5CloneEv
// MATCH 0x563fec _ZN9CObserverI19CTowerUpgradedEventE7ReceiveEP6IEventPb
// MATCH 0x56402c _ZN9CObserverI19CTowerUpgradedEventE11ManagerGoneEv
// MATCH 0x564034 _ZN9CObserverI19CTowerUpgradedEventE2OnEPS0_
// MATCH 0x564038 _ZN23CApplyTowerModifierTaskC2ERKS_
// MATCH 0x5641bc _ZN9CObserverI19CTowerUpgradedEventED2Ev
// MATCH 0x5641f8 _ZN9CObserverI19CTowerUpgradedEventED0Ev
// MATCH 0x564234 _ZN9CObserverI19CTowerUpgradedEventE2OnEPS0_Pb
// MATCH 0x564240 _ZNSt6__ndk13mapIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS5_EEEENS_4lessIS2_EENS6_INS4_IKS2_S8_EEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeIS2_S8_EEPNS_11__tree_nodeISJ_PvEElEEEEEEvT_SQ_
// MATCH 0x56435c _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE12__find_equalIS3_EERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorISA_PNS_11__tree_nodeISA_SJ_EElEERPNS_15__tree_end_nodeISL_EESM_RKT_
// MATCH 0x564560 _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE16__construct_nodeIJRKNS5_IKS3_S9_EEEEENS_10unique_ptrINS_11__tree_nodeISA_PvEENS_22__tree_node_destructorINS7_ISP_EEEEEEDpOT_
// MATCH 0x564630 _ZNSt6__ndk110unique_ptrINS_11__tree_nodeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS7_EEEEEEPvEENS_22__tree_node_destructorINS8_ISD_EEEEED2Ev
// MATCH 0x56466c _ZNSt6__ndk16__treeINS_12__value_typeIP10CBaseTowerNS_6vectorINS_4pairIiiEENS_9allocatorIS6_EEEEEENS_19__map_value_compareIS3_SA_NS_4lessIS3_EELb1EEENS7_ISA_EEE7destroyEPNS_11__tree_nodeISA_PvEE
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/effect_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "aircraft.h"
#include "tower_manager.h"
#include "map.h"
#include "game_rules.h"

typedef std::map<CBaseTower *, std::vector<std::pair<int, int> > > Applied;

CApplyTowerModifierTask::CApplyTowerModifierTask(CWeaponFactory *f) : CWeaponTask(f), duration(-1), time(0), towersLeft(-1), ownTower(false), newTowers(true), movedTowers(true), range(0), width(0),
      height(0), isArea(false), endsWithUpgrade(false), endsWithTargetMode(false), targetMode(0), list(0),
      atPlace(false), notOwnTower(false), replaces(false) {}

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

void CApplyTowerModifierTask::FireAt(const Vec2 &at) {
  std::vector<CWeaponTask *> tasks;
  factory->GetChildren(this, tasks, 0);
  for (std::vector<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    CWeaponTask *t = *i;
    SetUp(t);
    systems->tasks->Add(t);
    t->Fire(0, at, Vec2(1, 0));
  }
}

void CApplyTowerModifierTask::On(CTowerUpgradedEvent *event, bool *stop) {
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

void CApplyTowerModifierTask::On(CTowerSpawnedEvent *event, bool *stop) {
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
    const Vec2 &a = t->GetPosition();
    const Vec2 &b = GetPosition();
    float dx = a.x - b.x, dy = a.y - b.y;
    return Abs((double)dx) <= w && Abs((double)dy) <= h;
  }
  Vec2 d = t->GetPosition() - GetPosition();
  float distance = d.x * d.x + d.y * d.y;
  float r = GetModifiers().GetTargetRange(range);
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

void CApplyTowerModifierTask::On(CTowerRemovedEvent *event, bool *stop) {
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

template <class Map> static inline bool IsApplied(Map &applied, CBaseTower *t) { return applied.find(t) != applied.end(); }

void CApplyTowerModifierTask::On(CTowerMovedEvent *event, bool *stop) {
  CBaseTower *t = event->tower;
  if (t == tower) return;
  if (event->placed) {
    if (systems->rules->unknown3a && t->needsWater) {
      CMapMaskModifier *on = 0;
      if (!systems->map->FitsWater(t, &on)) {
        if (IsApplied(applied, t)) {
          RemoveFrom(t);
          t->needsWater = false;
          if (!t->made.empty())
            for (size_t j = 0; j < t->made.size(); ++j) {
              RemoveFrom(t->made[j]);
              t->made.at(j)->needsWater = false;
            }
          if (systems->mode->event == 7 && event->at.x != -9999) {
            CPropManager *props = systems->map->props;
            if (event->at.x <= ScreenWidth() / 2) {
              props->ShowTower("the_crucible_plinth_icons_left.json", 0x800000000000000);
              props->ShowTower("the_crucible_icons_glow_left.json", 0x800000000000000);
              props->Hide("the_crucible_left_plinth_glow.json");
            } else {
              props->ShowTower("the_crucible_right_plinth_icons.json", 0x800000000000000);
              props->ShowTower("the_crucible_icons_glow_right.json", 0x800000000000000);
              props->Hide("the_crucible_plinth_glow_right.json");
            }
          }
        }
      }
    }
  } else if (movedTowers) {
    if (Reaches(t) && filter.Accepts(t)) Apply(t);
    else RemoveFrom(t);
  }
}

void CApplyTowerModifierTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (weapon) SetTower(weapon->GetTower());
  if (endsWithTargetMode) targetMode = tower->targetMode;
  if (!atPlace) at = tower->GetPosition();
  MoveTo(at);
  if (endsWithUpgrade) CObserver<CTowerUpgradedEvent>::Observe(systems->events);
  if (newTowers) CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  CObserver<CTowerMovedEvent>::Observe(systems->events);
  CObserver<CTowerRemovedEvent>::Observe(systems->events);
  if (ownTower) Apply(tower);
  std::vector<CBaseTower *> towers;
  CTowerManager *manager = systems->towers;
  CTowerTargetingFilter f(filter);
  manager->SetFilter(f);
  if (isArea) {
    manager->GetInArea(GetPosition(), width, height, towers);
  } else {
    float r = GetModifiers().GetTargetRange(range);
    manager->GetInRange(GetPosition(), r, towers);
  }
  manager->ClearFilter();
  for (std::vector<CBaseTower *>::iterator i = towers.begin(), end = towers.end(); i != end; ++i) {
    if (*i == tower) continue;
    Apply(*i);
    CBaseTower *t = *i;
    unsigned n = t->made.size();
    for (unsigned j = 0; j < n; ++j) Apply(t->made[j]);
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
  if (modifier.display) t->modifier.display = new CCompoundSprite(Vec2(0, 0), modifier.display->def, 0);
  return t;
}
