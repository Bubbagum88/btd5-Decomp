// CWeaponFactory: reads the weapon files, with the tasks that a weapon has and how upgrades change them.
// MATCH 0x3ec284 _ZN14CWeaponFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3ed89c _ZN14CWeaponFactory9ReadTasksENSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEEP14WeaponTaskNode
// MATCH 0x3edaa0 _ZN14CWeaponFactory7UseSkinEP7CSpriteRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE10SpriteNameNS2_4lessIS9_EENS7_INS2_4pairIKS9_SA_EEEEEE
// MATCH 0x3ede6c _ZN14CWeaponFactory7UseSkinEP14WeaponTaskNodeRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEE10SpriteNameNS2_4lessIS9_EENS7_INS2_4pairIKS9_SA_EEEEEE
// MATCH 0x3ee02c _ZN14CWeaponFactory19ReadTargetingFilterERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEER16CTargetingFilteri
// MATCH 0x3ee354 _ZN14CWeaponFactory11InstantiateEP11SWeaponInfoi
// MATCH 0x3ee370 _ZN14CWeaponFactory14EnableSubtasksERK14CModifierStackR21CEnabledSubtaskFilteri11SubtaskPath
// MATCH 0x3ee644 _ZN14CWeaponFactory8GetTasksEP7CWeaponRNSt6__ndk16vectorIP11CWeaponTaskNS2_9allocatorIS5_EEEE
// MATCH 0x3ee7b0 _ZN14CWeaponFactory8GetTasksERKN11CWeaponTask6SourceERK11SubtaskPathRNSt6__ndk16vectorIPS0_NS7_9allocatorIS9_EEEEPK21CEnabledSubtaskFilter
// MATCH 0x3eebdc _ZN14CWeaponFactory11GetChildrenEPK11CWeaponTaskRNSt6__ndk16vectorIPS0_NS3_9allocatorIS5_EEEEPK21CEnabledSubtaskFilter
// MATCH 0x3eed8c _ZN14CWeaponFactory7GetInfoERKmRKj
// MATCH 0x3ef190 _ZN14CWeaponFactory12UpgradeTasksERNSt6__ndk16vectorIN11json_spirit10Value_implINS2_10Config_mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEEEEENS8_ISC_EEEEP14WeaponTaskNodeRKN11CWeaponTask6SourceE
// MATCH 0x3ef814 _ZN14CWeaponFactory8ReadTaskERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEP14WeaponTaskNodebj
// MATCH 0x3f6e70 _ZN14CWeaponFactory11FindSpritesERNSt6__ndk16vectorIP11SSpriteInfoNS0_9allocatorIS3_EEEERKNS1_INS0_12basic_stringIcNS0_11char_traitsIcEENS4_IcEEEENS4_ISC_EEEEPKc
// MATCH 0x3f70a8 _ZNSt6__ndk1neIcNS_11char_traitsIcEENS_9allocatorIcEEEEbRKNS_12basic_stringIT_T0_T1_EEPKS6_
// MATCH 0x3f711c _ZNKSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE12find_last_ofEPKcm
// MATCH 0x3f71ac _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEC2INS_11__wrap_iterIPcEEvEET_SA_
// MATCH 0x3f72b4 _ZN14CSacrificeTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0x3f8960 _ZN14CWeaponFactory12ApplyUpgradeEP7CWeaponRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEEj
// MATCH 0x3f96b0 _ZN14CWeaponFactory7PrepareEP7CWeapon
// MATCH 0x3f9704 _ZN14CWeaponFactory7SetSkinEP19SProjectileSkinInfo
// MATCH 0x3f9a80 _ZN14CWeaponFactory10RemoveSkinEv
// MATCH 0x3f9de8 _ZN12CBaseFactoryI11SWeaponInfo7CWeaponE8GetInfosERNSt6__ndk16vectorINS3_4pairINS3_12basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEEPS0_EENS9_ISD_EEEE
// MATCH 0x3f9ed8 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP11SWeaponInfoEENS5_ISA_EEED2Ev
// MATCH 0x3f9f54 _ZNK11SWeaponInfo5CloneEv
// MATCH 0x3fa4d0 _ZNK14CWeaponFactory5CloneEP19CGameSystemPointersb
// MATCH 0x3fa63c _ZN14CWeaponFactoryD2Ev
// MATCH 0x3fa6ec _ZN14CWeaponFactoryD0Ev
// MATCH 0x3fa7ac _ZThn128_N14CWeaponFactoryD1Ev
// MATCH 0x3fa860 _ZThn128_N14CWeaponFactoryD0Ev
// MATCH 0x3fa924 _ZNSt6__ndk16vectorIN19CLaunchAircraftTask4AreaENS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x3fab20 _ZNSt6__ndk16vectorI10FilterRuleNS_9allocatorIS1_EEE6assignIPS1_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS1_NS_15iterator_traitsIS8_E9referenceEEE5valueEvE4typeES8_S8_
// MATCH 0x3facf0 _ZNSt6__ndk16vectorINS0_IN11json_spirit10Value_implINS1_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS7_ISB_EEEENS7_ISD_EEE21__push_back_slow_pathIRKSD_EEvOT_
// MATCH 0x3faee0 _ZNSt6__ndk114__split_bufferINS_6vectorIN11json_spirit10Value_implINS2_10Config_mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEEEEENS8_ISC_EEEERNS8_ISE_EEED2Ev
// MATCH 0x3faf88 _ZNSt6__ndk16vectorINS_4pairINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEP11SWeaponInfoEENS5_ISA_EEE21__push_back_slow_pathISA_EEvOT_
// MATCH 0x3fb0d4 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE10SpriteNameEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#define FILE_NAME "$BUILD/JSON_Read.h"
#include "json_read.h"
#include "../tower/status_effect.h"
#include "../tower/sprite.h"
#include "../tower/tower_manager.h"
#include "../tower/weapon_task.h"
#include "../tower/text_object.h"
#include "movement.h"

typedef unsigned uint32;

// Name is ours. From 0 to 1.
struct ColourRatio {
  ColourRatio(float r, float g, float b) : r(r), g(g), b(b) {}
  float r, g, b;
};
unsigned FindSound(const std::string &name);  // 0x7689b4

