// Makes towers from their JSON files.
// MATCH 0x6e28fc _ZN13CTowerFactory7GetInfoENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6e2a04 _ZN13CTowerFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6e63d4 _ZN10STowerInfoC2Ev
// MATCH 0x6e68f4 _ZN19JSON_PropertyReader11ReadElementIdEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEEi
// MATCH 0x6e6c58 _ZN19JSON_PropertyReader11ReadElementINSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEvRNS1_6vectorIT_NS5_IS9_EEEEi
// MATCH 0x6e7000 _ZN19JSON_PropertyReader11ReadElementIiEEvRNSt6__ndk16vectorIT_NS1_9allocatorIS3_EEEEi
// MATCH 0x6e7374 _ZN13CTowerFactory11FindSpritesERNSt6__ndk16vectorIP11SSpriteInfoNS0_9allocatorIS3_EEEERKNS1_INS0_12basic_stringIcNS0_11char_traitsIcEENS4_IcEEEENS4_ISC_EEEEPKc
// MATCH 0x6ec674 _ZN13CTowerFactory10KeepSharedEv
// MATCH 0x6ec680 _ZN13CTowerFactory12ForgetSharedEv
// MATCH 0x6f000c _ZN13CTowerFactoryD2Ev
// MATCH 0x6f00e4 _ZN13CTowerFactoryD0Ev
// MATCH 0x6e74fc _ZN13CTowerFactory11LoadSpritesERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEP10STowerInfo
// NEAR  0x6e7d80 _ZN13CTowerFactory11InstantiateEP10STowerInfo
// MATCH 0x6ec6fc _ZN13CTowerFactory12ApplyUpgradeEP10STowerInfoP10CBaseTowerRK13UpgradeChoiceRKj
// MATCH 0x6ecdb8 _ZNK13CTowerFactory5IsProEm
// MATCH 0x6ece54 _ZNK13CTowerFactory16GetNonProVersionEm
// MATCH 0x6ef9a0 _ZN13CTowerFactory14UpgradeWeaponsEP10CBaseTowerRKNSt6__ndk13mapINS2_12basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEN11json_spirit10Value_implINSA_10Config_mapIS9_EEEENS2_4lessIS9_EENS7_INS2_4pairIKS9_SE_EEEEEERKji
// MATCH 0x6ede54 _ZN13CTowerFactory12UpgradeTowerEP10CBaseTowerP10STowerInfoRKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEER12SUpgradeInfo
// MATCH 0x6ef878 _ZN15CUpgradeFactory3GetENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_
// MATCH 0x6efc90 _ZN12CBaseFactoryI11SWeaponInfo7CWeaponE4MakeENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x6efee0 _ZN12CBaseFactoryI10STowerInfo10CBaseTowerE4MakeENSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x6e8e30 _ZN13CTowerFactory9SetSpriteEP10CBaseTowerP10STowerInfo
// MATCH 0x6e8a60 _ZN13CTowerFactory9AddWeaponEP10STowerInfoP10CBaseTowerNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEESA_jb
// MATCH 0x6e8d30 _ZN13CTowerFactory12MakeAircraftEP10CBaseTowerNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEES8_
// MATCH 0x22a658 _GLOBAL__sub_I_TowerFactory.cpp
// MATCH 0x665b34 _ZN19JSON_PropertyReader16ReadElementValueINSt6__ndk16vectorIN11json_spirit10Value_implINS3_10Config_mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEEvRT_i
// MATCH 0x6efdbc _ZNSt6__ndk16vectorIP11CWeaponSlotNS_9allocatorIS2_EEE7reserveEm
// MATCH 0x6f0d58 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE12SUpgradeInfoEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x6f1038 _ZNSt6__ndk16vectorINS0_IiNS_9allocatorIiEEEENS1_IS3_EEE6assignIPS3_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS3_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
// MATCH 0x6f1690 _ZNSt6__ndk16vectorI10ObfuscatedIiENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x6f1938 _ZNSt6__ndk16vectorI10ObfuscatedIiENS_9allocatorIS2_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS2_RS4_EE
// MATCH 0x6f1ad4 _ZNSt6__ndk16vectorINS_4pairI10ObfuscatedIjES2_IfEEENS_9allocatorIS5_EEE21__push_back_slow_pathIS5_EEvOT_
// MATCH 0x6f1e98 _ZNSt6__ndk16vectorINS_4pairI10ObfuscatedIjES2_IfEEENS_9allocatorIS5_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS5_RS7_EE
// MATCH 0x6f2418 _ZNSt6__ndk16vectorIjNS_9allocatorIjEEE21__push_back_slow_pathIjEEvOT_
// MATCH 0x6f391c _ZNSt6__ndk16vectorIP11CWeaponSlotNS_9allocatorIS2_EEE8__appendEmRKS2_
// MATCH 0x6f3ab8 _ZNSt6__ndk16vectorIP11CWeaponSlotNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x6f0108 _ZThn160_N13CTowerFactoryD1Ev
// MATCH 0x6f0110 _ZThn160_N13CTowerFactoryD0Ev
#include <sstream>
#include <boost/system/error_code.hpp>
#include "game_profile.h"
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/territory_colours.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "status_effect.h"
#include "sprite.h"
#include "game_rules.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "tower_manager.h"
#include "buildings.h"
#include "profile.h"
#include "weapon_task.h"

