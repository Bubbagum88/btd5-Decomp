// Reads what changes a tower: a "Modifier" with the numbers and a "TargetingFilter" that says which towers.
// NEAR  0x6e9144 _ZN13CTowerFactory24ReadTowerTargetingFilterERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEER20CFlagStringConvertorSN_SN_
// MATCH 0x6e9448 _Z17ReadTowerModifierRKNSt6__ndk13mapINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN11json_spirit10Value_implINS7_10Config_mapIS6_EEEENS_4lessIS6_EENS4_INS_4pairIKS6_SB_EEEEEERK20CFlagStringConvertorSN_SN_P15CTextureManagerP13TowerModifierP21CTowerTargetingFilter
#include <memory>
#include "status_effect.h"
#include "sprite.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "tower_manager.h"

unsigned UpgradeId(unsigned char path, unsigned char level);                 // 0x87d350
unsigned UpgradeMaskFromMinLevel(unsigned char left, unsigned char right);  // 0x87d368
unsigned ReadTargetingFilter(const json_spirit::mObject &object, const CFlagStringConvertor &bloons,
                             const CFlagStringConvertor &towers, const CFlagStringConvertor &weapons,
                             CTargetingFilter &filter, int mode);  // 0x6f6f98

// Which towers something is for, or null if it doesn't say. In the binary.
CTowerTargetingFilter *const CTowerFactory::ReadTowerTargetingFilter(const json_spirit::mObject &object,
    CFlagStringConvertor &bloons, CFlagStringConvertor &towers, CFlagStringConvertor &weapons) {
  try {
    JSON_PropertyReader reader;
    reader.SetObject(object);
    json_spirit::mObject filter;
    if (reader.TryRead(filter, "TargetingFilter")) {
      reader.SetObject(filter);
      json_spirit::mObject include, exclude;
      std::unique_ptr<CTowerTargetingFilter> out(new CTowerTargetingFilter());
      if (reader.TryRead(include, "Include")) {
        ReadTargetingFilter(include, bloons, towers, weapons, *out, 0);
        reader.SetObject(filter);
      }
      if (reader.TryRead(exclude, "Exclude")) {
        ReadTargetingFilter(exclude, bloons, towers, weapons, *out, 1);
        reader.SetObject(filter);
      }
      return out.release();
    }
    return 0;
  } catch (JSON_PropertyException &e) {
    Logger::Get().Log("Game/Factories/TowerFactory.cpp", __PRETTY_FUNCTION__, 0x2a1, "%s", e.what());
  }
  return 0;
}

