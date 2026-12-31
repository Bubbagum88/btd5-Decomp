// What the abilities of bosses have in common.
// MATCH 0x8fb5cc _ZN13CBloonAbilityC2EP13BattleSystemsP6CBloonj
// MATCH 0x8fb5e8 _ZN13CBloonAbilityD2Ev
// MATCH 0x8fb5ec _ZN13CBloonAbilityD0Ev
// MATCH 0x8fb5f0 _ZN13CBloonAbility4DrawEv
#include "bloon_ability.h"

CBloonAbility::CBloonAbility(BattleSystems *s, CBloon *b, unsigned t) : bloon(b), systems(s), type(t) {}
CBloonAbility::~CBloonAbility() {}
void CBloonAbility::Draw() {}
