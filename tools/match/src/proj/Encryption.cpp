// BTD5
// MATCH 0x839dbc _GLOBAL__sub_I_Encryption.cpp
// MATCH 0x839de8 _ZN11IEncryptionC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKi
// MATCH 0x839e48 _ZN11IEncryptionD2Ev
// MATCH 0x839e68 _ZN11IEncryptionD0Ev
#include <boost/system/error_code.hpp>
#include "encryption.h"

IEncryption::IEncryption(const std::string &n, const int &v) {
  name = n;
  version = v;
}

IEncryption::~IEncryption() {}
