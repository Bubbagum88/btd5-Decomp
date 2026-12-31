// Bloonarius: bloons come out of it as it loses health.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "bloon_ability.h"
#include "bloon_manager.h"
#include "profile.h"

CSpawnBloonAbility::CSpawnBloonAbility(CGameSystemPointers *s, CBloon *b, unsigned t, int c, std::vector<unsigned> v)
    : CBloonAbility(s, b, t), health(b->health), count(c), left(c), types(v) {
  maxHealth = BossHealth(systems->profile->bossRound.Get(), b->GetTypeFlag());
  left = health / maxHealth * count;
}
CSpawnBloonAbility::~CSpawnBloonAbility() {}

void CSpawnBloonAbility::Update(const float &dt) {
  int now = Positive(bloon->health) / maxHealth * count;
  int n = left - now;
  if (n != 0)
    for (int i = 0; i < n; ++i) {
      int all = count, l = left;
      left = l - 1;
      if (l > 0 && l != all) Spawn();
    }
}

void CSpawnBloonAbility::Spawn() {
  float half = (bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f < 20
                   ? (bloon->GetBottomRight().x - bloon->GetTopLeft().x) * 0.5f : 20;
  half *= 0;
  size_t i = (long)count - (long)left - 2;
  float distance = bloon->distance - half;
  unsigned type = types.at(i);
  CBloon *b = systems->bloonTypes->Make(systems->bloonTypes->Name(0, type) + ".bloon");
  b->distance = distance - (float)((int)i * 5);
  systems->bloons->Add(b);
}