STowerInfo *CTowerFactory::GetInfo(std::string file) { return CBaseFactory<STowerInfo, CBaseTower>::GetInfo(file); }

STowerInfo *CTowerFactory::Create(const json_spirit::mObject &object) {
  STowerInfo *info = new STowerInfo;
  try {
    json_spirit::mArray upgrades, prices, gateways, pictures;
    reader.SetObject(object);

    bool isAircraft = false;
    reader.TryRead(isAircraft, "IsAircraft");
    const bool aircraft = isAircraft;
    CBaseTower *tower;
    if (aircraft) {
      CAircraft *a = new CAircraft;
      if (reader.TryRead((unsigned &)a->mode, "InitialFlightMode", *this, 3)) a->unknown308 = true;
      else a->mode = CAircraft::kPath;
      reader.TryRead(a->leaves, "TerminateAtEndOfPath");
      reader.TryRead(a->pathScale, "AircraftRadius");
      reader.TryRead(a->speed, "AircraftSpeed");
      reader.TryRead(a->kind, "DefaultFlightPath");
      std::vector<std::string> modes;
      reader.TryRead(modes, "AvailableFlightModes");
      for (unsigned i = 0; i < modes.size(); ++i) a->allowedModes.push_back(Find(3, modes[i]));
      tower = a;
    } else {
      tower = new CBaseTower;
    }
    info->tower = tower;
    tower->isAircraft = aircraft;
    reader.TryRead(info->tower->noUpgrades, "IsAgent");
    std::string name;
    reader.Read(name, "TypeName");
    reader.TryRead(info->isNew, "NewTower");
    reader.Read(tower->type, "TypeName", *this, 0);
    reader.Read((unsigned &)tower->targetMode, "TargetingMode", *this, 1);
    reader.Read(tower->firesFromTarget, "TargetIsWeaponOrigin");
    reader.TryRead(tower->popsToGo, "DestroyAfterPops");
    reader.Read(info->weapons, "DefaultWeapons");
    reader.TryRead(tower->escapeSlots, "SlotsToFireOnBloonEscape");
    reader.TryRead(tower->everyNthSlots, "SlotsToFireEveryNShots");
    reader.TryRead(tower->goneSlots, "SlotsToFireOnDestroyAfterPops");
    reader.TryRead(tower->everyShots, "NumberOfShotsToFire");
    reader.TryRead(tower->animatesParts, "PlayAllAnimationsOnFire");
    reader.TryRead(tower->canSpot, "CanSpotForTowers");
    reader.TryRead(info->activeWeapons, "ActiveWeaponSlots");

    json_spirit::mArray offsets;
    if (reader.TryRead(offsets, "WeaponOffsets")) {
      reader.SetArray(offsets);
      for (unsigned i = 0; i < offsets.size(); ++i) {
        std::vector<double> at;
        reader.ReadElement(at, i);
        info->weaponOffsets.push_back(CVec2((float)at[0], (float)at[1]));
      }
      reader.SetObject(object);
    }

    if (!isAircraft) {
      reader.Read(info->icon, "Icon");
      reader.TryRead(info->menuIcon, "UI_Icon");
      if (!tower->noUpgrades) {
        unsigned cost;
        reader.Read(cost, "BaseCost");
        info->cost.Set(cost);
        reader.Read(info->rankToUnlock, "RankToUnlock");

        reader.Read(upgrades, "Upgrades");
        reader.SetArray(upgrades);
        reader.ReadElement(info->upgrades[0], 0);
        reader.ReadElement(info->upgrades[1], 1);
        reader.SetObject(object);

        reader.Read(prices, "UpgradePrices");
        reader.SetArray(prices);
        std::vector<int> costs[2];
        reader.ReadElement(costs[0], 0);
        reader.ReadElement(costs[1], 1);
        for (unsigned i = 0; i < costs[0].size(); ++i) info->upgradeCost[0].push_back(ObfuscatedInt(costs[0][i]));
        for (unsigned i = 0; i < costs[1].size(); ++i) info->upgradeCost[1].push_back(ObfuscatedInt(costs[1][i]));
        reader.SetObject(object);

        if (reader.TryRead(pictures, "UpgradeIcons")) {
          reader.SetArray(pictures);
          std::vector<std::string> names;
          reader.ReadElement(names, 0);
          FindSprites(info->icons[0], names, "upgrade_icons");
          names.clear();
          reader.ReadElement(names, 1);
          FindSprites(info->icons[1], names, "upgrade_icons");
          reader.SetObject(object);
        }
        if (reader.TryRead(pictures, "UpgradeAvatars")) {
          reader.SetArray(pictures);
          std::vector<std::string> names;
          reader.ReadElement(names, 0);
          FindSprites(info->avatars[0], names, "in_game_hud");
          names.clear();
          reader.ReadElement(names, 1);
          FindSprites(info->avatars[1], names, "in_game_hud");
          reader.SetObject(object);
        }
      }

      if (reader.TryRead(gateways, "UpgradeGateway")) {
        json_spirit::mArray levels;
        reader.SetArray(gateways);
        reader.ReadElement(levels, 0);
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mObject level;
          reader.ReadElement(level, i);
          reader.SetObject(level);
          unsigned rank = 0;
          float xp = 0;
          reader.Read(rank, "Rank");
          reader.Read(xp, "XP");
          info->levels[0].push_back(UpgradeLevel(ObfuscatedUInt(rank), ObfuscatedFloat(xp)));
        }
        reader.SetArray(gateways);
        reader.ReadElement(levels, 1);
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mObject level;
          reader.ReadElement(level, i);
          reader.SetObject(level);
          unsigned rank = 0;
          float xp = 0;
          reader.Read(rank, "Rank");
          reader.Read(xp, "XP");
          info->levels[1].push_back(UpgradeLevel(ObfuscatedUInt(rank), ObfuscatedFloat(xp)));
        }
        reader.SetObject(object);
      }

      reader.TryRead(info->aircraft, "AircraftList");
      reader.Read(tower->inWater, "CanBePlacedInWater");
      reader.Read((bool &)tower->ground.land, "CanBePlacedOnLand");
      reader.Read((bool &)tower->ground.track, "CanBePlacedOnPath");
      reader.TryRead(tower->ignoredByOthers, "CanBeOverlapped");
      reader.TryRead(tower->canStack, "CanBePlacedMultipleTimes");
      reader.TryRead(tower->isRound, "UseRadiusPlacement");
      if (tower->isRound) {
        reader.Read(tower->radius, "PlacementRadius");
      } else {
        reader.Read(tower->width, "PlacementW");
        reader.Read(tower->height, "PlacementH");
      }
    }

    reader.Read(tower->canTargetCamo, "CanTargetCamo");
    reader.Read(tower->turns, "RotatesToTarget");
    reader.TryRead(tower->firesAndGoes, "FireWeaponAndDestroy");
    reader.TryRead(tower->eatenByBoss, "KillOnBloonContact");
    reader.TryRead(tower->eatRadius, "BloonKillRadius");
    reader.TryRead(tower->firesInSequence, "FiresWeaponsInSequence");
    json_spirit::mArray groups;
    if (reader.TryRead(groups, "FiringSequence")) {
      reader.SetArray(groups);
      for (unsigned i = 0; i < groups.size(); ++i) {
        std::vector<int> group;
        reader.ReadElement(group, i);
        tower->groups.push_back(group);
        tower->turn.push_back(0);
      }
      reader.SetObject(object);
    }
    reader.TryRead(tower->heldWeapons, "PlacementFiringSequence");
    reader.TryRead(tower->skipsFirstFrame, "SkipFirstFrameWhenFiring");
    reader.TryRead((bool &)tower->shownRange.used, "UseDefaultRangeCircle");
    reader.TryRead(tower->shownRange.value, "DefaultRangeSize");
    reader.TryRead(tower->keepsFrame, "DontResetAnimation");
    reader.TryRead(tower->animationSlot, "AnimationWeaponSlotIndex");
    reader.TryRead(tower->weaponsOnTop, "DrawWeaponsOnTop");
    reader.TryRead(tower->confirmsUpgrade, "ConfirmLevel4FirstUpgrade");
    reader.TryRead(info->confirmsUpgrade, "ConfirmLevel4FirstUpgrade");
    float angle = 0;
    reader.TryRead(angle, "InitialAngle");
    tower->SetAngle(angle);
    reader.TryRead(tower->drawPasses, "DrawLayer", *systems->weapons, 6);

    std::string sprites;
    if (reader.TryRead(sprites, "SpriteUpgradeDefinition")) {
      CJSONWrapper json(systems->files);
      json_spirit::mObject all = json.ReadObject("Assets/JSON/TowerSpriteUpgradeDefinitions/" + sprites, false);
      LoadSprites(all, info);
    } else {
      reader.TryRead(info->sprite, "DefaultSprite");
    }
  } catch (JSON_PropertyException &) {
  }
  return info;
}

