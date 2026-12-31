// Makes the effect of a weapon and puts it on the bloon.
// MATCH 0x560cfc _GLOBAL__sub_I_ApplyStatusEffectTask.cpp
// MATCH 0x561240 _ZN22CApplyStatusEffectTaskC2EP14CWeaponFactory
// MATCH 0x5612d8 _ZN22CApplyStatusEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0x561a1c _ZN16CIceStatusEffectC2EP15CTextureManagerfi
// NEAR  0x561aa0 _ZN17CGlueStatusEffectC2EP15CTextureManagerffiff
// MATCH 0x561b4c _ZN25CAbsoluteZeroStatusEffectC2EP15CTextureManagerfi
// MATCH 0x561bc8 _ZN22CApplyStatusEffectTaskD2Ev
// MATCH 0x561c14 _ZN22CApplyStatusEffectTaskD0Ev
// MATCH 0x561c68 _ZNK22CApplyStatusEffectTask5CloneEv
// MATCH 0x561d0c _ZN25CAbsoluteZeroStatusEffectD0Ev
// MATCH 0x561d30 _ZNK25CAbsoluteZeroStatusEffect5CloneEv
// MATCH 0x561ddc _ZNK25CAbsoluteZeroStatusEffect7GetFlagEv
// MATCH 0x561de4 _ZThn56_N25CAbsoluteZeroStatusEffectD1Ev
// MATCH 0x561dfc _ZThn56_N25CAbsoluteZeroStatusEffectD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"

CApplyStatusEffectTask::CApplyStatusEffectTask(CWeaponFactory *f) : CWeaponTask(f), flag(0), duration(0), interval(-1), glueTime(0), layers(0), speed(0), bossSpeed(0), chance(1), unknown1b8(0),
      flag1bc(false), flag1bd(false), when(2), mostAge(-1), range(0), damage(0), allLayers(false), force(false) {}

CWeaponTask *CApplyStatusEffectTask::Clone() const { return new CApplyStatusEffectTask(*this); }

void CApplyStatusEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (!bloon || !targets.Accepts(bloon)) {
    Finish();
    return;
  }
  float time = modifiers.GetStatusDuration(duration);
  float scale = modifiers.GetStatusSpeedScale(speed);
  CStatusEffect *e = 0;
  switch (flag) {
    case kIce:
      e = new CIceStatusEffect(systems->textures, time, layers);
      break;
    case kGlue:
      e = new CGlueStatusEffect(systems->textures, time, scale, layers, interval, glueTime);
      break;
    case kGlueOnTrack:
      e = new CWeaponStatusEffect(kGlueOnTrack, CWeaponStatusEffect::kOnLastPop,
                                  tower->weapons.at(2)->GetWeapon());
      break;
    case kNapalm:
      e = new CNapalmStatusEffect(systems->textures, systems->unknown30, time, interval);
      break;
    case kMoveToPath:
      if (tower->NextRandomUnit() <= chance) e = new CMoveToPathStatusEffect(kIce | kGlue | kStun, 0.05f, 0.7f);
      break;
    case kStun:
      e = new CStunStatusEffect(systems->textures, systems->unknown30, time, layers);
      break;
    case kCrippleMOAB:
      bloon->RemoveStatus(kCrippleMOAB);
      if (bloon->GetTypeFlag() == 0x8000)
        e = new CCrippleMOABEffect(time * 0.35f);
      else
        e = new CCrippleMOABEffect(time);
      break;
    case kViralFrost:
      e = new CViralFrostStatusEffect(tower->weapons.at(4)->GetWeapon(), duration, spreads);
      break;
    case kIceShards:
      e = new CWeaponStatusEffect(kIceShards, when, tower->weapons.at(3)->GetWeapon(), layers,
                                  weaponDelay);
      break;
    case kMultiLayerDamage:
      e = new CMultiLayerDamageEffect(flag1bc);
      break;
    case kPermafrost:
      e = new CModifySpeedStatusEffect(kPermafrost, scale, -1, layers);
      break;
    case kSlow:
      e = bloon->boss ? new CBossModifySpeedStatusEffect(kSlow, bossSpeed, time, layers)
                      : new CModifySpeedStatusEffect(kSlow, scale, time, layers);
      break;
    case kSabotage:
      if (!bloon->boss && (mostAge < 0 || bloon->age <= mostAge))
        e = new CModifySpeedStatusEffect(kSabotage, scale, time, layers);
      break;
    case kSignalFlare:
      e = new CSignalFlareStatusEffect();
      break;
    case kBeeTarget:
      e = new CBeeTarget();
      break;
    case kBeeSting:
      e = new CBeeSting(systems->textures, duration, interval);
      break;
    case kAbsoluteZero:
      e = new CAbsoluteZeroStatusEffect(systems->textures, time, layers);
      break;
    case kAbsoluteZeroPermafrost:
      e = new CModifySpeedStatusEffect(kAbsoluteZeroPermafrost, scale, -1, layers);
      break;
    case kFoam:
      e = new CFoamStatusEffect();
      break;
    case kShredBloon:
      e = new CShredBloon(time, interval, damage, allLayers);
      break;
    case kMoveOnCurve:
      e = new CMoveOnCurveStatusEffect(time);
      break;
    case kDaze:
      e = new CDazeStatusEffect(systems->textures, systems->unknown30, time, layers);
      break;
    case kVac:
      e = new CVacStatusEffect(time, layers);
      break;
    case kBloonChipperSuck:
      e = new CBloonChipperSuckStatusEffect(layers);
      break;
    case kDamageOverTime:
      e = new CDamageOverTimeStatusEffect(layers, interval, range);
      break;
    case kDamageMultiplier:
      e = new CDamageMultiplierStatusEffect(duration);
      break;
  }
  if (e) {
    if (tower) e->SetTower(tower);
    bool all = modifiers.CanPopAllBloons(false) && bloon->GetTypeFlag() < 0x2000;
    bloon->ApplyStatus(e, all || force);
  }
  Finish();
}
