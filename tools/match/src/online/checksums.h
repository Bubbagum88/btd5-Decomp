// Checksums, compression and base 64 of the online service. Names chosen.
#pragma once
#include <string>
#include <vector>

bool Compress(const std::vector<char> &data, std::string &result);       // 0x819eec
bool Decompress(const char *data, size_t size, std::string &result);     // 0x81a128
std::string base64_encode(const std::string &bindata);                   // 0x81a380
std::string base64_decode(const std::string &ascdata);                   // 0x81a564
bool EncodeBase64(const std::string &data, std::string &text);           // 0x81a6b4
bool DecodeBase64(const std::string &text, std::string &data);           // 0x81a71c
const std::string TextChecksum(const std::string &text);                 // 0x81a784
const std::string FileChecksum(const std::string &data);                 // 0x81a874
std::string FromHex(const std::string &text);                            // 0x81a98c
const std::string KeyedChecksum(const std::string &key, const std::string &text, size_t blockSize);  // 0x81aaa8, HMAC-SHA1
std::string Unquote(const std::string &text);                            // 0x81afe8