void CTowerFactory::FindSprites(std::vector<SSpriteInfo *> &out, const std::vector<std::string> &names, const char *sheet) {
  for (size_t i = 0; i < names.size(); ++i) {
    SSpriteInfo *sprite = systems->textures->GetSpriteInfoPtr(sheet, names[i]);
    out.push_back(sprite);
  }
}

// The picture for each combination of upgrades.
// Between the two, what the files share is kept.
void CTowerFactory::KeepShared() { reading.now = true; }

void CTowerFactory::ForgetShared() {
  reading.now = false;
  shared.reset();
}

CBaseTower *CTowerFactory::Instantiate(STowerInfo *info) {
  if (!info) return 0;
  CBaseTower *from = info->tower;
  CBaseTower *t;
  if (from->isAircraft) {
    CAircraft *f = static_cast<CAircraft *>(from);
    CAircraft *a = new CAircraft;
    a->mode = f->mode;
    a->leaves = f->leaves;
    a->pathScale = f->pathScale;
    a->speed = f->speed;
    a->kind = f->kind;
    a->allowedModes = f->allowedModes;
    t = a;
  } else {
    t = new CBaseTower;
  }
  t->SetSystems(systems);
  t->firesAndGoes = from->firesAndGoes;
  t->isAircraft = from->isAircraft;
  t->type = from->type;
  t->canTargetCamo = from->canTargetCamo;
  t->turns = from->turns;
  t->popsToGo = from->popsToGo;
  t->inWater = from->inWater;
  t->ground.land = from->ground.land;
  t->ground.track = from->ground.track;
  t->ignoredByOthers = from->ignoredByOthers;
  t->canStack = from->canStack;
  t->isRound = from->isRound;
  t->radius = from->radius;
  t->width = from->width;
  t->height = from->height;
  t->firesFromTarget = from->firesFromTarget;
  t->firesInSequence = from->firesInSequence;
  t->groups = from->groups;
  t->heldWeapons = from->heldWeapons;
  t->turn = from->turn;
  t->goneSlots = from->goneSlots;
  t->shownRange.used = from->shownRange.used;
  t->shownRange.value = from->shownRange.value;
  t->skipsFirstFrame = from->skipsFirstFrame;
  t->keepsFrame = from->keepsFrame;
  t->animationSlot = from->animationSlot;
  t->weaponsOnTop = from->weaponsOnTop;
  t->confirmsUpgrade = from->confirmsUpgrade;
  t->escapeSlots = from->escapeSlots;
  t->everyNthSlots = from->everyNthSlots;
  t->everyShots = from->everyShots;
  t->animatesParts = from->animatesParts;
  t->modifiers.lists = from->modifiers.lists;
  t->modifiers.tower = t;
  t->noUpgrades = from->noUpgrades;
  t->targetMode = from->targetMode;
  t->canSpot = from->canSpot;
  t->eatenByBoss = from->eatenByBoss;
  t->eatRadius = from->eatRadius;
  t->drawPasses = from->drawPasses;

  // Not used any more: the towers of the other player got its knowledge.
  bool other = systems->mode && side != systems->mode->side;
  Opponent opponent;
  if (other) opponent = systems->mode->opponent;

  if ((int)systems->profile->cities.size() > 0) {
    std::vector<SpecialItem *> items = systems->items->GetItems();
    size_t n = items.size();
    for (size_t i = 0; i < n; ++i) {
      SpecialItem *item = items[i];
      if (systems->profile->CurrentCity().HasItem(item->bit)) {
        size_t m = item->towers.size();
        for (unsigned j = 0; j < m; ++j) {
          const ItemModifier &change = item->towers[j];
          if (change.filter.Accepts(t)) t->modifiers.Add(change.modifier, 1);
        }
      }
    }
    for (boost::unordered_map<std::string, Knowledge::Kind>::iterator i = systems->knowledge->kinds.begin();
         i != systems->knowledge->kinds.end(); ++i) {
      Knowledge::Kind &kind = i->second;
      if (kind.filter.Accepts(t)) {
        unsigned rank = std::min<unsigned>(Knowledge::kRanks, systems->profile->GetKnowledgeRank(kind.id));
        for (size_t j = 0; j < rank; ++j)
          if (!kind.filters[j] || kind.filters[j]->Accepts(t))
            for (size_t k = 0; k < kind.modifiers[j].size(); ++k) t->modifiers.Add(kind.modifiers[j][k], 1);
      }
    }
  }

  int mode = t->modifiers.SelfTargetMode(t->targetMode);
  info->targetModes.clear();
  if (t->targetMode != mode) {
    info->targetModes.push_back(t->targetMode);
    t->SetTargetMode(mode, true);
  }
  switch (t->targetMode) {
  case 1:
  case 2:
  case 4:
  case 8:
    info->targetModes.push_back(1);
    info->targetModes.push_back(2);
    info->targetModes.push_back(4);
    info->targetModes.push_back(8);
    break;
  default:
    info->targetModes.push_back(t->targetMode);
  }

  for (unsigned i = 0; i < info->weapons.size(); ++i) {
    const std::string &name = info->weapons[i];
    if (!name.empty()) {
      bool on = i < info->activeWeapons.size() ? info->activeWeapons[i] : true;
      AddWeapon(info, t, Name(0, from->type), name, i, on);
    }
  }
  for (unsigned i = 0; i < info->aircraft.size(); ++i) MakeAircraft(t, "", info->aircraft.at(i));
  SetSprite(t, info);
  t->SetAngle(from->angle);

  for (boost::unordered_map<std::string, Knowledge::Kind>::iterator i = systems->knowledge->kinds.begin();
       i != systems->knowledge->kinds.end(); ++i) {
    Knowledge::Kind &kind = i->second;
    if (kind.filter.Accepts(t)) {
      unsigned rank = std::min<unsigned>(Knowledge::kRanks, systems->profile->GetKnowledgeRank(kind.id));
      for (size_t j = 0; j < rank; ++j)
        if (!kind.filters[j] || kind.filters[j]->Accepts(t))
          if (kind.shots[j].modifier)
            t->weapons[0]->GetWeapon()->AddModifier(kind.shots[j].every, *kind.shots[j].modifier);
    }
  }
  return t;
}

