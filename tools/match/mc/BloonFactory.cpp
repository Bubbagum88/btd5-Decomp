// Bloons by name or type, and what comes out of them.
// MATCH 0x6c0704 _ZN13CBloonFactory6CreateERKNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEE
// MATCH 0x6c1984 _ZN12_GLOBAL__N_117ApplyStatusEffectEjP6CBloon
// NEAR  0x6c1a48 _ZN13CBloonFactory11InstantiateEP10SBloonInfo
// NEAR  0x6c20ac _ZN13CBloonFactory12AddAbilitiesEP6CBloon
// MATCH 0x6c28c4 _ZN13CBloonFactory14CreateChildrenEPK6CBloonRNSt6__ndk16vectorIPS0_NS3_9allocatorIS5_EEEE
// MATCH 0x6c2ae0 _ZN13CBloonFactory9GetByTypeEj
// MATCH 0x6c2bb0 _ZN13CBloonFactory4MakeENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6c2cdc _ZN20CBloonAbilityFactory9GetByTypeEj
// MATCH 0x6c3a24 _ZNSt6__ndk16vectorIP6CBloonNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x6c2dac _ZN13CBloonFactoryD2Ev
// MATCH 0x6c2de8 _ZN13CBloonFactoryD0Ev
// MATCH 0x6c2e2c _ZThn160_N13CBloonFactoryD1Ev
// MATCH 0x6c2e64 _ZThn160_N13CBloonFactoryD0Ev
#include "bloon.h"
#include "status_effect.h"
#include "logger.h"
#include "bloon_ability.h"
#include "game_rules.h"
#include "profile.h"
#include "weapon_task.h"

namespace {
__attribute__((noinline)) void ApplyStatusEffect(const unsigned type, CBloon *const bloon) {
  switch (type) {
  case kCamo:
    bloon->ApplyStatus(new CCamoStatusEffect, false);
    break;
  case kRegen:
    bloon->ApplyStatus(new CRegenStatusEffect, false);
    break;
  default:
    Logger::Get().Log("Game/Factories/BloonFactory.cpp",
                      "void (anonymous namespace)::ApplyStatusEffect(const uint32, CBloon *const)", 0x28,
                      "Unknown status effect type '%#x' to apply to bloon at instantiation", type);
  }
}
}

inline bool IsBoss(unsigned type) {
  switch (type) {
  case kBloonarius:
  case kBlastapopoulos:
  case kVortex:
  case kDreadbloon: return true;
  default: return false;
  }
}

SBloonInfo *CBloonFactory::Create(const json_spirit::mObject &object) {
  SBloonInfo *info = 0;
  try {
    reader.SetObject(object);
    CBloon *bloon = new CBloon(0, CVec2(0, 0));
    info = new SBloonInfo;
    bloon->def = info;
    info->prototype = bloon;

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

    std::vector<std::string> statuses;
    if (reader.TryRead(statuses, "ApplyStatus")) {
      for (unsigned i = 0; i < statuses.size(); ++i) {
        unsigned status = Find(1, statuses[i]);
        if (status) ApplyStatusEffect(status, bloon);
      }
    }
    reader.TryRead(bloon->abilities, "BloonAbility", *this, 4);

    if (IsBoss(info->type)) {
      bloon->boss = true;
      float health = systems->profile->bossHealth.Get();
      if (health == 0) health = BossHealth(systems->profile->bossRound.Get(), info->type);
      info->health = health;
    }

    float scale = 1;
    if (reader.TryRead(scale, "Scale")) bloon->SetScale(CVec2(scale, scale));
    if (!reader.TryRead(info->radius, "Radius")) info->radius = scale * 13;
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
          float whole = BossHealth(systems->profile->bossRound.Get(), info->type);
          health = whole / (files.size() + 1) * (files.size() - i);
        }
        info->damageSprites[health] =
            new CCompoundSprite(CVec2(0, 0), textures->GetCompoundSprite(folder, file, true), 0);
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
          reader.SetArray(pair);
          float time;
          int health;
          reader.ReadElement(time, 0);
          reader.ReadElement(health, 1);
          info->healthTimes[health] = time;
        }
      }
    }
    bloon->SetSprite(picture, true, true);
  } catch (JSON_PropertyException &) {
  }
  return info;
}

CBloon *CBloonFactory::Instantiate(SBloonInfo *info) {
  if (!info) return 0;
  CBloon *from = info->prototype;
  CBloon *b = new CBloon(0, CVec2(0, 0));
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
  b->abilities = from->abilities;
  b->boss = from->boss;
  if (b->boss) {
    b->boss = true;
    float health = systems->profile->bossHealth.Get();
    float normal = BossHealth(systems->profile->bossRound.Get(), b->GetTypeFlag());
    float used = health == 0 ? normal : health;
    info->health = normal;
    b->health = used;
  }
  for (std::map<unsigned, CStatusEffect *>::iterator i = from->statuses.begin(); i != from->statuses.end(); ++i)
    if (i->second) b->ApplyStatus(i->second->Clone(), false);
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
  float scale = rules->BloonHealthMultiplier(from->GetTypeFlag(), systems->rounds->round.Get());
  b->TakeDamage(b->health - scale * b->health, 0, true);

  if (b->GetTypeFlag() >= 0x1000 && !b->boss) {
    float k = rules->moabHealth * rules->moabHealthBonus;
    b->health *= k;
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
    int level = systems->profile->bossRound.Get();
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
  size_t n = info->children.size();
  if (bloon->GetTypeFlag() <= 0x800 && bloon->Has(kFreeplay | kContestedTerritory)) n = std::min<size_t>(n, 1);
  for (unsigned i = 0; i < n; ++i) {
    CBloon *child = Make(info->children[i]);
    if (info->childStatuses)
      for (unsigned bit = 0; bit < 32; ++bit)
        if (info->childStatuses & 1 << bit) ApplyStatusEffect(1 << bit, child);
    out.push_back(child);
  }
}

const SBloonInfo *CBloonFactory::GetByType(unsigned type) { return GetInfo(Name(0, type) + ".bloon"); }

CBloon *CBloonFactory::Make(std::string file) {
  SBloonInfo *info = GetInfo(file);
  return info ? Instantiate(info) : 0;
}

const SBloonAbilityInfo *CBloonAbilityFactory::GetByType(unsigned type) { return GetInfo(Name(4, type) + ".json"); }
