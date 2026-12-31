// The MD5 of a text as hexadecimal text. File name chosen.
// MATCH 0x7feafc _GLOBAL__sub_I_MD5Text.cpp
// MATCH 0x7fec38 _Z10BytesToHexPKhj
// MATCH 0x7fee08 _Z7MD5TextRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <iomanip>
#include <sstream>
#include <string>

// hashlib++ 0.3.4
struct HL_MD5_CTX {
  unsigned long state[4];
  unsigned long count[2];
  unsigned char buffer[64];
};
class MD5 {
public:
  void MD5Init(HL_MD5_CTX *context);                                                 // 0x887a04
  void MD5Update(HL_MD5_CTX *context, unsigned char *data, unsigned int length);     // 0x887a20
  void MD5Final(unsigned char digest[16], HL_MD5_CTX *context);                      // 0x887cd0
};

// 0x7fec38
std::string BytesToHex(const unsigned char *data, unsigned int length) {
  std::ostringstream text;
  for (size_t i = 0; i < length; ++i) text << std::setw(2) << std::setfill('0') << std::hex << (unsigned int)data[i];
  return text.str();
}

// 0x7fee08
std::string MD5Text(const std::string &text) {
  MD5 md5;
  HL_MD5_CTX context = HL_MD5_CTX();
  unsigned char digest[16];
  md5.MD5Init(&context);
  md5.MD5Update(&context, (unsigned char *)text.c_str(), text.length());
  md5.MD5Final(digest, &context);
  return BytesToHex(digest, 16);
}