CWeapon *CTowerFactory::AddWeapon(STowerInfo *info, CBaseTower *t, std::string type, std::string name,
                                  unsigned slot, bool on) {
  if (!t || !systems) return 0;
  CWeapon *w = systems->weapons->Make(type + "/" + name);
  if (!w) return 0;
  w->SetTower(t, !reading.now);
  if (t->weapons.size() > slot) {
    CWeaponSlot *s = t->weapons[slot];
    s->SetEnabled(on);
    s->Set(w);
  } else {
    t->weapons.reserve(slot + 1);
    t->weapons.resize(slot, 0);
    for (size_t i = 0; i < slot; ++i)
      if (!t->weapons[i]) t->weapons[i] = new CWeaponSlot(0, i);
    int n = t->weapons.size();
    t->weapons.push_back(new CWeaponSlot(w, n));
    t->weapons.back()->SetEnabled(on);
  }
  if (slot < info->weaponOffsets.size()) w->spriteOffset = info->weaponOffsets[slot];
  w->systems = systems;
  return w;
}

CBaseTower *CTowerFactory::MakeAircraft(CBaseTower *t, std::string type, std::string name) {
  if (!t || !systems) return 0;
  side = t->side;
  CBaseTower *a = Make(type + name);
  if (a) {
    static_cast<CAircraft *>(a)->SetBase(t);
    t->made.push_back(a);
    a->SetSystems(systems);
    systems->aircraft->AddPassive(a);
  }
  return a;
}

