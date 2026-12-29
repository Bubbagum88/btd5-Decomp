// Accessors of the anti-tamper values, one instance per type.
// MATCH 0x6814c0 _ZNK10ObfuscatedIjE3GetEv
// MATCH 0x676464 _ZNK10ObfuscatedIiE3GetEv
// MATCH 0x69db80 _ZNK10ObfuscatedIfE3GetEv
// MATCH 0x681300 _ZNK10ObfuscatedImE3GetEv
// MATCH 0x7ea3f0 _ZNK10ObfuscatedIdE3GetEv
// MATCH 0x683370 _ZN10ObfuscatedImE3SetERKm
// MATCH 0x7ea268 _ZN10ObfuscatedIdE3SetERKd
// MATCH 0x672770 _ZN10MaskedCopyIjEC2Ev
// MATCH 0x672bc0 _ZN10MaskedCopyIiEC2Ev
// MATCH 0x6729c8 _ZN10MaskedCopyIfEC2Ev
// SYM 0x1d1cc0 rand
#include "mc_min.h"

template class Obfuscated<unsigned>;
template class Obfuscated<int>;
template class Obfuscated<float>;
template class Obfuscated<unsigned long>;
template class Obfuscated<double>;
template MaskedCopy<unsigned>::MaskedCopy();
template MaskedCopy<int>::MaskedCopy();
template MaskedCopy<float>::MaskedCopy();
