// Debug switches by name. CDebugXml, GetValue and the file name are in the binary; nothing is loaded in this build,
// so every value reads as false.
#pragma once
#include <map>
#include <string>

class CBaseFileIO;

class CDebugXml {
public:
  explicit CDebugXml(CBaseFileIO *files);    // 0x778fac
  bool GetValue(const std::string &key);     // 0x778fc4

  std::map<std::string, bool> values;
  bool loaded;                               // +0x18
};