void CTowerFactory::SetSprite(CBaseTower *t, STowerInfo *d) {
  if (!d) d = GetDefinition(t->type);
  CCompoundSprite *s;
  if (!d->sprite.empty()) {
    static const std::string kFolder("Assets/JSON/TowerSprites/");
    s = new CCompoundSprite(CVec2(0, 0), textures->GetCompoundSprite(kFolder, d->sprite, true), 0);
  } else {
    unsigned left = t->upgrades[0], right = t->upgrades[1];
    if (left > 4 || right > 4) return;
    CCompoundSprite *from = d->sprites[left][right];
    if (!from) {
      t->SetSprite(0);
      return;
    }
    SCompoundSpriteDef *def = from->def;
    s = new CCompoundSprite(CVec2(0, 0), 0, 0);
    s->SetSprite(def, false, true);
    s->SetTopLeft(from->GetTopLeft());
    s->SetBottomRight(from->GetBottomRight());
  }
  t->SetSprite(s);
}

void CTowerFactory::LoadSprites(const json_spirit::mObject &object, STowerInfo *info) {
  json_spirit::mObject sprites, levels;
  reader.SetObject(object);
  reader.Read(sprites, "Sprites");
  reader.SetObject(sprites);
  std::string files[30];
  for (unsigned i = 0; i < 30; ++i) {
    std::stringstream key;
    key << i;
    std::string file;
    if (reader.TryRead(file, key.str())) files[i] = file;
  }

  reader.SetObject(object);
  reader.Read(levels, "UpgradeLevels");
  reader.SetObject(levels);
  static const std::string kFolder("Assets/JSON/TowerSprites/");
  for (unsigned left = 0; left < 5; ++left) {
    for (unsigned right = 0; right < 5; ++right) {
      if ((right != 0 || left != 0) && info->tower->noUpgrades) return;
      if (left < 3 || right < 3) {
        std::stringstream key;
        key << left << right;
        unsigned n;
        reader.Read(n, key.str());
        if (info->sprites[left][right]) {
          delete info->sprites[left][right];
          info->sprites[left][right] = 0;
        }
        SCompoundSpriteDef *d = textures->GetCompoundSprite(kFolder, files[n] + ".json", true);
        info->sprites[left][right] = new CCompoundSprite(CVec2(0, 0), d, 0);
      }
    }
  }
}

