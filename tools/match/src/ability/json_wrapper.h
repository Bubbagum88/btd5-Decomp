// Reads whole JSON files. CJSONWrapper and ReadObject are in the binary.
#pragma once
#include "json_reader.h"

class CJSONWrapper {
public:
  CJSONWrapper(void *files);   // 0xbd1610
  ~CJSONWrapper();             // 0xbd161c
  json_spirit::mObject ReadObject(std::string name, bool unknown = false);

private:
  void *files;
  bool unknown8;
};