SWeaponInfo *CWeaponFactory::Create(const json_spirit::mObject &object) {
  try {
    reader.SetObject(object);
    unsigned type;
    reader.Read(type, "Type", *this, 0);
    bool isStore = false;
    reader.TryRead(isStore, "UseBloonStore");
    CWeapon *w;
    if (isStore) w = new CBloonStore(Battle(), this);
    else w = new CWeapon(Battle(), this);
    w->type = type;
    reader.propertyScale = 0.625f;
    reader.Read(w->targetRange, "TargetRange");
    reader.propertyScale = 1;
    reader.Read(w->cooldown, "CooldownTime");
    reader.Read(w->fireDelay, "FireDelayTime");
    reader.TryRead(w->manual, "ManuallyFired");
    reader.TryRead(w->needsTarget, "RequiresTargetToFire");
    reader.TryRead(w->mostTasks, "TaskLimit");
    reader.TryRead(w->reloadsEachRound, "AllowFiringOnlyOnRoundStart");
    reader.TryRead(w->mostAmmo, "TotalAmmo");
    reader.TryRead(w->ammo, "RemainingAmmo");
    reader.TryRead(w->bankSize, "MaxMoney");
    reader.TryRead(w->interest, "InterestMultiplier");
    reader.TryRead(w->mostShots, "MaxShots");
    reader.TryRead(w->keepsFrame, "DontResetAnimation");
    reader.TryRead(w->drawnEmpty, "DrawWhenOutOfAmmo");
    reader.TryRead(w->goesWhenEmpty, "DisableSlotWhenOutOfAmmo");
    reader.TryRead(w->canTargetHidden, "CanTargetUnderground");
    reader.TryRead(w->turnsSprite, "RotatesToTarget");
    reader.TryRead(w->alongTower, "ForwardFiring");
    reader.TryRead(w->showsRange, "ShowRange");
    reader.TryRead(w->sharesRanges, "CanSpotFromOtherTowers");
    reader.TryRead(w->hasTarget, "ForceTargetWeaponOrigin");
    unsigned cost = w->cost;
    if (reader.TryRead(cost, "CostToFire")) w->cost = cost;
    std::vector<double> offset;
    if (reader.TryRead(offset, "LaunchOffset")) {
      w->muzzle = Vec2(offset[0], offset[1]);
      w->muzzleAngle = w->muzzle.Angle();
    }
    if (reader.TryRead(w->camo.value, "CanSelfTargetCamo")) w->camo.set = true;
    if (reader.TryRead((unsigned &)w->targetMode.value, "SelfTargetMode", *Battle()->towerTypes, 1)) {
      w->targetMode.set = true;
      float arc = 0;
      if (reader.TryRead(arc, "TargetingArc")) w->halfArc = arc * 0.5f;
    }
    reader.TryRead(w->firesByRounds, "FiresOnRoundEnd");
    reader.TryRead(w->roundsBetween, "NumberOfRoundsBetweenShots");
    std::string sprite;
    if (reader.TryRead(sprite, "DefaultSprite")) {
      const std::string folder("Assets/JSON/TowerSprites/");
      SCompoundSpriteDef *def = textures->GetCompoundSprite(folder, sprite, true);
      w->SetSprite(new CCompoundSprite(Vec2(0, 0), def, 0));
    }
    reader.TryRead(w->aimsItself, "TargetsIndependently");
    reader.TryRead(w->firesInRounds, "CanFireWithNoTargetsAndRoundInProgress");
    reader.TryRead(w->startsCooling, "StartsOnCooldown");
    reader.TryRead((unsigned &)w->heldModes, "DisabledOnTargetModes", *Battle()->towerTypes, 1);

    SWeaponInfo *info = new SWeaponInfo;
    info->weapon = w;
    w->def = info;
    json_spirit::mArray tasks;
    reader.Read(tasks, "Tasks");
    info->tasks = new WeaponTaskNode;
    ReadTasks(tasks, info->tasks);
    SubtaskPath top(type);
    info->tasks->SetPath(top);
    if (skin) {
      CSprite *sprite = w->sprite;
      UseSkin(sprite, skin->sprites);
      UseSkin(info->tasks, skin->sprites);
    }

    reader.SetObject(object);
    std::vector<int> disabled;
    if (reader.TryRead(disabled, "DisabledTasks"))
      for (unsigned i = 0; i < disabled.size(); ++i) w->DisableSubtask(disabled[i]);
    json_spirit::mObject filter;
    if (reader.TryRead(filter, "TargetingFilter")) {
      reader.SetObject(filter);
      json_spirit::mObject include, exclude;
      if (reader.TryRead(include, "Include")) {
        ReadTargetingFilter(include, info->filter, 0);
        reader.SetObject(filter);
      }
      if (reader.TryRead(exclude, "Exclude")) {
        ReadTargetingFilter(exclude, info->filter, 1);
        reader.SetObject(filter);
      }
    }
    if (!w->canTargetHidden) {
      info->filter.Add(1, FilterRule(kFilterHidden, 1, 1));
      info->filter.Add(1, FilterRule(kFilterUnderBridge, 1, 1));
    }
    reader.SetObject(object);
    memset(info->upgraded, 0, sizeof(info->upgraded));
    return info;
  } catch (JSON_PropertyException &) {
  }
  return 0;
}

// What a weapon can and can't aim at.
unsigned CWeaponFactory::ReadTargetingFilter(const json_spirit::mObject &object, CTargetingFilter &filter, int mode) {
  unsigned long value = 0;
  CBloonFactory *bloons = Battle()->bloonTypes;
  reader.SetObject(object);
  if (reader.TryRead(value, "TowerType", *Battle()->towerTypes, 0)) filter.Add(1, FilterRule(kFilterType, value, mode));
  if (reader.TryRead(value, "BloonType", *bloons, 0)) filter.Add(1, FilterRule(kFilterType, value, mode));
  if (reader.TryRead(value, "StatusEffect", *bloons, 1)) filter.Add(1, FilterRule(kFilterStatus, value, mode));
  if (reader.TryRead(value, "StatusImmunity", *bloons, 1)) filter.Add(1, FilterRule(kFilterStatusImmunity, value, mode));
  if (reader.TryRead(value, "DamageImmunity", *this, 1)) filter.Add(1, FilterRule(kFilterDamageImmunity, value, mode));
  return value;
}

// Shows what the skin has in place of the sprite, and keeps what there was.
void CWeaponFactory::UseSkin(CSprite *sprite, const SkinSprites &skins) {
  if (!sprite) return;
  SpriteName from;
  if (sprite->kind == 1) {
    if (!sprite->GetSprite()) return;
    from.name = sprite->GetSprite()->name;
    from.sheet = sprite->GetSprite()->texture->name;
  } else {
    CCompoundSprite *s = dynamic_cast<CCompoundSprite *>(sprite);
    if (!s || !s->def) return;
    from.name = s->def->path.substr(0, s->def->path.find("Assets/"));
    from.sheet = s->def->sheet;
  }
  SkinSprites::const_iterator i = skins.find(from.name);
  if (i != skins.end()) {
    std::string name = i->second.folder + i->second.name;
    replaced[name] = from;
    if (sprite->kind == 1) {
      sprite->SetSprite(systems->textures->GetSpriteInfoPtr(i->second.sheet, name), true);
    } else {
      dynamic_cast<CCompoundSprite *>(sprite)->SetSprite(
          systems->textures->GetCompoundSprite(i->second.sheet, i->second.folder + i->second.name, true), true, true);
    }
  }
}

void CWeaponFactory::UseSkin(WeaponTaskNode *node, const SkinSprites &skins) {
  for (std::vector<WeaponTaskNode *>::iterator i = node->children.begin(); i != node->children.end(); ++i) UseSkin(*i, skins);
  CSprite *sprite = 0;
  if (node->task) {
    switch (node->task->kind) {
    case kProjectileTask:
      if (CProjectile *t = dynamic_cast<CProjectile *>(node->task)) sprite = t->sprite;
      break;
    case kRBEProjectileTask:
      if (CRBELimitedProjectile *t = dynamic_cast<CRBELimitedProjectile *>(node->task)) sprite = t->sprite;
      break;
    case kEffectTask:
      if (CEffectTask *t = dynamic_cast<CEffectTask *>(node->task)) sprite = t->sprite;
      break;
    case kCollectableTask:
      if (CCollectableTask *t = dynamic_cast<CCollectableTask *>(node->task)) sprite = t->sprite;
      break;
    case kTowerModifierTask:
      if (CApplyTowerModifierTask *t = dynamic_cast<CApplyTowerModifierTask *>(node->task))
        sprite = CTowerStatModifier(t->modifier).GetDisplay(0);
      break;
    case kSacrificeTask:
      if (CSacrificeTask *t = dynamic_cast<CSacrificeTask *>(node->task)) sprite = t->sprite;
      break;
    case kAddChildSpriteTask:
      if (CAddChildSprite *t = dynamic_cast<CAddChildSprite *>(node->task)) sprite = t->sprite;
      break;
    }
  }
  UseSkin(sprite, skins);
}

CWeapon *CWeaponFactory::Instantiate(SWeaponInfo *info, int32) {
  if (info) return info->weapon->Clone();
  return 0;
}

void CWeaponFactory::EnableSubtasks(const CModifierStack &modifiers, CEnabledSubtaskFilter &enabled, int slot,
                                    SubtaskPath path) {
  SubtaskPath child(path);
  child.indices.push_back(0);
  unsigned depth = child.indices.size();
  if (modifiers.HasEnabledSubtasks() || modifiers.HasDisabledSubtasks()) {
    for (unsigned i = 0; i < 20; ++i) {
      child.indices[depth - 1] = i;
      if (modifiers.IsSubtaskEnabled(false, slot, child)) {
        enabled.Remove(1, FilterRule(1, 1ul << i, 1));
      } else if (!modifiers.IsSubtaskEnabled(true, slot, child)) {
        enabled.Remove(1, FilterRule(1, 1ul << i, 0));
        enabled.Add(1, FilterRule(1, 1ul << i, 1));
      }
    }
  }
}