bool CTowerFactory::ApplyUpgrade(STowerInfo *d, CBaseTower *t, const UpgradeChoice &u, const unsigned &path) {
  if (!d->Has(u)) return false;
  std::string name = Name(0, t->type);
  const std::string &key = GetUpgradeName(t->type, u);
  SUpgradeInfo &upgrade = systems->upgrades->Get(name + ".upgrades", key);
  try {
    if (upgrade.forAircraft) {
      if (!t->made.empty()) {
        for (size_t i = 0; i < t->made.size(); ++i) {
          CBaseTower *a = t->made[i];
          if (upgrade.changesTower) UpgradeTower(a, d, name, upgrade);
          if (upgrade.changesWeapon) UpgradeWeapons(a, upgrade.weapon, path, -1);
          if (upgrade.changesWeapons) {
            size_t n = upgrade.weapons.size();
            for (unsigned j = 0; j < n; ++j) UpgradeWeapons(a, upgrade.weapons[j], path, -1);
          }
        }
      }
    } else {
      if (upgrade.changesTower) UpgradeTower(t, d, name, upgrade);
      if (upgrade.changesWeapon) UpgradeWeapons(t, upgrade.weapon, path, -1);
      if (upgrade.changesWeapons) {
        size_t n = upgrade.weapons.size();
        for (unsigned j = 0; j < n; ++j) UpgradeWeapons(t, upgrade.weapons[j], path, -1);
      }
    }
    return true;
  } catch (JSON_PropertyException &) {
  }
  return false;
}

