// The saved profile's file.
// MATCH 0x82405c _Z23decrypt_and_deserializeI11JSONArchive14CPlayerProfileEbRT0_NSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEb
// MATCH 0x822d18 _Z21serialize_and_encryptI11JSONArchive14CPlayerProfileEbRKT0_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x822f64 _ZN11JSONArchive9SerializeI14CPlayerProfileEEbRKT_RKfRNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEE
#include "archive_utilities.h"
#include "profile.h"

template <> void JSONInArchive::Load(CPlayerProfile &v);
template <> void JSONOutArchive::Save(const CPlayerProfile &v);
template bool decrypt_and_deserialize<JSONArchive>(CPlayerProfile &, std::string, bool);
template bool serialize_and_encrypt<JSONArchive>(const CPlayerProfile &, std::string &);
