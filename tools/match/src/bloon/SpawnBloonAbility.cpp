// Bloonarius: bloons come out of it as it loses health.
// MATCH 0x539a00 _GLOBAL__sub_I_SpawnBloonAbility.cpp
// MATCH 0x539f44 _ZN18CSpawnBloonAbilityC2EP19CGameSystemPointersP6CBloonjiNSt6__ndk16vectorIjNS4_9allocatorIjEEEE
// MATCH 0x53a04c _ZN18CSpawnBloonAbilityD2Ev
// MATCH 0x53a07c _ZN18CSpawnBloonAbilityD0Ev
// MATCH 0x53a0b4 _ZN18CSpawnBloonAbility6UpdateERKf
// MATCH 0x53a144 _ZN18CSpawnBloonAbility5SpawnEv
// MATCH 0x53a41c _ZN18CSpawnBloonAbility10DrawTowersEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "bloon_ability.h"
#include "bloon_manager.h"
#include "bloon_factory.h"

CSpawnBloonAbility::CSpawnBloonAbility(CGameSystemPointers *s, CBloon *b, unsigned t, int c, std::vector<unsigned> v)
    : CBloonAbility(s, b, t), health(b->health), count(c), left(c), types(v) {
  maxHealth = systems->boss->health;
  left = health / maxHealth * count;
}
CSpawnBloonAbility::~CSpawnBloonAbility() {}

void CSpawnBloonAbility::Update(const float &dt) {
  int now = Positive(bloon->health) / maxHealth * count;
  if (left == now) return;
  int n = left - now;
    for (int i = 0; i < n; ++i) {
      int l = left--;
      if (l > 0 && l != count) Spawn();
    }
}

void CSpawnBloonAbility::Spawn() {
  float half = (bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f < 20
                   ? (bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f : 20;
  size_t i = (long)count - (long)left - 2;
  float distance = bloon->distance - half * 0;
  unsigned type = types.at(i);
  CBloon *b = systems->bloonTypes->Make(systems->bloonTypes->Name(0, type) + ".bloon", 0);
  b->distance = distance - (float)((int)i * 5);
  systems->bloons->Add(b);
}