bool CTowerFactory::IsPro(unsigned long type) const { return Name(4, type) == "Pro"; }

unsigned long CTowerFactory::GetNonProVersion(unsigned long type) const {
  std::string kind = Name(4, type);
  if (kind == "NonPro") return type;
  if (kind == "Pro") return Find(0, Name(5, type));
  Logger::Get().Log("Game/Factories/TowerFactory.cpp", "uint64 CTowerFactory::GetNonProVersion(uint64)", 0x565,
                    "Attempting to get pro version of unsupported tower: %s.", Name(0, type).c_str());
  return 0;
}

void CTowerFactory::UpgradeWeapons(CBaseTower *t, const json_spirit::mObject &changes, const unsigned &path, int only) {
  CWeaponFactory *weapons = systems->weapons;
  reader.SetObject(changes);
  std::vector<int> slots;
  int slot = 0;
  if (reader.TryRead(slot, "SlotIndex")) slots.push_back(slot);
  else if (!reader.TryRead(slots, "SlotIndices")) slots.push_back(0);
  for (unsigned i = 0; i < slots.size(); ++i) {
    slot = slots[i];
    if ((only < 0 || slot == only) && slot < (int)t->weapons.size())
      weapons->ApplyUpgrade(t->weapons.at(slot)->GetWeapon(), changes, path);
  }
}

