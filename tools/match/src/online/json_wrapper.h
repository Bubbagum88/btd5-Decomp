// Reads JSON text. CJSONWrapper and ParseUnencryptedJSONData are in the binary.
#pragma once
#define JSON_SPIRIT_MVALUE_ENABLED
#include <json/json.h>
#include <json_spirit_value.h>

// json_spirit as built into the game: a third argument, always 0 here (the precision of doubles in later versions).
namespace json_spirit {
std::string write_string(const mValue &value, unsigned int options, unsigned int precision);  // 0x897794
}

class CFilePolicy {
  char unknown0;  // the rest is in src/proj/file_io.h
};
class CFileSystem {
public:
  char unknown0[0x90];
  CFilePolicy policy;  // +0x90
};
class CJSONWrapper {
public:
  CJSONWrapper(CFileSystem *files);  // 0x7b1bd0
  ~CJSONWrapper();                   // 0x7b1bdc
  json_spirit::mObject ReadObject(std::string name, const CFilePolicy &policy);  // 0x7b27cc
  bool ParseUnencryptedJSONData(const char *data, size_t size, json_spirit::mValue &value, bool complete);
  bool ParseJSONData(const char *data, size_t size, Json::Value &value, bool complete);  // 0x7b3480

  CFileSystem *files;
  bool unknown8;
};
