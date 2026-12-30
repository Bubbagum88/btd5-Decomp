// Bloons by name or type, and what comes out of them.
// MATCH 0x6c1984 _ZN12_GLOBAL__N_117ApplyStatusEffectEjP6CBloon
// NEAR  0x6c1a48 _ZN13CBloonFactory9SpawnCopyEPK10SBloonInfo
// NEAR  0x6c20ac _ZN13CBloonFactory12AddAbilitiesEP6CBloon
// MATCH 0x6c28c4 _ZN13CBloonFactory14CreateChildrenEPK6CBloonRNSt6__ndk16vectorIPS0_NS3_9allocatorIS5_EEEE
// MATCH 0x6c2ae0 _ZN13CBloonFactory7GetInfoEj
// MATCH 0x6c2bb0 _ZN13CBloonFactory6CreateENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6c2cdc _ZN20CBloonAbilityFactory7GetInfoEj
#include "bloon.h"
#include "status_effect.h"
#include "logger.h"
#include "bloon_ability.h"
#include "game_rules.h"
#include "profile.h"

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

CBloon *CBloonFactory::SpawnCopy(const SBloonInfo *info) {
  if (!info) return 0;
  CBloon *from = info->prototype;
  CBloon *b = new CBloon(0, Vec2(0, 0));
  b->def = info;
  b->systems = systems;
  b->SetSprite(from->CCompoundSprite::def, false, true);
  b->SetTopLeft(from->GetTopLeft());
  b->SetBottomRight(from->GetBottomRight());
  b->moveState = from->moveState;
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
    const SBloonAbilityInfo *info = systems->abilityTypes->GetInfo(1);
    int level = systems->profile->bossRound.Get();
    if (level > (int)info->bloons.size()) level = info->bloons.size();
    systems->abilities->Add(new CSpawnBloonAbility(systems, bloon, 1, info->count, info->bloons[level - 1]));
  }
  if (bloon->HasAbility(1)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetInfo(2);
    systems->abilities->Add(new CStunTowersAbility(systems, bloon, 2, info->count, info->stunDelays));
  }
  if (bloon->HasAbility(2)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetInfo(4);
    systems->abilities->Add(new CSlowTowersAbility(systems, bloon, 4, info->count, info->slowScales, info->slowRadii));
  }
  if (bloon->HasAbility(3)) {
    const SBloonAbilityInfo *info = systems->abilityTypes->GetInfo(8);
    systems->abilities->Add(new CShieldAbility(systems, bloon, 8, info->count, info->shields));
  }
}

// In freeplay and contested territory a bloon up to a ceramic gives one child instead of two.
void CBloonFactory::CreateChildren(const CBloon *bloon, std::vector<CBloon *> &out) {
  const SBloonInfo *info = GetInfo(bloon->GetTypeFlag());
  size_t n = info->children.size();
  if (bloon->GetTypeFlag() <= 0x800 && bloon->Has(kFreeplay | kContestedTerritory)) n = std::min<size_t>(n, 1);
  for (unsigned i = 0; i < n; ++i) {
    CBloon *child = Create(info->children[i]);
    if (info->childStatuses)
      for (unsigned bit = 0; bit < 32; ++bit)
        if (info->childStatuses & 1 << bit) ApplyStatusEffect(1 << bit, child);
    out.push_back(child);
  }
}

const SBloonInfo *CBloonFactory::GetInfo(unsigned type) { return Get(names.Name(0, type) + ".bloon"); }

CBloon *CBloonFactory::Create(std::string file) {
  const SBloonInfo *info = Get(file);
  return info ? SpawnCopy(info) : 0;
}

const SBloonAbilityInfo *CBloonAbilityFactory::GetInfo(unsigned type) { return Get(names.Name(4, type) + ".json"); }
