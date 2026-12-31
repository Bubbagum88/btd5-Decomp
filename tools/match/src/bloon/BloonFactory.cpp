// Bloons by name or type, and what comes out of them.
// MATCH 0x3b7a2c _GLOBAL__sub_I_BloonFactory.cpp
// MATCH 0x3b7f70 _ZN13CBloonFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x3b9238 _ZN12_GLOBAL__N_117ApplyStatusEffectEjP6CBloon
// MATCH 0x3b9300 _ZN13CBloonFactory6IsBossEj
// MATCH 0x3b934c _ZN13CBloonFactory11InstantiateEP10SBloonInfoi
// MATCH 0x3b9a64 _ZN13CBloonFactory12AddAbilitiesEP6CBloon
// MATCH 0x3b9f9c _ZN13CBloonFactory14CreateChildrenEPK6CBloonRNSt6__ndk16vectorIPS0_NS3_9allocatorIS5_EEEE
// MATCH 0x3ba2bc _ZN13CBloonFactory9GetByTypeEj
// MATCH 0x3ba454 _ZN20CBloonAbilityFactory9GetByTypeEj
// MATCH 0x3ba5ec _ZN16BloonAbilityList3AddEP13CBloonAbility
// MATCH 0x3ba6fc _ZN13CBloonFactoryD2Ev
// MATCH 0x3ba78c _ZN13CBloonFactoryD0Ev
// MATCH 0x3ba82c _ZThn128_N13CBloonFactoryD1Ev
// MATCH 0x3ba8bc _ZThn128_N13CBloonFactoryD0Ev
// MATCH 0x3ba95c _ZN19JSON_PropertyReader4ReadERmNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEERK20CFlagStringConvertorj
// MATCH 0x3bac88 _ZNSt6__ndk16__treeINS_12__value_typeIiP15CCompoundSpriteEENS_19__map_value_compareIiS4_NS_4lessIiEELb1EEENS_9allocatorIS4_EEE14__assign_multiINS_21__tree_const_iteratorIS4_PNS_11__tree_nodeIS4_PvEElEEEEvT_SJ_
// MATCH 0x3bb038 _ZNSt6__ndk16__treeINS_12__value_typeIifEENS_19__map_value_compareIiS2_NS_4lessIiEELb1EEENS_9allocatorIS2_EEE14__assign_multiINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SH_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "bloon_factory.h"
#include "status_effect.h"
#include "logger.h"
#include "bloon_ability.h"
#include "game_rules.h"

struct SWeaponInfo;
class CWeapon;
class CWeaponFactory : public CBaseFactory<SWeaponInfo, CWeapon>, public CFlagStringConvertor {};

namespace {
void ApplyStatusEffect(const unsigned type, CBloon *const bloon) {
  switch (type) {
  case kCamo:
    bloon->ApplyStatus(new CCamoStatusEffect, false);
    break;
  case kRegen:
    bloon->ApplyStatus(new CRegenStatusEffect, false);
    break;
  default:
    Logger::Get().Log("Game/Factories/BloonFactory.cpp",
                      "void (anonymous namespace)::ApplyStatusEffect(const uint32, CBloon *const)", 0x29,
                      "Unknown status effect type '%#x' to apply to bloon at instantiation", type);
  }
}
}

