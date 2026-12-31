// CJSONWrapper with everything it uses. The other loaders need only the few lines of json_wrapper.h.
#pragma once
#include <stack>
#include "json_reader.h"

typedef unsigned char byte;                  // the names are in the error texts
typedef unsigned long uint64;
int CRC32(const char *data, size_t size);    // 0x878bc0
class CStephenEncryption {
public:
  CStephenEncryption();                      // 0x8397f8
  virtual ~CStephenEncryption();             // 0x83987c
  virtual void Encrypt(byte *data, size_t size);  // 0x839898
  virtual void Decrypt(byte *data, size_t size);  // 0x839b28
  unsigned state[8];
};
struct SFileIOResult {
  SFileIOResult() : unknown8(0), unknown10(0) {}
  int error;
  uint64 unknown8, unknown10;
  std::string message;
};
class IFile {
public:
  enum eWriteSyncBehaviour { kNoSync };
  virtual ~IFile();
  virtual void Close(eWriteSyncBehaviour sync);
  virtual void V18();
  virtual uint64 GetSize();                  // +0x20
  virtual void V28(); virtual void V30();
  virtual bool ReadString(std::string &out);  // +0x38
  virtual SFileIOResult ReadStringResult(std::string &out);
  virtual uint64 ReadBytes(byte *data, uint64 size);  // +0x48
  virtual SFileIOResult ReadBytesResult(byte *data, uint64 size);
  virtual bool WriteString(const std::string &text, eWriteSyncBehaviour sync);
  virtual SFileIOResult WriteStringResult(const std::string &text, eWriteSyncBehaviour sync);  // +0x60
  virtual uint64 WriteBytes(byte *data, uint64 size, eWriteSyncBehaviour sync);
  virtual SFileIOResult WriteBytesResult(byte *data, uint64 size, eWriteSyncBehaviour sync);   // +0x70
};
struct CFilePolicy { char pad0[0x38]; };
enum eFileOpenMode { kRead = 1, kWrite };
enum eEncryptionType { kPlain, kDGData };
class CBaseFileIO {
public:
  IFile *OpenFile(const std::string &name, const CFilePolicy &policy, eFileOpenMode mode);  // 0x75934c
  char pad0[0x20];
  CFilePolicy assetPath;                     // +0x20
  CFilePolicy savePath;                      // +0x58
};
namespace json_spirit {
std::string write_string(const Value &value, unsigned options = 0, unsigned precision = 0);  // 0x897624
}
namespace Json {                             // JsonCpp 0.6
class Value;
class Features { bool allowComments, strictRoot; };
class Reader {
public:
  Reader();                                  // 0x8898d0
  bool parse(const std::string &text, Value &root, bool comments);  // 0x889900
private:
  struct Token { int type; const char *start, *end; };
  struct ErrorInfo { Token token; std::string message; const char *extra; };
  std::stack<Value *> nodes;
  std::deque<ErrorInfo> errors;
  std::string document;
  const char *begin, *end, *current, *lastValueEnd;
  Value *lastValue;
  std::string commentsBefore;
  Features features;
  bool collectComments;
};
}
class CJSONWrapper {
public:
  CJSONWrapper(CBaseFileIO *files);          // 0x7b1bd0
  ~CJSONWrapper();                           // 0x7b1bdc
  template <class T> bool Write(T value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync);  // 0x7b1be0, 0x7b221c
  json_spirit::mObject ReadObject(std::string name, const CFilePolicy &policy);  // 0x7b27cc
  json_spirit::mValue ReadValue(std::string name, const CFilePolicy &policy);    // 0x7b2974
  json_spirit::mObject ReadObject(std::string name, bool saved);  // 0x7b2bb0
  json_spirit::mValue ReadValue(std::string name, bool saved);    // 0x7b2d58
  bool ParseUnencryptedJSONData(const std::string &text, json_spirit::mValue &value, bool quiet);
  bool ParseJSONData(byte *data, size_t size, json_spirit::mValue &value, bool quiet);  // 0x7b2fa8
  std::pair<std::string, bool> ReadDGData(byte *data, size_t size);                     // 0x7b3110
  bool ParseJSONData(byte *data, size_t size, Json::Value &value, bool quiet);          // 0x7b3480

private:
  static const size_t kHeaderSize = 14;      // "DGDATA" and the CRC-32 in hex
  template <class T>
  SFileIOResult WriteFile(T value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync);  // 0x7b1d7c, 0x7b23b8
  CBaseFileIO *files;
  bool wrappedOnly;                          // +0x8, refuse files that aren't DGDATA
};
