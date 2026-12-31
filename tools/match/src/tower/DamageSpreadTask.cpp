// Damage that is shared by the bloons in range, the ones with the most RBE first. What pops goes
// on to the layer below.
// MATCH 0x56dda8 _GLOBAL__sub_I_DamageSpreadTask.cpp
// MATCH 0x56e2ec _ZL13HasMoreLayersP6CBloonS0_
// MATCH 0x56e358 _ZN17CDamageSpreadTaskC2EP14CWeaponFactory
// MATCH 0x56e390 _ZNK17CDamageSpreadTask5CloneEv
// MATCH 0x56e3f8 _ZN17CDamageSpreadTask4FireEP6CBloon4Vec2S2_
// MATCH 0x56e570 _ZN17CDamageSpreadTask6SpreadERNSt6__ndk16vectorIP6CBloonNS0_9allocatorIS3_EEEE
// MATCH 0x56e81c _ZN17CDamageSpreadTask6UpdateERKf
// MATCH 0x56e820 _ZN17CDamageSpreadTask4DrawEv
// MATCH 0x56e824 _ZN17CDamageSpreadTaskD0Ev
// MATCH 0x56e83c _ZNSt6__ndk16__sortIRPFbP6CBloonS2_EPS2_EEvT0_S7_T_
// MATCH 0x56eefc _ZNSt6__ndk17__sort4IRPFbP6CBloonS2_EPS2_EEjT0_S7_S7_S7_T_
// MATCH 0x56f104 _ZNSt6__ndk118__insertion_sort_3IRPFbP6CBloonS2_EPS2_EEvT0_S7_T_
// MATCH 0x56f244 _ZNSt6__ndk127__insertion_sort_incompleteIRPFbP6CBloonS2_EPS2_EEbT0_S7_T_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include "weapon_task.h"

static bool HasMoreLayers(CBloon *a, CBloon *b) {
  if (a->GetRBE() == b->GetRBE()) return a->distance > b->distance;
  return (unsigned)a->GetRBE() > (unsigned)b->GetRBE();
}

CDamageSpreadTask::CDamageSpreadTask(CWeaponFactory *f) : CWeaponTask(f), radius(0), most(0), damageTypes(0), damage(0), bossScale(1) {}

CWeaponTask *CDamageSpreadTask::Clone() const { return new CDamageSpreadTask(*this); }

void CDamageSpreadTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  MoveTo(at);
  CBloonManager *bloons = systems->bloons;
  CBloonTargetingFilter filter = factory->GetInfo(source.type.tower, source.type.weapon)->filter;
  if (!CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
  bloons->filter = &filter;
  std::vector<CBloon *> targets;
  bloons->GetBloonsInRange(at, radius, targets);
  bloons->filter = &bloons->noFilter;
  std::sort(targets.begin(), targets.end(), HasMoreLayers);
  Spread(targets);
  Finish();
}

void CDamageSpreadTask::Spread(std::vector<CBloon *> &bloons) {
  bool again;
  do {
    again = false;
    for (unsigned i = 0; i < bloons.size() && damage; ++i) {
      CBloon *b = bloons[i];
      if (!b) continue;
      if (b->popped) {
        if (b->GetTypeFlag() == 2) continue;
        if (b->def->children.empty()) continue;
        if (!b->CanBeHit()) continue;
        const SBloonInfo *def = systems->bloonTypes->GetInfo(b->def->children[0]);
        float health = def->health * systems->rules->BloonHealthMultiplier(def->type, systems->rounds->round);
        float d = health < damage ? health : damage;
        b->TakeDamage(d, damageTypes, false);
        b->ApplyStatus(new CMultiLayerDamageEffect(true), false);
        damage = damage - d;
        again = true;
      } else {
        if (!b->CanBeHit()) continue;
        float d = b->health < damage ? b->health : damage;
        if (b->boss) d = b->health < damage * bossScale ? b->health : damage * bossScale;
        b->TakeDamage(d, damageTypes, false);
        damage = damage - d;
        if (b->popped && tower) tower->AddPops(1, b);
        again = true;
      }
    }
  } while (again);
}

void CDamageSpreadTask::Update(const float &dt) {}
void CDamageSpreadTask::Draw() {}