void CWeaponFactory::GetTasks(CWeapon *weapon, std::vector<CWeaponTask *> &out) {
  CBaseTower *tower = weapon->GetTower();
  CWeaponTask::Source source;
  source.type.weapon = weapon->type;
  source.type.tower = tower->type;
  source.upgrades = weapon->upgrades;
  int slot = tower->IndexOf(tower->GetSlot(weapon));
  source.type.slot = slot;
  SubtaskPath top;
  CEnabledSubtaskFilter enabled(weapon->enabled);
  EnableSubtasks(tower->modifiers, enabled, slot, SubtaskPath());
  GetTasks(source, top, out, &enabled);
  for (unsigned i = 0; i < out.size(); ++i)
    if (out[i]) out[i]->systems = weapon->systems;
}

void CWeaponFactory::GetChildren(const CWeaponTask *task, std::vector<CWeaponTask *> &out,
                                 const CEnabledSubtaskFilter *enabled) {
  CEnabledSubtaskFilter filter(enabled ? *enabled : task->enabled);
  EnableSubtasks(task->modifiers, filter, task->source.type.slot, SubtaskPath(task->path));
  GetTasks(task->source, task->path, out, &filter);
  for (unsigned i = 0; i < out.size(); ++i)
    if (out[i]) out[i]->systems = task->systems;
}

SWeaponInfo *CWeaponFactory::GetInfo(const unsigned long &tower, const unsigned &weapon) {
  std::string towerName;
  towerName = Battle()->towerTypes->Name(0, tower);
  std::string name = Name(0, weapon);
  return GetInfo(towerName + "/" + name + ".weapon");
}

void CWeaponFactory::GetTasks(const CWeaponTask::Source &source, const SubtaskPath &path, std::vector<CWeaponTask *> &out,
                              const CEnabledSubtaskFilter *enabled) {
  SWeaponInfo *info = GetInfo(source.type.tower, source.type.weapon);
  WeaponTaskNode *tasks = info->upgraded[source.upgrades.first][source.upgrades.second];
  if (!tasks) {
    std::string name = Name(0, source.type.weapon);
    tasks = info->tasks->Clone(0);
    unsigned done[2] = {source.upgrades.first, source.upgrades.second};
    for (unsigned p = 0; p < 2; ++p)
      for (unsigned i = 0; i < done[p]; ++i) UpgradeTasks(info->upgrades[p][i], tasks, source);
    if (skin) UseSkin(tasks, skin->sprites);
    info->upgraded[source.upgrades.first][source.upgrades.second] = tasks;
  }
  WeaponTaskNode *node = tasks->Find(path);
  unsigned n = node->children.size();
  out.reserve(n);
  for (unsigned i = 0; i < n; ++i) {
    if (!enabled || enabled->Accepts((const void *)(size_t)i)) {
      CWeaponTask *t = node->children[i]->task->Clone();
      t->source.upgrades = source.upgrades;
      t->source.type = source.type;
      out.push_back(t);
    }
  }
}

void CWeaponFactory::UpgradeTasks(json_spirit::mArray &changes, WeaponTaskNode *tasks, const CWeaponTask::Source &source) {
  SubtaskPath *path = 0;
  unsigned weapon = source.type.weapon;
  unsigned operation, kind;
  for (unsigned i = 0; i < changes.size(); ++i) {
    reader.SetArray(changes);
    json_spirit::mObject change;
    reader.ReadElement(change, i);
    reader.SetObject(change);
    reader.Read(operation, "Operation", *this, 4);
    std::vector<int> least;
    bool limited = reader.TryRead(least, "RequiresMinUpgradeCounters");
    if (!limited || (source.upgrades.first >= least[0] && source.upgrades.second >= least[1])) {
      switch (operation) {
      case 1: {
        delete path;
        path = new SubtaskPath(weapon);
        std::vector<int> place;
        reader.Read(place, "Location");
        for (unsigned j = 0, n = place.size(); j < n; ++j) path->indices.push_back(place[j]);
        break;
      }
      case 2: {
        delete path;
        path = new SubtaskPath(weapon);
        reader.Read(kind, "Type", *this, 2);
        WeaponTaskNode *node = tasks->FindKind(kind);
        if (node) {
          *path = node->path;
        } else {
          delete path;
          path = 0;
        }
        break;
      }
      case 4:
        if (path) {
          reader.Reset();
          reader.adjustments = &change;
          WeaponTaskNode *node = tasks->Find(*path);
          ReadTask(change, node, true, operation);
          reader.Reset();
        }
        break;
      case 8:
        if (path) {
          reader.SetObject(change);
          WeaponTaskNode *node = tasks->Find(*path);
          ReadTask(change, node, true, operation);
        }
        break;
      }
    }
  }
  delete path;
}

void CWeaponFactory::ReadTasks(json_spirit::mArray tasks, WeaponTaskNode *under) {
  reader.SetArray(tasks);
  for (unsigned i = 0; i < tasks.size(); ++i) {
    reader.SetArray(tasks);
    json_spirit::mObject task;
    reader.ReadElement(task, i);
    WeaponTaskNode *node = new WeaponTaskNode;
    reader.SetObject(task);
    ReadTask(task, node, false, 0);
    under->children.push_back(node);
  }
}

