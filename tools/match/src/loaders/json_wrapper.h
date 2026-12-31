// Reads whole JSON files. CJSONWrapper and ReadObject are in the binary.
#pragma once
#include "json_reader.h"

class CFileSystem;
class CJSONWrapper {
public:
  CJSONWrapper(CFileSystem *files);   // 0xbd1610
  ~CJSONWrapper();             // 0xbd161c
  json_spirit::mObject ReadObject(std::string name, bool unknown = false);
  template <class T> bool Write(T value, std::string name, int encryption, int sync);  // 0x7b1be0 for json_spirit::Object

  CFileSystem *files;
  bool unknown8;
};
