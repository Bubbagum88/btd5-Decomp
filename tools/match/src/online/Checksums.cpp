// Checksums, compression and base 64 of the online service, and the parameters of a URL. File name chosen.
// MATCH 0x81b4dc _GLOBAL__sub_I_Checksums.cpp
// MATCH 0x819eec _Z8CompressRKNSt6__ndk16vectorIcNS_9allocatorIcEEEERNS_12basic_stringIcNS_11char_traitsIcEES2_EE
// MATCH 0x81a038 _Z7DeflateR7SBufferRKS_
// MATCH 0x81a128 _Z10DecompressPKcmRNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x81a290 _Z7InflateR7SBufferRKS_
// MATCH 0x81a380 _Z13base64_encodeRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81a564 _Z13base64_decodeRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81a6b4 _Z12EncodeBase64RKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERS5_
// MATCH 0x81a71c _Z12DecodeBase64RKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERS5_
// MATCH 0x81a784 _Z12TextChecksumRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81a874 _Z12FileChecksumRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81a98c _Z7FromHexRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81aaa8 _Z13KeyedChecksumRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_m
// MATCH 0x81afe8 _Z7UnquoteRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x81b13c _ZN14CUrlParametersC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x81b498 _ZNK14CUrlParameters3GetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERS6_
#include <boost/system/error_code.hpp>
#include <ctype.h>
#include <stdlib.h>
#include <zlib.h>
#include <limits>
#include <stdexcept>
#include <boost/algorithm/string/predicate.hpp>
#include "checksums.h"
#include "hashlib.h"
#include "url_parameters.h"

struct SBuffer {
  SBuffer() : data(NULL), size(0), capacity(0) {}
  ~SBuffer() { Free(); }
  void Free() {
    if (data) {
      delete[] data;
      data = NULL;
      size = 0;
      capacity = 0;
    }
  }
  char *Reserve(long bytes) {
    if (capacity < bytes) {
      Free();
      data = new char[bytes];
      capacity = bytes;
    }
    return data;
  }

  char *data;
  uLongf size;
  long capacity;
};

// 0x81a038. A result of more than 8 KB fails: zlib does not say how much room it needs, so the second try has the same size.
inline int Deflate(SBuffer &out, const SBuffer &in) {
  if (out.size == 0) {
    out.Reserve(0x2000);
    out.size = 0x2000;
  }
  int error = compress((Bytef *)out.data, &out.size, (const Bytef *)in.data, in.size);
  if (error == Z_BUF_ERROR) {
    int size = out.size;
    out.Reserve(size);
    out.size = size;
    error = compress((Bytef *)out.data, &out.size, (const Bytef *)in.data, in.size);
  }
  return error;
}

// 0x819eec
bool Compress(const std::vector<char> &data, std::string &result) {
  SBuffer out;
  SBuffer in;
  in.data = (char *)data.data();
  in.size = data.size();
  int error = Deflate(out, in);
  in.data = NULL;
  if (error == Z_BUF_ERROR) return false;
  result = std::string(out.data, out.size);
  return true;
}

// 0x81a290
inline int Inflate(SBuffer &out, const SBuffer &in) {
  if (out.size == 0) {
    out.Reserve(0x2000);
    out.size = 0x2000;
  }
  int error = uncompress((Bytef *)out.data, &out.size, (const Bytef *)in.data, in.size);
  if (error == Z_BUF_ERROR) {
    int size = out.size;
    out.Reserve(size);
    out.size = size;
    error = uncompress((Bytef *)out.data, &out.size, (const Bytef *)in.data, in.size);
  }
  return error;
}

// 0x81a128
bool Decompress(const char *data, size_t size, std::string &result) {
  if (size) {
    SBuffer out;
    SBuffer in;
    in.data = (char *)data;
    in.size = size;
    int error = Inflate(out, in);
    in.data = NULL;
    if (error == Z_BUF_ERROR) return false;
    result = std::string(out.data, out.size);
    return true;
  }
  result = "";
  return true;
}

// Public base 64 code.
static const char b64_table[65] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char reverse_table[128] = {
    64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
    64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 62, 64, 64, 64, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 64, 64, 64, 64, 64, 64,
    64, 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 64, 64, 64, 64, 64,
    64, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 64, 64, 64, 64, 64};