CWeaponTaskMovement *CWeaponFactory::ReadMovement(CWeaponTaskMovement *old, unsigned operation) {
  unsigned kind = 0;
  reader.Read(kind, "Type", *this, 5);
  switch (kind) {
  case kForwardMovement: {
    if (old && old->type != kForwardMovement) {
      delete old;
      old = 0;
    }
    CForwardMovement *m = old ? static_cast<CForwardMovement *>(old) : new CForwardMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.TryRead(m->cutOff, "CutOffDistance");
    reader.adjustmentScale = reader.propertyScale = 1;
    reader.TryRead(m->acceleration, "SpeedDecay");
    reader.TryRead(m->bounces, "KeepOnScreen");
    reader.TryRead(m->radius, "KeepOnScreenBuffer");
    reader.TryRead(m->ends, "TerminateOnCutOffEnd");
    json_spirit::mArray direction;
    if (reader.TryRead(direction, "Direction")) {
      if (operation == 4) reader.arrayAdjustments = &direction;
      else reader.SetArray(direction);
      reader.ReadElement(m->direction.x, 0);
      reader.ReadElement(m->direction.y, 1);
      m->ownDirection = true;
    }
    old = m;
    break;
  }
  case kRotateAroundTowerMovement: {
    if (old && old->type != kRotateAroundTowerMovement) {
      delete old;
      old = 0;
    }
    CRotateAroundTowerMovement *m = old ? static_cast<CRotateAroundTowerMovement *>(old)
        : new CRotateAroundTowerMovement;
    reader.Read(m->radius, "Offset");
    reader.Read(m->startAngle, "InitialAngle");
    reader.Read(m->speed, "Speed");
    reader.TryRead(m->ends, "TerminateOnCompletedRevolution");
    old = m;
    break;
  }
  case kGoToTargetMovement: {
    if (old && old->type != kGoToTargetMovement) {
      delete old;
      old = 0;
    }
    CGoToTargetMovement *m = old ? static_cast<CGoToTargetMovement *>(old) : new CGoToTargetMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    float speed = m->GetSpeed();
    reader.Read(speed, "Speed");
    m->SetSpeed(speed);
    float range = m->GetRange();
    reader.Read(range, "NextTargetRange");
    m->SetRange(range);
    reader.adjustmentScale = reader.propertyScale = 1;
    bool endsAlone = m->GetEndsAlone();
    reader.Read(endsAlone, "DestroyWhenNoTarget");
    m->SetEndsAlone(endsAlone);
    old = m;
    break;
  }
  case kTargetMovement: {
    if (old && old->type != kTargetMovement) {
      delete old;
      old = 0;
    }
    CTargetMovement *m = old ? static_cast<CTargetMovement *>(old) : new CTargetMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.Read(m->cutOff, "CutOffDistance");
    reader.Read(m->turnSpeed, "TurnSpeed");
    reader.Read(m->range, "TargetRange");
    reader.TryRead(m->findsOwnTarget, "SeekNewTarget");
    reader.TryRead((unsigned &)m->mode, "TargetMode", *Battle()->towerTypes, 1);
    reader.adjustmentScale = reader.propertyScale = 1;
    reader.Read(m->arc, "SeekAngle");
    reader.TryRead(m->endsAlone, "TerminateOnNoTarget");
    reader.TryRead(m->leavesCarrier, "ActivateCutOffFromSpotter");
    old = m;
    break;
  }
  case kMotionCurveMovement: {
    if (old && old->type != kMotionCurveMovement) {
      delete old;
      old = 0;
    }
    CMotionCurveMovement *m = old ? static_cast<CMotionCurveMovement *>(old) : new CMotionCurveMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.adjustmentScale = reader.propertyScale = 1;
    reader.Read(m->ends, "TerminateAtEndOfCurve");
    reader.TryRead(m->scales, "ScaleCurvesByDirection");
    reader.TryRead(m->mostDelay, "RandomDelay");
    reader.TryRead(m->angle, "AngleOffset");
    json_spirit::mArray curves;
    reader.Read(curves, "Curves");
    m->Clear();
    for (unsigned i = 0; i < curves.size(); ++i) {
      reader.SetArray(curves);
      json_spirit::mArray curve;
      reader.ReadElement(curve, i);
      reader.SetArray(curve);
      std::vector<Vec2> points;
      for (unsigned j = 0; j < curve.size(); ++j) {
        std::vector<double> at;
        reader.ReadElement(at, j);
        points.push_back(Vec2(at[0], at[1]));
      }
      m->Add(CBezierCurve(points[0], points[1], points[2], points[3]));
    }
    old = m;
    break;
  }
  case kReturnToSenderMovement: {
    if (old && old->type != kReturnToSenderMovement) {
      delete old;
      old = 0;
    }
    CReturnToSenderMovement *m = old ? static_cast<CReturnToSenderMovement *>(old) : new CReturnToSenderMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.Read(m->returnSpeed, "ReturnSpeed");
    reader.adjustmentScale = reader.propertyScale = 1;
    reader.TryRead(m->turnsMOABs, "TargetShouldFaceWeapon");
    if (reader.TryRead(m->homeRadius, "TargetSize")) {
      m->hitRadius = 1;
      m->endsNear = true;
    }
    reader.TryRead(m->startsAtTarget, "StartOnTarget");
    old = m;
    break;
  }
  case kMoveToTouchMovement: {
    if (old && old->type != kMoveToTouchMovement) {
      delete old;
      old = 0;
    }
    CMoveToTouchMovement *m = old ? static_cast<CMoveToTouchMovement *>(old) : new CMoveToTouchMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.adjustmentScale = reader.propertyScale = 1;
    old = m;
    break;
  }
  case kBeeMovement: {
    if (old && old->type != kBeeMovement) {
      delete old;
      old = 0;
    }
    CBeeMovement *m = old ? static_cast<CBeeMovement *>(old) : new CBeeMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.Read(m->returnSpeed, "ReturnSpeed");
    reader.adjustmentScale = reader.propertyScale = 1;
    old = m;
    break;
  }
  case kBeeSwarmMovement: {
    if (old && old->type != kBeeSwarmMovement) {
      delete old;
      old = 0;
    }
    CBeeSwarmMovement *m = old ? static_cast<CBeeSwarmMovement *>(old) : new CBeeSwarmMovement;
    reader.adjustmentScale = reader.propertyScale = 0.625f;
    reader.Read(m->speed, "Speed");
    reader.Read(m->range, "TargetRange");
    reader.adjustmentScale = reader.propertyScale = 1;
    old = m;
    break;
  }
  }
  return old;
}

