// Access to the game's files. CFilePolicy is in the binary, the other names are ours.
#pragma once
#include <string>

class CFilePolicy {
public:
  CFilePolicy(const CFilePolicy &other);
  ~CFilePolicy();
};

class CFile {
public:
  virtual ~CFile();
  virtual void Close(int unknown);          // +0x10
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void ReadAll(std::string &text);  // +0x38
  virtual void v40();
  virtual void Read(void *to, int bytes);   // +0x48
};

class CFileSystem {
public:
  CFile *Open(const std::string &path, const CFilePolicy &policy, int mode);  // 0xb6ce90
  bool Exists(const std::string &path, const CFilePolicy &policy);  // 0x7598e8
  bool FileDelete(const std::string &path, const CFilePolicy &policy);  // 0x759ae0, in the binary
  char pad0[0x58];
  CFilePolicy policy;                       // +0x58
};
