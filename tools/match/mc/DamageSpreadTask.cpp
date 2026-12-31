// Damage that is shared by the bloons in range, the ones with the most RBE first. What pops goes
// on to the layer below.
// MATCH 0xa3607c _ZN17CDamageSpreadTaskC2Ev
// MATCH 0xa360c4 _ZNK17CDamageSpreadTask5CloneEv
// MATCH 0xa36134 _ZN17CDamageSpreadTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa36574 _ZL13HasMoreLayersP6CBloonS0_
// MATCH 0xa365e4 _ZN17CDamageSpreadTask6SpreadERNSt6__ndk16vectorIP6CBloonNS0_9allocatorIS3_EEEE
// MATCH 0xa36944 _ZN17CDamageSpreadTask6UpdateERKf
// MATCH 0xa36948 _ZN17CDamageSpreadTask4DrawEv
// MATCH 0xa3694c _ZN17CDamageSpreadTaskD0Ev
// MATCH 0x4f3c4c _GLOBAL__sub_I_DamageSpreadTask.cpp
// MATCH 0xa36970 _ZNSt6__ndk16__sortIRPFbP6CBloonS2_EPS2_EEvT0_S7_T_
// MATCH 0xa36fd4 _ZNSt6__ndk17__sort4IRPFbP6CBloonS2_EPS2_EEjT0_S7_S7_S7_T_
// MATCH 0xa37160 _ZNSt6__ndk118__insertion_sort_3IRPFbP6CBloonS2_EPS2_EEvT0_S7_T_
// MATCH 0xa372a8 _ZNSt6__ndk127__insertion_sort_incompleteIRPFbP6CBloonS2_EPS2_EEbT0_S7_T_
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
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
#include <algorithm>
#include "weapon_task.h"

CDamageSpreadTask::CDamageSpreadTask() : radius(0), most(0), damageTypes(0), damage(0), bossScale(1) {}

CWeaponTask *CDamageSpreadTask::Clone() const { return new CDamageSpreadTask(*this); }

static bool HasMoreLayers(CBloon *a, CBloon *b) {
  if (a->GetRBE() == b->GetRBE()) return a->distance > b->distance;
  return (unsigned)a->GetRBE() > (unsigned)b->GetRBE();
}

void CDamageSpreadTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  MoveTo(at);
  CBloonManager *bloons = systems->bloons;
  CBloonTargetingFilter filter = systems->weapons->GetInfo(source.type.tower, source.type.weapon)->filter;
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
        float health = def->health * systems->rules->BloonHealthMultiplier(def->type, systems->rounds->round.Get());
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
        if (b->boss && d == damage * bossScale) d = damage;
        damage = damage - d;
        if (b->popped && tower) tower->AddPops(1);
        again = true;
      }
    }
  } while (again);
}

void CDamageSpreadTask::Update(const float &dt) {}
void CDamageSpreadTask::Draw() {}
