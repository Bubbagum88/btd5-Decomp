// The checksums under the messages. File name chosen.
// MATCH 0x8197f0 _GLOBAL__sub_I_NKSignature.cpp
// MATCH 0x81999c _ZN11NKSignature9MakeNonceEll
// MATCH 0x819a24 _ZN12StringHelper6FormatIJmmmEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x819c54 _ZN11NKSignature4SignERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_S8_
// MATCH 0x819dc4 _ZN11NKSignature6VerifyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_S8_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../ability/string_helper.h"
#include "checksums.h"
#include "nk_manager.h"

// 0x81999c
const std::string NKSignature::MakeNonce(long startTime, long bootTime) {
  static unsigned long count = 0;
  return StringHelper::Format("%lu:%lu:%lu", count++, (unsigned long)startTime, (unsigned long)bootTime);
}

// 0x819c54
const std::string NKSignature::Sign(const std::string &session, const std::string &secret, const std::string &data, const std::string &nonce) {
  return TextChecksum(session + secret + data + nonce);
}

// 0x819dc4
bool NKSignature::Verify(const std::string &session, const std::string &secret, const std::string &data, const std::string &signature) {
  return signature == KeyedChecksum(secret, data, 64);
}