SBloonInfo *CBloonFactory::Create(const json_spirit::mObject &object) {
  SBloonInfo *info = 0;
  try {
    CBloon *bloon;
    reader.SetObject(object);
    bloon = new CBloon(0, Vec2(0, 0));
    info = new SBloonInfo;
    info->prototype = bloon;
    bloon->def = info;

    const CWeaponFactory *weapons = systems->weapons;
    reader.Read(info->type, "Type", *this, 0);
    reader.Read(bloon->statusImmunity, "StatusImmunity", *this, 1);
    reader.Read(bloon->damageImmunity, "DamageImmunity", *weapons, 1);
    reader.Read(info->rbe, "RBE");
    reader.Read(info->health, "InitialHealth");
    reader.propertyScale = 0.64285713f;
    reader.Read(info->speed, "BaseSpeed");
    reader.propertyScale = 1;
    reader.Read(info->speedScale, "SpeedMultiplier");
    reader.TryRead(info->hidesInTunnels, "CanGoUnderground");
    reader.TryRead(info->turns, "RotateToPathDirection");
    reader.Read(info->children, "ChildBloons");
    reader.TryRead(info->childStatuses, "ApplyChildStatus", *this, 1);
    reader.TryRead(bloon->layer, "DrawLayer", *this, 3);

    reader.TryRead(bloon->abilities, "BloonAbility", *this, 4);

    std::vector<std::string> statuses;
    if (reader.TryRead(statuses, "ApplyStatus")) {
      for (unsigned i = 0; i < statuses.size(); ++i) {
        unsigned status = Find(1, statuses[i]);
        if (status) ApplyStatusEffect(status, bloon);
      }
    }

    if (IsBoss(info->type)) {
      bloon->boss = true;
      info->health = systems->boss->health;
      bloon->health = systems->boss->health;
    }

    float scale = 1;
    if (reader.TryRead(scale, "Scale")) bloon->SetScale(Vec2(scale, scale));
    if (!reader.TryRead(info->radius, "Radius")) info->radius = scale * 13;
    float childEffectScale = 1;
    reader.TryRead(childEffectScale, "ChildEffectScale");
    bloon->effectScale = childEffectScale;
    reader.adjustmentScale = 0.625f;
    reader.propertyScale = 0.625f;
    reader.TryRead(info->targetRadius, "HitAddon");
    reader.adjustmentScale = 1;
    reader.propertyScale = 1;

    std::string folder = "Assets/JSON/BloonSprites/";
    SCompoundSpriteDef *picture;
    json_spirit::mArray files;
    if (reader.TryRead(files, "SpriteFilesAtDamageLevels")) {
      for (unsigned i = 0; i < files.size(); ++i) {
        reader.SetArray(files);
        json_spirit::mArray pair;
        reader.ReadElement(pair, i);
        reader.SetArray(pair);
        std::string file;
        int health = 0;
        reader.ReadElement(file, 0);
        reader.ReadElement(health, 1);
        // The bosses' pictures are spread evenly over their health.
        if (bloon->boss) {
          health = systems->boss->health / (files.size() + 1) * (files.size() - i);
        }
        CCompoundSprite *sprite = new CCompoundSprite(Vec2(0, 0), textures->GetCompoundSprite(folder, file, true), 0);
        info->damageSprites[health] = sprite;
      }
      picture = (--info->damageSprites.end())->second->def;
    } else {
      reader.Read(info->picture, "SpriteFile");
      picture = textures->GetCompoundSprite(folder, info->picture + ".json", true);
      json_spirit::mArray levels;
      if (reader.TryRead(levels, "GraphicsAtDamageLevels")) {
        for (unsigned i = 0; i < levels.size(); ++i) {
          reader.SetArray(levels);
          json_spirit::mArray pair;
          reader.ReadElement(pair, i);
          float time;
          int health;
          reader.SetArray(pair);
          reader.ReadElement(time, 0);
          reader.ReadElement(health, 1);
          info->healthTimes[health] = time;
        }
      }
    }
    bloon->SetSprite(picture, true, true);
  } catch (std::exception &) {
  }
  return info;
}

bool CBloonFactory::IsBoss(unsigned type) {
  if (type == kBloonarius || type == kBlastapopoulos || type == kVortex || type == kDreadbloon) return true;
  return false;
}