void CTowerFactory::UpgradeTower(CBaseTower *t, STowerInfo *info, const std::string &name, SUpgradeInfo &u) {
  reader.SetObject(u.tower);
  json_spirit::mObject weapons;
  std::vector<std::string> aircraft;
  bool camo = false, inSequence = false;
  int slot = -1;
  if (reader.TryRead(weapons, "Weapons")) {
    for (size_t i = 0; i < 35; ++i) {
      reader.SetObject(weapons);
      std::stringstream key;
      std::string weapon;
      key << (unsigned)i;
      if (reader.TryRead(weapon, key.str())) {
        if (weapon.empty()) {
          if (t->weapons.size() > i) t->weapons[i]->Remove();
        } else {
          bool on = i < info->activeWeapons.size() ? info->activeWeapons[i] : true;
          AddWeapon(info, t, Name(0, t->type), weapon, i, on);
          // The new weapon gets the upgrades that the tower has.
          unsigned done[2] = {(unsigned)t->upgrades[0], (unsigned)t->upgrades[1]};
          for (unsigned path = 0; path < 2; ++path) {
            for (unsigned j = 0; j < done[path]; ++j) {
              const std::string &key = info->upgrades[path][j];
              SUpgradeInfo &v = systems->upgrades->Get(name + ".upgrades", key);
              if (v.changesWeapon) UpgradeWeapons(t, v.weapon, path, i);
              if (v.changesWeapons) {
                size_t n = v.weapons.size();
                for (unsigned k = 0; k < n; ++k) UpgradeWeapons(t, v.weapons[k], path, i);
              }
            }
          }
        }
      }
    }
  }
  if (reader.TryRead(slot, "EnableSlot") && slot != -1) {
    std::vector<CWeaponSlot *> all(t->weapons);
    CWeaponSlot *s = all[slot];
    if (s) s->SetEnabled(true);
  }
  std::vector<int> slots;
  if (reader.TryRead(slots, "EnableSlots")) {
    for (unsigned i = 0; i < slots.size(); ++i) {
      unsigned n = slots[i];
      if (n < t->weapons.size()) {
        CWeaponSlot *s = t->weapons[n];
        if (s) s->SetEnabled(true);
      }
    }
  }

  reader.SetObject(u.tower);
  json_spirit::mObject replace, adjust;
  bool replaces = reader.TryRead(replace, "Replace");
  bool adjusts = reader.TryRead(adjust, "Adjust");
  if (replaces || adjusts) {
    reader.Reset();
    if (replaces) reader.SetObject(replace);
    if (adjusts) reader.adjustments = &adjust;
    if (reader.TryRead(aircraft, "Aircraft")) {
      if (replaces) t->Finish();
      for (std::vector<std::string>::iterator i = aircraft.begin(); i != aircraft.end(); ++i) {
        MakeAircraft(t, "", *i);
        t->PlaceMade();
      }
    }
    unsigned mode = 0;
    if (reader.TryRead(mode, "TargetingMode", *this, 1)) {
      switch (mode) {
      case 1:
      case 2:
      case 4:
      case 8:
        t->AddTargetMode(1);
        t->AddTargetMode(2);
        t->AddTargetMode(4);
        t->AddTargetMode(8);
        break;
      default:
        t->AddTargetMode(mode);
      }
      t->SetTargetMode(mode, !reading.now);
    }
    std::vector<std::string> modes;
    if (reader.TryRead(modes, "AvailableTargetModes"))
      for (unsigned i = 0; i < modes.size(); ++i) t->AddTargetMode(Find(1, modes[i]));
    reader.TryRead(t->skipsFirstFrame, "SkipFirstFrameWhenFiring");
    reader.TryRead((bool &)t->shownRange.used, "UseDefaultRangeCircle");
    reader.TryRead(t->weaponsOnTop, "DrawWeaponsOnTop");
    float angle = 0;
    if (reader.TryRead(angle, "InitialAngle")) t->SetAngle(angle);
    bool found = reader.TryRead(camo, "CanTargetCamo");
    if (replaces && found) t->canTargetCamo = camo;
    bool turns = true;
    found = reader.TryRead(turns, "RotatesToTarget");
    if (replaces && found) t->turns = turns;
    found = reader.TryRead(inSequence, "FiresWeaponsInSequence");
    if (replaces && found) t->firesInSequence = inSequence;
    bool keepsFrame = false;
    found = reader.TryRead(keepsFrame, "DontResetAnimation");
    if (replaces && found) t->keepsFrame = keepsFrame;
    reader.TryRead(t->heldWeapons, "PlacementFiringSequence");
    json_spirit::mArray sequence;
    if (reader.TryRead(sequence, "FiringSequence")) {
      if (replaces) reader.SetArray(sequence);
      std::vector<std::vector<int> > groups;
      std::vector<unsigned> turn;
      for (unsigned i = 0; i < sequence.size(); ++i) {
        std::vector<int> group;
        reader.ReadElement(group, i);
        groups.push_back(group);
        turn.push_back(0);
      }
      t->groups = groups;
      t->turn = turn;
    }
    if (CAircraft *a = dynamic_cast<CAircraft *>(t)) {
      reader.TryRead(a->speed, "AircraftSpeed");
      std::vector<std::string> flightModes;
      reader.TryRead(flightModes, "AvailableFlightModes");
      for (unsigned i = 0; i < flightModes.size(); ++i) a->allowedModes.push_back(Find(3, flightModes[i]));
    }
  }
}