void CWeaponFactory::ReadTask(const json_spirit::mObject &object, WeaponTaskNode *node, bool isUpgrade, unsigned operation) {
  try {
    CWeaponTask *&task = node->task;
    unsigned kind;
    if (isUpgrade) {
      reader.optional = true;
      kind = task->kind;
    } else {
      reader.Read(kind, "Type", *this, 2);
    }
    switch (kind) {
    case 0:
    case 0x10:
    case 0x1f: {
      SSpriteInfo *info = 0;
      SCompoundSpriteDef *def = 0;
      CTextureManager *textures = systems->textures;
      if (textures) {
        std::string file;
        if (reader.TryRead(file, "GraphicName")) info = textures->GetSpriteInfoPtr("InGame", file);
        else if (reader.TryRead(file, "SpriteFile"))
          def = textures->GetCompoundSprite("Assets/JSON/WeaponSprites/", file, true);
      }
      CProjectile *t;
      if (isUpgrade) {
        t = static_cast<CProjectile *>(task);
        if (info) t->SetSprite(info);
        else if (def) t->SetSprite(def);
      } else if (kind == 0x10) {
        t = def ? new CHarpoon(Vec2(0, 0), def, this) : new CHarpoon(Vec2(0, 0), info, this);
      } else if (kind == 0x1f) {
        t = def ? new CRBELimitedProjectile(Vec2(0, 0), def, this) : new CRBELimitedProjectile(Vec2(0, 0), info, this);
        unsigned most = 0;
        reader.TryRead(most, "MaxRBE");
        static_cast<CRBELimitedProjectile *>(t)->most = most;
      } else {
        t = def ? new CProjectile(Vec2(0, 0), def, this) : new CProjectile(Vec2(0, 0), info, this);
      }
      unsigned pierce = t->pierce;
      reader.Read(pierce, "NumPersists");
      reader.TryRead(t->hitsAfterArrival, "OnlyCollidePastCutOff");
      reader.TryRead(t->endsWithTower, "TerminateOnTowerRemoved");
      reader.Read(t->endsUsedUp, "TerminateOnZeroPersists");
      reader.Read((unsigned &)t->hitMode, "CollisionType", *this, 3);
      reader.TryRead((unsigned &)t->passes, "IgnoreStatusEffect", *Battle()->bloonTypes, 1);
      reader.TryRead((unsigned &)t->layer, "DrawLayer", *this, 6);
      reader.TryRead(t->loops, "LoopAnimation");
      if (reader.TryRead(t->spread, "SpreadAngle")) t->spreads = true;
      reader.TryRead(t->turn, "SpinRate");
      reader.TryRead(t->onlyTarget, "CollidesOnlyWithTarget");
      reader.TryRead(t->fixedPierce, "ForcePersists");
      reader.TryRead(t->endNeedsUsedUp, "OnlyFireTerminateTasksOnZeroPersists");

      if (!reader.TryRead(t->radius, "Radius") && !isUpgrade) {
        if (info) t->radius = info->height * 0.5f;
        else t->radius = 5;
      }
      t->pierce = pierce;
      reader.TryRead(t->endsWithRound, "RemoveOnRoundEnd");
      reader.TryRead(t->refills, "GrowsOnRoundEnd");
      reader.TryRead((unsigned &)t->refill, "AmountToGrow");
      reader.TryRead((unsigned &)t->mostPierce, "MaxGrowth");
      if (reader.TryRead(t->hasLifetime, "HasLimitedDuration")) reader.Read(t->lifetime, "LimitedDuration");
      if (reader.TryRead(t->randomAngle, "HasRandomOrientation")) reader.Read(t->randomAngle, "HasRandomOrientation");
      reader.TryRead(t->fixedAngle, "HasFixedAngle");
      json_spirit::mArray levels;
      if (reader.TryRead(levels, "GraphicsAtPierceLevels")) {
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mArray level;
          reader.ReadElement(level, i);
          float time;
          int left;
          reader.SetArray(level);
          reader.ReadElement(time, 0);
          reader.ReadElement(left, 1);
          t->timesByPierce[left] = time;
          reader.SetObject(object);
        }
      }
      json_spirit::mArray hits, ends;
      if (reader.TryRead(hits, "TasksToProcessOnCollision")) {
        reader.SetArray(hits);
        for (size_t i = 0; i < hits.size(); ++i) {
          unsigned subtask = hits[i].get_int();
          t->subtasks.push_back(subtask);
        }
        reader.SetObject(object);
      }
      if (reader.TryRead(ends, "TasksToProcessOnTerminate")) {
        reader.SetArray(ends);
        for (size_t i = 0; i < ends.size(); ++i) {
          unsigned subtask = ends[i].get_int();
          t->endSubtasks.push_back(subtask);
        }
        reader.SetObject(object);
      }
      task = t;
      break;
    }
    case 2: {
      CApplyDamageTask *t = isUpgrade ? static_cast<CApplyDamageTask *>(task) : new CApplyDamageTask(this);
      reader.Read((unsigned &)t->damageTypes, "DamageType", *this, 1);
      reader.Read(t->damage, "Amount");
      json_spirit::mObject filter;
      if (reader.TryRead(filter, "TargetingFilter")) {
        reader.SetObject(filter);
        json_spirit::mObject include, exclude;
        if (reader.TryRead(include, "Include")) {
          ReadTargetingFilter(include, t->targets, 0);
          reader.SetObject(filter);
        }
        if (reader.TryRead(exclude, "Exclude")) {
          ReadTargetingFilter(exclude, t->targets, 1);
          reader.SetObject(filter);
        }
      }
      reader.SetObject(object);
      task = t;
      break;
    }
    case 0x21: {
      CDamageSpreadTask *t = isUpgrade ? static_cast<CDamageSpreadTask *>(task) : new CDamageSpreadTask(this);
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      reader.Read(t->radius, "Range");
      reader.adjustmentScale = reader.propertyScale = 1;
      reader.Read((unsigned &)t->most, "MaxTargets");
      reader.Read(t->damage, "Amount");
      reader.Read((unsigned &)t->damageTypes, "DamageType", *this, 1);
      reader.Read(t->bossScale, "BossDamageMod");
      task = t;
      break;
    }
    case 3: {
      CApplyStatusEffectTask *t = isUpgrade ? static_cast<CApplyStatusEffectTask *>(task) : new CApplyStatusEffectTask(this);
      const CBloonFactory &bloons = *Battle()->bloonTypes;
      reader.Read((unsigned long &)t->flag, "Status", bloons, 1);
      reader.TryRead(t->duration, "Duration");
      reader.TryRead(t->interval, "DamageRate");
      reader.TryRead(t->layers, "NumPersists");
      reader.TryRead(t->glueTime, "InitialTimer");
      reader.TryRead(t->speed, "SpeedScale");
      reader.TryRead(t->chance, "PercentageChance");
      reader.TryRead((unsigned &)t->spreads, "ViralDepth");
      reader.TryRead(t->flag1bc, "Kill");
      reader.TryRead(t->damage, "Amount");
      reader.TryRead(t->allLayers, "ShredsMultipleLayers");
      reader.TryRead(t->mostAge, "BloonLifetime");
      reader.TryRead((unsigned &)t->weaponDelay, "ApplyDelay");
      reader.TryRead((unsigned &)t->when, "FireMode", *this, 8);
      reader.TryRead(t->force, "IgnoreImmunity");
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      reader.TryRead(t->range, "RangeFromTower");
      t->flag1bd |= reader.TryRead(t->bossSpeed, "TargetSpeed");
      reader.adjustmentScale = reader.propertyScale = 1;
      json_spirit::mObject filter;
      if (reader.TryRead(filter, "TargetingFilter")) {
        reader.SetObject(filter);
        json_spirit::mObject include, exclude;
        if (reader.TryRead(include, "Include")) {
          ReadTargetingFilter(include, t->targets, 0);
          reader.SetObject(filter);
        }
        if (reader.TryRead(exclude, "Exclude")) {
          ReadTargetingFilter(exclude, t->targets, 1);
          reader.SetObject(filter);
        }
      }
      reader.SetObject(object);
      task = t;
      break;
    }
    case 4: {
      CRemoveStatusEffectTask *t = isUpgrade ? static_cast<CRemoveStatusEffectTask *>(task)
          : new CRemoveStatusEffectTask(this);
      const CBloonFactory &bloons = *Battle()->bloonTypes;
      reader.Read((unsigned &)t->flags, "Status", bloons, 1);
      task = t;
      break;
    }
    case 1: {
      CMultiFireTask *t = isUpgrade ? static_cast<CMultiFireTask *>(task) : new CMultiFireTask(this);
      reader.Read(t->step, "AngleIncrement");
      reader.Read(t->angle, "InitialOffset");
      reader.Read(t->count, "FireCount");
      reader.TryRead(t->interval, "ShotDelay");
      reader.TryRead(t->retargets, "AcquireTarget");
      reader.TryRead(t->aims, "AimAtTarget");
      reader.TryRead(t->sharesHits, "MarkIDForProjectiles");
      json_spirit::mArray offsets;
      if (reader.TryRead(offsets, "Offsets")) {
        reader.SetArray(offsets);
        if (operation == 8) {
          t->muzzles.clear();
          t->muzzleAngles.clear();
        }
        for (unsigned i = 0; i < offsets.size(); ++i) {
          json_spirit::mArray offset;
          reader.ReadElement(offset, i);
          Vec2 at;
          at.x = offset[0].get_real();
          at.y = offset[1].get_real();
          t->muzzles.push_back(at);
          t->muzzleAngles.push_back(at.Angle());
        }
        reader.SetObject(object);
      }
      reader.TryRead(t->muzzlesAim, "AimOffsetsAtTarget");
      task = t;
      break;
    }
    case 5: {
      CAreaOfEffectTask *t = isUpgrade ? static_cast<CAreaOfEffectTask *>(task) : new CAreaOfEffectTask(this);
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      reader.Read(t->radius, "Range");
      reader.adjustmentScale = reader.propertyScale = 1;
      reader.Read(t->maxTargets, "MaxTargets");
      reader.TryRead(t->rangeModifiers, "UseRangeModifier");
      reader.TryRead(t->hitsHidden, "CanHitLead");
      task = t;
      break;
    }
    case 6: {
      CRandomFireTask *t = isUpgrade ? static_cast<CRandomFireTask *>(task) : new CRandomFireTask(this);
      if (!reader.TryRead(t->onTrack, "OnlyTargetPathLocations")) {
        if (reader.TryRead(t->forTower, "OnlyTargetPlacementLocations"))
          reader.Read(t->towerType, "PlacementTowerType", *Battle()->towerTypes, 0);
      }
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      reader.Read(t->radius, "Range");
      reader.adjustmentScale = reader.propertyScale = 1;
      reader.Read(t->exact, "FireFullRange");
      reader.TryRead(t->startsThere, "TargetIsWeaponTaskOrigin");
      reader.TryRead(t->least, "MinimumRange");
      std::vector<double> delays;
      if (reader.TryRead(delays, "WaitTimeRange")) {
        t->minDelay = delays[0];
        t->maxDelay = delays[1];
      }
      task = t;
      break;
    }
    case 7: {
      CTimerFireTask *t = isUpgrade ? static_cast<CTimerFireTask *>(task) : new CTimerFireTask(this);
      reader.Read(t->delay, "TimeDelay");
      bool hasTime = reader.TryRead(t->time, "InitialTime");
      if (!hasTime) t->time = t->delay;
      std::vector<std::string> names;
      std::string file;
      if (reader.TryRead(names, "SpriteList")) FindSprites(t->frames, names, "InGame");
      if (reader.TryRead(file, "CompoundSprite"))
        t->SetSprite(textures->GetCompoundSprite("Assets/JSON/TowerSprites/", file, true));
      reader.TryRead(t->repeats, "Loops");
      if (reader.TryRead(t->times, "NumLoops")) t->timesLeft = t->times;
      task = t;
      break;
    }
    case 8: {
      CEffectTask *t = 0;
      std::string file;
      if (isUpgrade) t = static_cast<CEffectTask *>(task);
      reader.TryRead(file, "SpriteFile");
      if (file != "") {
        std::string folder("Assets/JSON/WeaponSprites/");
        size_t slash = file.find_last_of("/");
        if (slash != std::string::npos) {
          folder = std::string(file.begin(), file.begin() + (slash + 1));
          file = std::string(file.begin() + (slash + 1), file.end());
        }
        SCompoundSpriteDef *def = systems->textures->GetCompoundSprite(folder, file, true);
        if (def && isUpgrade) t->SetSprite(def);
        else if (!isUpgrade) t = new CEffectTask(def, this);
      } else if (reader.TryRead(file, "Graphic")) {
        SSpriteInfo *info = systems->textures->GetSpriteInfoPtr("InGame", file);
        if (info && isUpgrade) t->SetSprite(info);
        else if (!isUpgrade) t = new CEffectTask(info, this);
      }
      std::string audio = "";
      reader.TryRead(audio, "Audio");
      if (file == "Explosion.json") t->sound = 1;
      else if (audio == "ANGRY_SQUIRREL") t->sound = 0xe;
      float scale = 1;
      if (reader.TryRead(scale, "Scale")) t->size = scale;
      int times = 1;
      if (reader.TryRead(times, "LoopCount")) t->times = times;
      reader.TryRead((unsigned &)t->layer, "DrawLayer", *this, 6);
      reader.TryRead(t->turns, "UseDirection");
      reader.TryRead(t->onTower, "AppliedToTower");
      std::vector<double> place;
      if (reader.TryRead(place, "Position")) t->SetPlace(Vec2(place[0], place[1]));
      reader.TryRead(t->loops, "LoopForever");
      reader.TryRead(t->duration, "Duration");
      reader.TryRead(t->start, "AnimationStartTime");
      task = t;
      break;
    }
    case 9: {
      CTextEffectTask *t = isUpgrade ? static_cast<CTextEffectTask *>(task) : new CTextEffectTask(this);
      std::string text;
      reader.Read(text, "Text");
      std::string font;
      reader.Read(font, "Font");
      ColourRatio rgb(1, 1, 1);
      json_spirit::mArray colour;
      if (reader.TryRead(colour, "Colour")) {
        reader.SetArray(colour);
        reader.ReadElement(rgb.r, 0);
        reader.ReadElement(rgb.g, 1);
        reader.ReadElement(rgb.b, 2);
        reader.SetObject(object);
      }
      bool fades;
      if (reader.TryRead(fades, "Fade") && fades) {
        float fadeTime = 1;
        reader.TryRead(fadeTime, "FadeTime");
        bool eases = false;
        reader.TryRead(eases, "EaseFade");
        float delay = 0;
        reader.TryRead(delay, "FadeDelay");
        t->SetFade(fades, fadeTime, eases, delay);
      }
      if (!isUpgrade || font != "")
        t->SetUpText(Battle()->fonts->Get(font), "", CColour(int(rgb.r * 255), int(rgb.g * 255), int(rgb.b * 255), 255));
      t->SetText(text);
      task = t;
      break;
    }
    case 0xa: {
      CBloonSpawnedEventWeaponTask *t = isUpgrade ? static_cast<CBloonSpawnedEventWeaponTask *>(task)
          : new CBloonSpawnedEventWeaponTask(this);
      float duration = 0;
      reader.Read(duration, "Duration");
      t->time = duration;
      task = t;
      break;
    }
    case 0xb: {
      CRayIntersectionTask *t = isUpgrade ? static_cast<CRayIntersectionTask *>(task) : new CRayIntersectionTask(this);
      task = t;
      break;
    }
    case 0xc: {
      CChainWeaponTask *t = isUpgrade ? static_cast<CChainWeaponTask *>(task) : new CChainWeaponTask(this);
      reader.Read(t->chains, "NumPersists");
      reader.Read(t->jumps, "NumJumps");
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      reader.Read(t->range, "CutOffDistance");
      reader.adjustmentScale = reader.propertyScale = 1;
      task = t;
      break;
    }
    case 0xd: {
      SSpriteInfo *info = 0;
      SCompoundSpriteDef *def = 0;
      if (textures) {
        std::string file;
        if (reader.TryRead(file, "GraphicName")) info = textures->GetSpriteInfoPtr("InGame", file);
        else if (reader.TryRead(file, "SpriteFile")) {
          std::string folder("Assets/JSON/WeaponSprites/");
          size_t slash = file.find_last_of("/");
          if (slash != std::string::npos) {
            folder = std::string(file.begin(), file.begin() + (slash + 1));
            file = std::string(file.begin() + (slash + 1), file.end());
          }
          def = textures->GetCompoundSprite(folder, file, true);
        }
      }
      CCollectableTask *t;
      if (isUpgrade) {
        t = static_cast<CCollectableTask *>(task);
        if (info) t->SetSprite(info);
        else if (def) t->SetSprite(def);
      } else {
        t = def ? new CCollectableTask(def, this) : new CCollectableTask(info, this);
      }
      std::vector<double> money;
      if (reader.TryRead(money, "MoneyRange")) {
        t->moneyRange.least = money[0];
        t->moneyRange.most = money[1];
      }
      std::vector<double> lives;
      if (reader.TryRead(lives, "LivesRange")) {
        t->livesRange.least = lives[0];
        t->livesRange.most = lives[1];
      }
      std::vector<double> monkeyMoney;
      if (reader.TryRead(monkeyMoney, "MonkeyMoneyRange")) {
        t->monkeyMoneyRange.least = monkeyMoney[0];
        t->monkeyMoneyRange.most = monkeyMoney[1];
      }
      reader.TryRead(t->moneyScale, "MoneyMultiplier");
      reader.TryRead(t->livesScale, "LivesMultiplier");
      reader.TryRead(t->monkeyMoneyScale, "MonkeyMoneyMultiplier");
      reader.TryRead(t->givesAgent, "AgentAward");
      reader.TryRead(t->lifetime, "Duration");
      reader.TryRead(t->unknown1e8, "CollectionRadius");
      reader.TryRead(t->unknown1ef, "ClickOnly");
      reader.TryRead(t->touchFetches, "AllowMagnetCollection");
      reader.TryRead(t->toBank, "Bank");
      reader.TryRead(t->monkeyMoneyOfWeapon, "MonkeyMoneyAward");
      reader.TryRead(t->takesItself, "GivesCashWhenExpired");
      reader.TryRead(t->growth, "BonusMultiplierForManualCollection");
      reader.TryRead(t->loops, "LoopAnimation");
      reader.TryRead((unsigned &)t->layer, "DrawLayer", *this, 6);
      task = t;
      break;
    }
    case 0xe: {
      CLaunchAircraftTask *t = isUpgrade ? static_cast<CLaunchAircraftTask *>(task) : new CLaunchAircraftTask(this);
      reader.Read(t->type, "Aircraft");
      reader.TryRead(t->path, "PathIndex");
      reader.TryRead(t->most, "MaxAircraft");
      reader.TryRead(t->homing, "UseTargetPath");
      reader.TryRead(t->spreads, "EvenlySpace");
      reader.TryRead(t->reloads, "ResetToIdle");
      std::vector<double> origin;
      if (reader.TryRead(origin, "PathOrigin")) {
        t->place = Vec2(origin[0], origin[1]);
        t->atPlace = true;
      }
      json_spirit::mArray path;
      if (reader.TryRead(path, "Path")) {
        std::vector<CLaunchAircraftTask::Area> points;
        for (unsigned i = 0; i < path.size(); ++i) {
          reader.SetArray(path);
          json_spirit::mArray point;
          reader.ReadElement(point, i);
          reader.SetArray(point);
          json_spirit::mArray x, y;
          reader.ReadElement(x, 0);
          reader.ReadElement(y, 1);
          Vec2 xs;
          reader.SetArray(x);
          reader.ReadElement(xs.x, 0);
          reader.ReadElement(xs.y, 1);
          reader.SetArray(point);
          Vec2 ys;
          reader.SetArray(y);
          reader.ReadElement(ys.x, 0);
          reader.ReadElement(ys.y, 1);
          points.push_back(CLaunchAircraftTask::Area(xs, ys));
        }
        t->points = points;
        t->ownPath = true;
      }
      reader.TryRead(t->homing, "UseTargetPath");
      task = t;
      break;
    }
    case 0xf: {
      CApplyTowerModifierTask *t = isUpgrade ? static_cast<CApplyTowerModifierTask *>(task)
          : new CApplyTowerModifierTask(this);
      std::vector<double> area;
      reader.adjustmentScale = reader.propertyScale = 0.625f;
      if (reader.TryRead(t->range, "Range")) {
        t->isArea = false;
      } else {
        reader.adjustmentScale = reader.propertyScale = 1;
        if (reader.TryRead(area, "Area")) {
          float width = area[0], height = area[1];
          t->width = width;
          t->height = height;
          t->isArea = true;
        }
      }
      reader.adjustmentScale = reader.propertyScale = 1;
      reader.Read((unsigned &)t->list, "PriorityLevel");
      reader.Read(t->endsWithUpgrade, "TerminateOnUserUpgrade");
      reader.TryRead(t->endsWithTargetMode, "TerminateOnUserTargetChange");
      reader.TryRead(t->duration, "Duration");
      reader.TryRead(t->ownTower, "ApplyToUserTower");
      reader.TryRead(t->towersLeft, "NumPersists");
      reader.TryRead(t->newTowers, "ModifyNewlySpawnedTowers");
      reader.TryRead(t->movedTowers, "ModifyMovingTowers");
      reader.TryRead(t->atPlace, "TargetIsWeaponTaskOrigin");
      reader.TryRead(t->notOwnTower, "CanApplyToUserTower");
      reader.TryRead(t->replaces, "ReplacesPriorityLevel");
      if (operation == 8) t->modifier = CTowerStatModifier();
      Battle()->towerTypes->ReadModifier(object, t->modifier, t->filter);
      reader.SetObject(object);
      task = t;
      break;
    }
    case 0x11: {
      CSacrificeTask *t = isUpgrade ? static_cast<CSacrificeTask *>(task) : new CSacrificeTask(this);
      std::string file;
      if (reader.TryRead(file, "SpriteFile")) {
        std::string folder("Assets/JSON/WeaponSprites/");
        size_t slash = file.find_last_of("/");
        if (slash != std::string::npos) {
          folder = std::string(file.begin(), file.begin() + (slash + 1));
          file = std::string(file.begin() + (slash + 1), file.end());
        }
        t->SetSprite(systems->textures->GetCompoundSprite(folder, file, true));
      }
      task = t;
      break;
    }
    case 0x12: {
      CAddChildSprite *t = isUpgrade ? static_cast<CAddChildSprite *>(task) : new CAddChildSprite(this);
      std::string file;
      reader.Read(file, "SpriteName");
      json_spirit::mArray unused;
      const std::string folder("Assets/JSON/TowerSprites/");
      t->SetSprite(systems->textures->GetCompoundSprite(folder, file, true));
      task = t;
      break;
    }
    case 0x13: {
      CChangeTerrainTask *t = isUpgrade ? static_cast<CChangeTerrainTask *>(task) : new CChangeTerrainTask(this);
      if (reader.TryRead(t->radius, "Radius")) t->isArea = false;
      std::vector<double> area;
      if (reader.TryRead(area, "Area")) {
        t->size = Vec2(area[0], area[1]);
        t->isArea = true;
      }
      reader.Read((unsigned &)t->terrain, "Mask", *this, 7);
      task = t;
      break;
    }
    case 0x14: {
      CCreateTowerTask *t = isUpgrade ? static_cast<CCreateTowerTask *>(task) : new CCreateTowerTask(this);
      reader.Read(t->towerType, "TowerType", *Battle()->towerTypes, 0);
      std::vector<int> colour;
      reader.Read(colour, "TowerColour");
      t->colour = CColour(colour[0], colour[1], colour[2], colour[3]);
      if (reader.TryRead(t->duration, "TowerLifetime")) t->hasDuration = true;
      reader.TryRead(t->hasSource, "HasParentTower");
      reader.TryRead(t->copiesUpgrades, "UseParentTowerUpgradeLevel");
      task = t;
      break;
    }
    case 0x15: {
      CResetPopCountTask *t = isUpgrade ? static_cast<CResetPopCountTask *>(task) : new CResetPopCountTask(this);
      task = t;
      break;
    }
    case 0x16: {
      CEnableNextWeaponSlotTask *t = isUpgrade ? static_cast<CEnableNextWeaponSlotTask *>(task)
          : new CEnableNextWeaponSlotTask(this);
      reader.TryRead(t->wraps, "Loop");
      reader.TryRead(t->disablesThis, "DisableCurrentSlot");
      task = t;
      break;
    }
    case 0x17: {
      CEnableWeaponSlotTask *t = isUpgrade ? static_cast<CEnableWeaponSlotTask *>(task) : new CEnableWeaponSlotTask(this);
      reader.Read(t->slot, "SlotIndex");
      reader.TryRead(t->enable, "Enable");
      task = t;
      break;
    }
    case 0x18: {
      CResetCooldownWeaponTask *t = isUpgrade ? static_cast<CResetCooldownWeaponTask *>(task)
          : new CResetCooldownWeaponTask(this);
      task = t;
      break;
    }
    case 0x19: {
      CRedeployTowerTask *t = isUpgrade ? static_cast<CRedeployTowerTask *>(task) : new CRedeployTowerTask(this);
      task = t;
      break;
    }
    case 0x1a: {
      CChangeSubtaskEnabledTask *t = isUpgrade ? static_cast<CChangeSubtaskEnabledTask *>(task)
          : new CChangeSubtaskEnabledTask(this);
      reader.TryRead(t->enable, "ToEnable");
      reader.TryRead(t->disable, "ToDisable");
      task = t;
      break;
    }
    case 0x1b: {
      CCollectCollectableTask *t = isUpgrade ? static_cast<CCollectCollectableTask *>(task)
          : new CCollectCollectableTask(this);
      reader.Read(t->radius, "Range");
      reader.Read(t->speed, "Speed");
      reader.TryRead(t->delay, "CollectionDelay");
      reader.TryRead(t->enable, "EnableSlots");
      reader.TryRead(t->addsPop, "AnimateOnCollection");
      task = t;
      break;
    }
    case 0x1e: {
      COverclockTowerTask *t = isUpgrade ? static_cast<COverclockTowerTask *>(task) : new COverclockTowerTask(this);
      task = t;
      break;
    }
    case 0x1c: {
      CRestoreAmmoTask *t = isUpgrade ? static_cast<CRestoreAmmoTask *>(task) : new CRestoreAmmoTask(this);
      reader.TryRead(t->ofCarrier, "Proxied");
      reader.Read(t->amount, "Amount");
      reader.TryRead(t->spreads, "RoundRobin");
      t->oneSlot = reader.TryRead(t->slot, "SlotIndex");
      task = t;
      break;
    }
    case 0x20: {
      CTrapBloonTask *t = isUpgrade ? static_cast<CTrapBloonTask *>(task) : new CTrapBloonTask(this);
      reader.TryRead(t->traps, "RemovesBloon");
      task = t;
      break;
    }
    case 0x22: {
      CTowerBoostTask *t = isUpgrade ? static_cast<CTowerBoostTask *>(task) : new CTowerBoostTask(this);
      task = t;
      break;
    }
    }
    switch (operation) {
    case 0:
      reader.SetObject(object);
      break;
    case 4:
      reader.Reset();
      reader.adjustments = const_cast<json_spirit::mObject *>(&object);
      break;
    case 8:
      reader.SetObject(object);
      break;
    }
    task->SetSystems(Battle());
    json_spirit::mObject movement;
    if (reader.TryRead(movement, "Movement")) {
      if (isUpgrade && operation == 4) reader.adjustments = &movement;
      else reader.SetObject(movement);
      task->movement = ReadMovement(task->movement, operation);
      reader.SetObject(object);
    }
    std::vector<int> disabled;
    if (reader.TryRead(disabled, "DisabledTasks")) {
      if (isUpgrade && operation == 8) task->enabled = CEnabledSubtaskFilter();
      for (unsigned i = 0; i < disabled.size(); ++i) task->enabled.Add(1, FilterRule(1, 1ul << disabled[i], 1));
    }
    if (isUpgrade) {
      reader.optional = false;
    } else {
      json_spirit::mArray tasks;
      if (reader.TryRead(tasks, "Tasks")) ReadTasks(tasks, node);
    }
    task->kind = kind;
  } catch (JSON_PropertyException &) {
  }
}