CBloon *CBloonFactory::Instantiate(SBloonInfo *info, int id) {
  if (!info) return 0;
  CBloon *from = info->prototype;
  CBloon *b = new CBloon(0, Vec2(0, 0));
  b->def = info;
  b->systems = systems;
  b->SetSprite(from->CCompoundSprite::def, false, true);
  b->SetTopLeft(from->GetTopLeft());
  b->SetBottomRight(from->GetBottomRight());
  b->layer = from->layer;
  b->popped = from->popped;
  b->health = info->health;
  b->statusImmunity = from->statusImmunity;
  b->damageImmunity = from->damageImmunity;
  b->effectScale = from->effectScale;
  for (std::map<unsigned, CStatusEffect *>::iterator i = from->statuses.begin(); i != from->statuses.end(); ++i)
    if (i->second) b->ApplyStatus(i->second->Clone(), false);
  b->abilities = from->abilities;
  b->boss = from->boss;
  if (b->boss) {
    b->boss = true;
    info->health = systems->boss->health;
    b->health = systems->boss->health;
  } else if (from->GetTypeFlag() == 0x1000) {
    float health = systems->rules->bloonHuntBloonStartHealth;
    if (health < 10) {
      Logger::Get().Log("Game/Factories/BloonFactory.cpp",
                        "virtual CBloon *CBloonFactory::Instantiate(SBloonInfo *, int32)", 0x105,
                        "Bloon Hunt :  Invalid health (less than 10 - it has 10 hit point and drops!)");
      health = 10;
    }
    info->health = health;
    b->health = health;
  }
  b->path = from->path;
  b->distance = from->distance;
  b->SetScale(from->scale);

  // Bloons with damage pictures start at the first frame, all parts included.
  if (!info->damageSprites.empty()) {
    b->timeline->SetTime(0.001f, false);
    b->timeline->Loop(false);
    for (std::vector<CSprite *>::iterator i = b->parts.begin(); i != b->parts.end(); ++i)
      if ((*i)->kind == 2) {
        static_cast<CCompoundSprite *>(*i)->timeline->SetTime(0.001f, false);
        static_cast<CCompoundSprite *>(*i)->timeline->Loop(false);
      }
  }

  const CGameRules *rules = systems->rules;
  float scale = rules->GetBloonHealthMultiplier(from->GetTypeFlag(), systems->rounds->round);
  float health = scale * b->health;
  b->TakeDamage(b->health - health, 0, true);

  if (b->GetTypeFlag() >= 0x2000 && !b->boss) {
    float k = 1;
    std::map<int, CCompoundSprite *> sprites;
    for (std::map<int, CCompoundSprite *>::const_iterator i = b->def->damageSprites.begin();
         i != b->def->damageSprites.end(); ++i)
      sprites[(int)(k * i->first)] = i->second;
    b->damageSprites = sprites;
  }
  if (b->boss) {
    std::map<int, CCompoundSprite *> sprites;
    int n = b->def->damageSprites.size();
    int k = 0;
    for (std::map<int, CCompoundSprite *>::const_iterator i = b->def->damageSprites.begin();
         i != b->def->damageSprites.end(); ++i, ++k)
      sprites[(int)b->def->health / (n + 1) * (n - k)] = i->second;
    b->damageSprites = sprites;
  }
  b->healthTimes = b->def->healthTimes;
  if (b->abilities) AddAbilities(b);
  return b;
}

void CBloonFactory::AddAbilities(CBloon *bloon) {
  if (bloon->HasAbility(0)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetByType(1);
    int level = systems->boss->level;
    if (level > (int)info->bloons.size()) level = info->bloons.size();
    systems->abilities->Add(new CSpawnBloonAbility(systems, bloon, 1, info->count, info->bloons[level - 1]));
  }
  if (bloon->HasAbility(1)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetByType(2);
    systems->abilities->Add(new CStunTowersAbility(systems, bloon, 2, info->count, info->stunDelays));
  }
  if (bloon->HasAbility(2)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetByType(4);
    systems->abilities->Add(new CSlowTowersAbility(systems, bloon, 4, info->count, info->slowScales, info->slowRadii));
  }
  if (bloon->HasAbility(3)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetByType(8);
    systems->abilities->Add(new CShieldAbility(systems, bloon, 8, info->count, info->shields));
  }
}

// In freeplay and contested territory a bloon up to a ceramic gives one child instead of two.
void CBloonFactory::CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out) {
  const SBloonInfo *info = GetByType(bloon->GetTypeFlag());
  unsigned n = info->children.size();
  if (bloon->GetTypeFlag() <= 0x800 && bloon->Has(kFreeplay)) n = std::min(n, 1u);
  for (unsigned i = 0; i < n; ++i) {
    CBloon *child = Make(info->children[i], 0);
    if (info->childStatuses)
      for (unsigned bit = 0; bit < 32; ++bit)
        if (info->childStatuses & 1 << bit) ApplyStatusEffect(1 << bit, child);
    out.push_back(child);
  }
}

const SBloonInfo *CBloonFactory::GetByType(unsigned type) { return GetInfo(Name(0, type) + ".bloon"); }
const SBloonAbilityInfo *CBloonAbilityFactory::GetByType(unsigned type) { return GetInfo(Name(4, type) + ".json"); }

void JSON_PropertyReader::Read(unsigned long &out, std::string name, const CFlagStringConvertor &names,
                               unsigned category) {
  if (!optional || Has(name)) {
    bool old = optional;
    std::vector<std::string> all;
    optional = false;
    JSON_PropertyException error("", "");
    if (GetType(name) == json_spirit::str_type) {
      std::string one;
      Read(one, name);
      all.push_back(one);
    } else {
      Read(all, name);
    }
    if (!adjustments) out = 0;
    for (std::vector<std::string>::const_iterator i = all.begin(); i != all.end(); ++i) out |= names.Find(category, *i);
    optional = old;
  }
}
