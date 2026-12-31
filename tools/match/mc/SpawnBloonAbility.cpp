// Bloonarius: bloons come out of it as it loses health.
// MATCH 0x8ff538 _ZN18CSpawnBloonAbilityC2EP13BattleSystemsP6CBloonjiNSt6__ndk16vectorIjNS4_9allocatorIjEEEE
// MATCH 0x8ff68c _ZN18CSpawnBloonAbilityD2Ev
// MATCH 0x8ff6ec _ZN18CSpawnBloonAbilityD0Ev
// MATCH 0x8ff754 _ZN18CSpawnBloonAbility6UpdateERKf
// MATCH 0x8ff7d4 _ZN18CSpawnBloonAbility5SpawnEv
// MATCH 0x8ff98c _ZN18CSpawnBloonAbility10DrawTowersEv
#include "bloon_ability.h"
#include "bloon_manager.h"
#include "profile.h"

CSpawnBloonAbility::CSpawnBloonAbility(BattleSystems *s, CBloon *b, unsigned t, int c, std::vector<unsigned> v)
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
