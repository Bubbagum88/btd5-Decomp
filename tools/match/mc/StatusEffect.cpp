// Base of all effects on bloons.
// MATCH 0x907624 _ZN13CStatusEffectC2Ei
// MATCH 0x907654 _ZN13CStatusEffectD2Ev
// MATCH 0x907688 _ZN13CStatusEffectD0Ev
// MATCH 0x9076c8 _ZN13CStatusEffect8SetTowerEP10CBaseTower
// MATCH 0x90770c _ZN13CStatusEffect7AddPopsEi
// MATCH 0x900fdc _ZNK13CStatusEffect11ModifySpeedEf
#include "status_effect.h"

CStatusEffect::CStatusEffect(int n)
: bloon(0), stopsBloon(false), duration(2), left(2), layers(n), layersLeft(n) { expired = false; tower = 0; unknown30 = 0; }

CStatusEffect::~CStatusEffect() {
  if (tower) tower->RemoveUser();
}

void CStatusEffect::SetTower(CBaseTower *t) {
  if (tower) tower->RemoveUser();
  tower = t;
  if (tower) tower->AddUser();
}

void CStatusEffect::AddPops(int pops) {
  if (tower) tower->AddPops(pops);
}
