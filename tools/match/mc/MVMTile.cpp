// The tile of a Monkey vs Monkey match. Names are ours.
// MATCH 0x7b86f8 _ZN11CAttackDataC2Ev
// MATCH 0x6bf114 _ZN11MVMOpponentC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiiiS8_
#include "mvm_tile.h"

CAttackData::CAttackData()
    : strongestBloon(2), theme(10), extraStrong(false), researchLevel(-1), isRevenge(false), received(0) {}
