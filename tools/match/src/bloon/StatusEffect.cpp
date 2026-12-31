// Base of all effects on bloons.
// MATCH 0x55094c _GLOBAL__sub_I_StatusEffect.cpp
// MATCH 0x550e90 _ZN13CStatusEffectC2Ei
// MATCH 0x550ebc _ZN13CStatusEffectD2Ev
// MATCH 0x550ee8 _ZN13CStatusEffectD0Ev
// MATCH 0x550eec _ZN13CStatusEffect8SetTowerEP10CBaseTower
// MATCH 0x550f2c _ZN13CStatusEffect7AddPopsEi
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "status_effect.h"

CStatusEffect::CStatusEffect(int n)
: bloon(0), stopsBloon(false), duration(2), left(2), expired(false), tower(0), layers(n), layersLeft(n), unknown30(0) {}

CStatusEffect::~CStatusEffect() {
  if (tower) tower->RemoveUser();
}

void CStatusEffect::SetTower(CBaseTower *t) {
  if (tower) tower->RemoveUser();
  tower = t;
  if (tower) tower->AddUser();
}

void CStatusEffect::AddPops(int pops) {
  if (tower) tower->AddPops(pops, 0);
}
