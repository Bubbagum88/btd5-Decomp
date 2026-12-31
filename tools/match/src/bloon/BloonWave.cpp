// A wave of bloons. The class names, SWaveInfo and the constructor's signature are
// in the binary, member names are ours.
// MATCH 0x52c568 _GLOBAL__sub_I_BloonWave.cpp
// MATCH 0x52caac _ZN10CBloonWaveC2ERK9SWaveInfoP19CGameSystemPointers
// MATCH 0x52cb18 _ZN10CBloonWaveD2Ev
// MATCH 0x52cb1c _ZN10CBloonWave6UpdateERKf
// MATCH 0x52cb54 _ZN10CBloonWave10SpawnBloonEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <string>
#include "bloon_wave.h"
#include "bloon_factory.h"
#include "status_effect.h"
#include "round_manager.h"
#include "logger.h"
#include "mc_min.h"

CBloonWave::CBloonWave(const SWaveInfo &info, CGameSystemPointers *const systems)
    : systems(systems), info(info), interval(0), timer(-info.start) {
  if (this->info.count != 0)
    interval = this->info.duration / this->info.count;
  else
    Logger::Get().Log("Game/Objects/Waves/BloonWave.cpp", __PRETTY_FUNCTION__, 32,
                      "Wave has been told to spawn 0 bloons");
}

CBloonWave::~CBloonWave() {}

void CBloonWave::Update(const float &dt) {
  timer += dt;
  if (timer >= interval) {
    SpawnBloon();
    timer -= interval;
  }
}

void CBloonWave::SpawnBloon() {
  if (!systems || info.count == 0) return;
  --info.count;
  std::string name = systems->bloonTypes->Name(0, info.bloon);
  CBloon *bloon = systems->bloonTypes->Make(name + ".bloon", 0);
  if (!bloon) return;
  if (info.camo) bloon->ApplyStatus(new CCamoStatusEffect, false);
  if (info.regen) bloon->ApplyStatus(new CRegenStatusEffect, false);
  bool freeplay = systems->rounds->round > systems->rules->targetRound;
  if (freeplay) bloon->ApplyStatus(new CFreeplayStatusEffect(systems->textures), false);  systems->bloons->Add(bloon);
}