// 0x81a380
std::string base64_encode(const std::string &bindata) {
  if (bindata.size() > (std::numeric_limits<std::string::size_type>::max() / 4u) * 3u) {
    throw std::length_error("Converting too large a string to base64.");
  }
  const std::size_t binlen = bindata.size();
  std::string retval((((binlen + 2) / 3) * 4), '=');
  std::size_t outpos = 0;
  int bits_collected = 0;
  unsigned int accumulator = 0;
  const std::string::const_iterator binend = bindata.end();
  for (std::string::const_iterator i = bindata.begin(); i != binend; ++i) {
    accumulator = (accumulator << 8) | (*i & 0xffu);
    bits_collected += 8;
    while (bits_collected >= 6) {
      bits_collected -= 6;
      retval[outpos++] = b64_table[(accumulator >> bits_collected) & 0x3fu];
    }
  }
  if (bits_collected > 0) {
    accumulator <<= 6 - bits_collected;
    retval[outpos++] = b64_table[accumulator & 0x3fu];
  }
  return retval;
}

// 0x81a564
std::string base64_decode(const std::string &ascdata) {
  std::string retval;
  const std::string::const_iterator last = ascdata.end();
  int bits_collected = 0;
  unsigned int accumulator = 0;
  for (std::string::const_iterator i = ascdata.begin(); i != last; ++i) {
    const int c = *i;
    if (isspace(c) || c == '=') continue;
    if ((c > 127) || (c < 0) || (reverse_table[c] > 63)) {
      throw std::invalid_argument("This contains characters not legal in a base64 encoded string.");
    }
    accumulator = (accumulator << 6) | reverse_table[c];
    bits_collected += 6;
    if (bits_collected >= 8) {
      bits_collected -= 8;
      retval += (char)((accumulator >> bits_collected) & 0xffu);
    }
  }
  return retval;
}

// 0x81a6b4
bool EncodeBase64(const std::string &data, std::string &text) {
  try {
    text = base64_encode(data);
  } catch (const std::exception &) {
    return false;
  }
  return true;
}

// 0x81a71c
bool DecodeBase64(const std::string &text, std::string &data) {
  try {
    data = base64_decode(text);
  } catch (const std::exception &) {
    return false;
  }
  return true;
}

// 0x81a784
const std::string TextChecksum(const std::string &text) {
  md5wrapper md5;
  return md5.getHashFromString(text);
}

// 0x81a874
const std::string FileChecksum(const std::string &data) {
  std::string text;
  text += "LOC_GENERIC_YES";
  text += TextChecksum(data);
  text += "LOC_GENERIC_NO";
  const std::string result = TextChecksum(text);
  text.clear();
  return result;
}

// 0x81a98c
std::string FromHex(const std::string &text) {
  std::string result;
  for (size_t i = 0; i < text.length(); i += 2) result.push_back((char)strtol(text.substr(i, 2).c_str(), NULL, 16));
  return result;
}

// 0x81aaa8
const std::string KeyedChecksum(const std::string &secret, const std::string &text, size_t blockSize) {
  sha1wrapper sha1;
  std::string key = secret;
  if (blockSize < (int)key.length()) key = FromHex(sha1.getHashFromString(key));
  if (blockSize > (int)key.length()) key.insert(key.length(), blockSize - key.length(), 0);
  std::string inner(blockSize, 0);
  std::string outer(blockSize, 0);
  for (size_t i = 0; i < blockSize; ++i) {
    inner[i] = key[i] ^ 0x36;
    outer[i] = key[i] ^ 0x5c;
  }
  std::string hash = FromHex(sha1.getHashFromString(inner + text));
  return sha1.getHashFromString(outer + hash);
}

// 0x81afe8
std::string Unquote(const std::string &text) {
  static const std::string prefix = "W/";
  if (boost::starts_with(text, prefix)) return text.substr(prefix.length());
  return text;
}

// 0x81b13c
CUrlParameters::CUrlParameters(const std::string &url) {
  std::string::const_iterator it = std::find(url.begin(), url.end(), '?');
  while (it != url.end()) {
    std::string::const_iterator end = std::find(it + 1, url.end(), '&');
    std::string pair(it + 1, end);
    size_t equals = pair.find('=');
    if (equals != std::string::npos) {
      std::string name = pair.substr(0, equals);
      std::string value = pair.substr(equals + 1);
      if (!name.empty()) parameters[name] = value;
    }
    it = end;
  }
}

// 0x81b498
bool CUrlParameters::Get(const std::string &name, std::string &value) const {
  std::map<std::string, std::string>::const_iterator it = parameters.find(name);
  if (it == parameters.end()) return false;
  value = it->second;
  return true;
}
