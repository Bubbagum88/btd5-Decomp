// What the abilities of bosses have in common.
// MATCH 0x5334ac _GLOBAL__sub_I_BloonAbility.cpp
// MATCH 0x5339f0 _ZN13CBloonAbilityC2EP19CGameSystemPointersP6CBloonj
// MATCH 0x533a08 _ZN13CBloonAbilityD2Ev
// MATCH 0x533a0c _ZN13CBloonAbilityD0Ev
// MATCH 0x533a10 _ZN13CBloonAbility4DrawEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "bloon_ability.h"

CBloonAbility::CBloonAbility(CGameSystemPointers *s, CBloon *b, unsigned t) : bloon(b), systems(s), type(t) {}
CBloonAbility::~CBloonAbility() {}
void CBloonAbility::Draw() {}
