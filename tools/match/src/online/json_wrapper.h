// Reads JSON text. CJSONWrapper and ParseUnencryptedJSONData are in the binary.
#pragma once
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json_spirit_value.h>

class CFileSystem;
class CJSONWrapper {
public:
  CJSONWrapper(CFileSystem *files);  // 0x7b1bd0
  ~CJSONWrapper();                   // 0x7b1bdc
  bool ParseUnencryptedJSONData(const char *data, size_t size, json_spirit::mValue &value, bool complete);

  CFileSystem *files;
  bool unknown8;
};