void CWeaponFactory::FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names,
                                 const char *texture) {
  for (size_t i = 0; names.size() > i; ++i) {
    SSpriteInfo *info = systems->textures->GetSpriteInfoPtr(texture, names[i]);
    out.push_back(info);
  }
}

void CWeaponFactory::ApplyUpgrade(CWeapon *weapon, const json_spirit::mObject &changes, uint32 path) {
  if (!weapon) return;
  // The casts make the copies that the game has.
  SWeaponInfo *info = GetInfo((unsigned long)weapon->GetTower()->type, (uint32)weapon->type);
  try {
    reader.SetObject(changes);
    json_spirit::mArray tasks;
    if (reader.TryRead(tasks, "TaskUpgrade")) {
      UpgradeCounts &have = weapon->upgrades;
      switch (path) {
      case 0:
        if (have.first == 4)
          Logger::Get().Log("Game/Factories/WeaponFactory.cpp", __PRETTY_FUNCTION__, 0x648, "Too many upgrades");
        ++have.first;
        if (info->upgrades[0].size() < have.first) info->upgrades[0].push_back(tasks);
        break;
      case 1:
        if (have.second == 4)
          Logger::Get().Log("Game/Factories/WeaponFactory.cpp", __PRETTY_FUNCTION__, 0x655, "Too many upgrades");
        ++have.second;
        if (info->upgrades[1].size() < have.second) info->upgrades[1].push_back(tasks);
        break;
      }
    }
    reader.SetObject(changes);
    json_spirit::mObject adjust, replace;
    bool replaces = reader.TryRead(replace, "Replace");
    bool adjusts = reader.TryRead(adjust, "Adjust");
    if (replaces || adjusts) {
      reader.Reset();
      if (replaces) reader.SetObject(replace);
      if (adjusts) reader.adjustments = &adjust;
      std::vector<int> least;
      bool limited = reader.TryRead(least, "RequiresMinUpgradeCounters");
      if (limited && (weapon->GetTower()->GetUpgrades(0) < least[0] || weapon->GetTower()->GetUpgrades(1) < least[1])) return;
      {
        reader.adjustmentScale = 0.625f;
        reader.TryRead(weapon->targetRange, "TargetRange");
        reader.adjustmentScale = 1;
        reader.TryRead(weapon->cooldown, "CooldownTime");
        float scale = 1;
        if (reader.TryRead(scale, "CooldownTimeMultiplier")) weapon->cooldown *= scale;
        reader.TryRead(weapon->fireDelay, "FireDelayTime");
        if (reader.TryRead(scale, "FireDelayTimeMultiplier")) weapon->fireDelay *= scale;
        reader.TryRead(weapon->manual, "ManuallyFired");
        reader.TryRead(weapon->mostAmmo, "TotalAmmo");
        reader.TryRead(weapon->bankSize, "MaxMoney");
        reader.TryRead(weapon->interest, "InterestMultiplier");
        reader.TryRead(weapon->sharesRanges, "CanSpotFromOtherTowers");
        unsigned cost = weapon->cost;
        if (reader.TryRead(cost, "CostToFire")) weapon->cost = cost;
        std::string sprite;
        if (reader.TryRead(sprite, "DefaultSprite")) {
          std::string folder("Assets/JSON/TowerSprites/");
          if (skin) {
            SkinSprites::const_iterator i = skin->sprites.find(sprite);
            if (i != skin->sprites.end()) {
              SpriteName from;
              from.name = sprite;
              from.sheet = folder;
              sprite = i->second.folder + i->second.name;
              folder = i->second.sheet;
              replaced[sprite] = from;
            }
          }
          SCompoundSpriteDef *def = textures->GetCompoundSprite(folder, sprite, true);
          if (weapon->sprite) delete weapon->sprite;
          weapon->SetSprite(new CCompoundSprite(Vec2(0, 0), def, 0));
        }
        CBloonStore *store = dynamic_cast<CBloonStore *>(weapon);
        if (store) reader.TryRead(store->size, "BloonStoreCap");
      }
    }
    } catch (JSON_PropertyException &) {
  }
}

