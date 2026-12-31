// BTD5
// MATCH 0x8890c0 _ZN11sha1wrapperC2Ev
// MATCH 0x889058 _ZN11sha1wrapper13updateContextEPhj
// MATCH 0x889070 _ZN11sha1wrapper12resetContextEv
// MATCH 0x889150 _ZN11sha1wrapperD2Ev
// MATCH 0x889198 _ZN11sha1wrapperD0Ev
// MATCH 0x8891e0 _GLOBAL__sub_I_HashSha1Wrapper.cpp
// MATCH 0x888e24 _ZN11sha1wrapper6hashItEv
// MATCH 0x888e90 _ZN11sha1wrapper12convToStringEPh
// MATCH 0x88907c _ZN11sha1wrapper11getTestHashEv
// hl_sha1wrapper.cpp of hashlib++ 0.3.4 as it comes.
#include <boost/system/error_code.hpp>
#include <hl_sha1wrapper.cpp>
