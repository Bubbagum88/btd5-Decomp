// BTD5
// MATCH 0x88974c _GLOBAL__sub_I_HashSha1.cpp
// MATCH 0x88920c _ZN4SHA114SHA1PadMessageEP11HL_SHA1_CTX
// MATCH 0x8892e0 _ZN4SHA123SHA1ProcessMessageBlockEP11HL_SHA1_CTX
// MATCH 0x889510 _ZN4SHA19SHA1ResetEP11HL_SHA1_CTX
// MATCH 0x88954c _ZN4SHA19SHA1InputEP11HL_SHA1_CTXPKhj
// MATCH 0x889620 _ZN4SHA110SHA1ResultEP11HL_SHA1_CTXPh
// hl_sha1.cpp of hashlib++ 0.3.4 as it comes.
#include <boost/system/error_code.hpp>
#include <hl_sha1.cpp>