// Name is ours.
void ReadTowerModifier(const json_spirit::mObject &object, const CFlagStringConvertor &bloons,
                       const CFlagStringConvertor &towers, const CFlagStringConvertor &weapons, CTextureManager *textures,
                       TowerModifier *out, CTowerTargetingFilter *filter) {
  JSON_PropertyReader reader;
  reader.SetObject(object);
  json_spirit::mObject modifier;
  if (out && reader.TryRead(modifier, "Modifier")) {
    reader.SetObject(modifier);
    json_spirit::mArray rect;
    std::vector<double> numbers;
    std::vector<bool> flags;
    std::string file;
    unsigned mode;
    json_spirit::mArray specific;
    std::vector<int> upgrades;
    if (reader.TryRead(upgrades, "MinUpgradeLevel")) {
      out->upgradeMask = UpgradeMaskFromMinLevel(upgrades[0], upgrades[1]);
    } else if (reader.TryRead(specific, "SpecificUpgrades")) {
      unsigned mask = 0;
      for (size_t i = 0; i < specific.size(); ++i) {
        reader.SetArray(specific);
        std::vector<int> upgrade;
        reader.ReadElement(upgrade, i);
        mask |= UpgradeId(upgrade[0], upgrade[1]);
      }
      out->upgradeMask = mask;
      reader.SetObject(modifier);
    }
    if (reader.TryRead(numbers, "Cost")) out->cost = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "TargetRange")) out->targetRange = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "FireDelay")) out->fireDelay = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "Cooldown")) out->cooldown = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "BaseWeaponCooldown")) out->baseWeaponCooldown = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileSpeed")) out->projectileSpeed = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileLifetime")) out->projectileLifetime = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileCutOff")) out->projectileCutOff = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "ProjectileRadius")) out->projectileRadius = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CeramicDamageScale")) {
      out->ceramicScale = StatChange(numbers[0], 0);
      out->ceramicDamage = StatChange(1, numbers[1]);
    }
    if (reader.TryRead(numbers, "MOABDamageScale")) out->moabScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "StatusDuration")) out->statusDuration = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "StatusSpeedScale")) out->statusSpeedScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "WeaponTargetingArc")) out->weaponTargetingArc = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CashPerPop")) out->cashPerPop = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "Damage")) out->damage = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "MotionCurveLoops")) out->motionCurveLoops = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "FireCount")) out->fireCount = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AbilityCooldown")) out->abilityCooldown = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "PoppingPower")) out->poppingPower = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "MaxTargets")) out->maxTargets = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "DoublePierceChance")) out->doublePierceChance = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AircraftSpeed")) out->aircraftSpeed = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(mode, "TargetMode", towers, 1)) out->selfTargetMode = mode;
    if (reader.TryRead(flags, "CanTargetCamo")) out->canTargetCamo.Set(flags[0], flags[1]);
    if (reader.TryRead(flags, "CanPopAllBloons")) out->canPopAllBloons.Set(flags[0], flags[1]);
    unsigned long slot = 0;
    std::vector<unsigned long> slots;
    if (reader.TryRead(slot, "WeaponSlot")) {
      out->slotMask = 1 << slot;
    } else if (reader.TryRead(slots, "WeaponSlots")) {
      unsigned long mask = 0;
      for (size_t i = 0; i < slots.size(); ++i) mask |= 1 << slots[i];
      out->slotMask = mask;
    }
    if (reader.TryRead(numbers, "TowerDuration")) out->towerDuration = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "RemoveStatusChance")) out->removeStatusChance = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "SacrificeScale")) out->sacrificeScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AngleVariation")) out->angleVariation = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "TimerFireTime")) out->timerFireTime = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CollectableMoney")) out->collectableMoney = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CollectableHealth")) out->collectableHealth = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "TotalAmmo")) out->totalAmmo = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "InterestMultiplier")) out->interestMultiplier = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CostScale")) out->costScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CooldownScale")) out->cooldownScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "CashPerPopScale")) out->cashPerPopScale = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "NumLoops")) out->numLoops = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(numbers, "AnimationLoops")) out->animationLoops = StatChange(numbers[0], numbers[1]);
    if (reader.TryRead(rect, "PlacementRect")) {
      reader.SetArray(rect);
      reader.ReadElement(numbers, 0);
      double left = numbers[0], right = numbers[1];
      reader.ReadElement(numbers, 1);
      double top = numbers[0], bottom = numbers[1];
      reader.SetObject(object);  // not `modifier`
      out->placement = PlacementRect(left, right, bottom, top);
    }
    json_spirit::mArray subtasks;
    if (reader.TryRead(subtasks, "EnabledSubtasks")) {
      for (unsigned i = 0; i < subtasks.size(); ++i) {
        json_spirit::mArray subtask;  // [slot, [place in each level], on]
        reader.SetArray(subtasks);
        reader.ReadElement(subtask, i);
        reader.SetArray(subtask);
        unsigned slot;
        std::vector<int> path;
        bool on;
        reader.ReadElement(slot, 0);
        reader.ReadElement(path, 1);
        reader.ReadElement(on, 2);
        SubtaskPath at;
        at.Append(path);
        out->SetSubtask(SubtaskChange(slot, at), on);
      }
    }
    reader.SetObject(modifier);
    if (reader.TryRead(file, "Display")) {
      SCompoundSpriteDef *def = textures->GetCompoundSprite("Assets/JSON/TowerSprites/", file, true);
      if (def) out->sprite = new CCompoundSprite(CVec2(0, 0), def, 0);
    }
    if (reader.TryRead(file, "BaseDisplay")) {
      SCompoundSpriteDef *def = textures->GetCompoundSprite("Assets/JSON/TowerSprites/", file, true);
      if (def) out->base = new CCompoundSprite(CVec2(0, 0), def, 0);
    }
    json_spirit::mArray active;
    if (reader.TryRead(active, "ActiveWeapon")) {
      for (unsigned i = 0; i < active.size(); ++i) {
        reader.SetArray(active);
        json_spirit::mArray weapon;  // [slot, on]
        reader.ReadElement(weapon, i);
        reader.SetArray(weapon);
        int slot = 0;
        bool on = false;
        reader.ReadElement(slot, 0);
        reader.ReadElement(on, 1);
        out->SetSlot(slot, on);
      }
      reader.SetObject(object);
    }
  }
  reader.SetObject(object);
  if (filter) {
    json_spirit::mObject which;
    if (reader.TryRead(which, "TargetingFilter")) {
      reader.SetObject(which);
      json_spirit::mObject include, exclude;
      if (reader.TryRead(include, "Include")) {
        ReadTargetingFilter(include, bloons, towers, weapons, *filter, 0);
        reader.SetObject(which);
      }
      if (reader.TryRead(exclude, "Exclude")) {
        ReadTargetingFilter(exclude, bloons, towers, weapons, *filter, 1);
        reader.SetObject(which);
      }
    }
  }
}