// Only fills the cache of upgraded trees.
void CWeaponFactory::Prepare(CWeapon *weapon) {
  std::vector<CWeaponTask *> tasks;
  GetTasks(weapon, tasks);
}

void CWeaponFactory::SetSkin(SProjectileSkinInfo *s) {
  RemoveSkin();
  std::vector<std::pair<std::string, SWeaponInfo *> > infos;
  GetInfos(infos);
  for (std::vector<std::pair<std::string, SWeaponInfo *> >::iterator i = infos.begin(); i != infos.end(); ++i) {
    UseSkin(i->second->tasks, s->sprites);
    for (int a = 0; a < 5; ++a)
      for (int b = 0; b < 5; ++b)
        if (i->second->upgraded[a][b]) UseSkin(i->second->upgraded[a][b], s->sprites);
    CSprite *sprite = i->second->weapon->sprite;
    UseSkin(sprite, s->sprites);
  }
  skin = s;
}

void CWeaponFactory::RemoveSkin() {
  if (!skin) return;
  std::vector<std::pair<std::string, SWeaponInfo *> > infos;
  GetInfos(infos);
  for (std::vector<std::pair<std::string, SWeaponInfo *> >::iterator i = infos.begin(); i != infos.end(); ++i) {
    UseSkin(i->second->weapon->sprite, replaced);
    UseSkin(i->second->tasks, replaced);
    for (int a = 0; a < 5; ++a)
      for (int b = 0; b < 5; ++b)
        if (i->second->upgraded[a][b]) UseSkin(i->second->upgraded[a][b], replaced);
  }
  replaced.clear();
  skin = 0;
}

