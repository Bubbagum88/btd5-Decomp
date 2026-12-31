// Reads whole JSON files. CJSONWrapper and ReadObject are in the binary.
#pragma once
#include "json_reader.h"

struct CFilePolicy;
enum eEncryptionType {};

class CJSONWrapper {
public:
  CJSONWrapper(void *files);   // 0x7b1bd0
  ~CJSONWrapper();             // 0x7b1bdc
  json_spirit::mObject ReadObject(std::string name, bool unknown = false);
  json_spirit::mValue ReadValue(std::string name, const CFilePolicy &policy);  // 0x7b2974
  template <class T> bool Write(T value, std::string name, eEncryptionType encryption, int sync);  // 0x7b221c for mValue

private:
  void *files;
  bool unknown8;
};
