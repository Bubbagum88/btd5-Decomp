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
// NEAR  0x6e74fc _ZN13CTowerFactory11LoadSpritesERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEEP10STowerInfo
#include <sstream>
#include "status_effect.h"
#include "sprite.h"
#include "game_rules.h"
#include "json_wrapper.h"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "tower_manager.h"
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
        info->weaponOffsets.push_back(Vec2((float)at[0], (float)at[1]));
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
        info->sprites[left][right] = new CCompoundSprite(Vec2(0, 0), d, 0);
      }
    }
  }
}

// Between the two, what the files share is kept.
void CTowerFactory::KeepShared() { keepsShared = true; }

void CTowerFactory::ForgetShared() {
  keepsShared = false;
  shared.reset();
}