SWeaponInfo *SWeaponInfo::Clone() const {
  SWeaponInfo *copy = new SWeaponInfo;
  copy->weapon = weapon ? weapon->Clone() : 0;
  copy->tasks = tasks ? tasks->Clone(0) : 0;
  copy->filter = filter;
  for (int a = 0; a < 5; ++a)
    for (int b = 0; b < 5; ++b) copy->upgraded[a][b] = upgraded[a][b] ? upgraded[a][b]->Clone(0) : 0;
  for (std::vector<json_spirit::mArray>::const_iterator i = upgrades[0].begin(); i != upgrades[0].end(); ++i)
    copy->upgrades[0].push_back(*i);
  for (std::vector<json_spirit::mArray>::const_iterator i = upgrades[1].begin(); i != upgrades[1].end(); ++i)
    copy->upgrades[1].push_back(*i);
  return copy;
}

CWeaponFactory *CWeaponFactory::Clone(CGameSystemPointers *s, bool ownInfos) const {
  CWeaponFactory *copy = new CWeaponFactory(ownInfos ? DataPtr() : data);
  copy->reader = reader;
  copy->systems = systems;
  copy->textures = textures;
  copy->json = json;
  copy->folder = folder;
  copy->unknowna0 = unknowna0;
  if (ownInfos)
    for (Data::Infos::iterator i = data->infos.begin(); i != data->infos.end(); ++i)
      copy->data->infos[i->first] = i->second->Clone();
  if (s) copy->SetSystems(s);
  return copy;
}
