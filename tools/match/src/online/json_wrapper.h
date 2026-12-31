// Reads JSON text. CJSONWrapper and ParseUnencryptedJSONData are in the binary.
#pragma once
#define JSON_SPIRIT_MVALUE_ENABLED
#include <stdint.h>
#include <string>
#include <json/json.h>
#include <json_spirit_value.h>

// json_spirit as built into the game: a third argument, always 0 here (the precision of doubles in later versions).
namespace json_spirit {
std::string write_string(const mValue &value, unsigned int options, unsigned int precision);  // 0x897794
}

class CFilePolicy {
  char unknown0;  // the rest is in src/proj/file_io.h
};
struct SFileIOResult {
  int error;             // 0 = all is well
  uint64_t transferred;  // +0x8
  uint64_t attempted;    // +0x10
  std::string message;   // +0x18
};
class IFile {
public:
  enum eWriteSyncBehaviour { SYNC, NO_SYNC };
  virtual ~IFile() {}
  virtual void Close(eWriteSyncBehaviour sync) = 0;
  virtual const std::string &GetPath() const = 0;
  virtual uint64_t GetSize() const = 0;
  virtual void SetPosition(uint64_t position) = 0;
  virtual uint64_t GetPosition() const = 0;
  virtual bool ReadString(std::string &text) = 0;                                                     // +0x38
  virtual SFileIOResult ReadStringWithResult(std::string &text) = 0;
  virtual uint64_t ReadBytes(uint8_t *buffer, uint64_t length) = 0;
  virtual SFileIOResult ReadBytesWithResult(uint8_t *buffer, uint64_t length) = 0;
  virtual bool WriteString(const std::string &text, eWriteSyncBehaviour sync) = 0;                    // +0x58
  virtual SFileIOResult WriteStringWithResult(const std::string &text, eWriteSyncBehaviour sync) = 0; // +0x60
  virtual uint64_t WriteBytes(uint8_t *data, uint64_t length, eWriteSyncBehaviour sync) = 0;
  virtual SFileIOResult WriteBytesWithResult(uint8_t *data, uint64_t length, eWriteSyncBehaviour sync) = 0;
};
class CFileSystem {
public:
  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, int mode);  // 1 = read, 2 = write
  bool Exists(const std::string &path, const CFilePolicy &policy);                              // 0x7598e8
  bool FileDelete(const std::string &path, const CFilePolicy &policy);                          // 0x759ae0
  bool FileRename(const std::string &from, const std::string &to, const CFilePolicy &policy);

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
