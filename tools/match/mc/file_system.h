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
  virtual void Read(void *to, unsigned long bytes);   // +0x48
  virtual void v50();
  virtual bool WriteAll(const std::string &text, int sync);  // +0x58
  virtual void v60();
  virtual void Write(const void *from, unsigned long bytes, int sync);  // +0x68
};

class CFileSystem {
public:
  CFile *Open(const std::string &path, const CFilePolicy &policy, int mode);  // 0xb6ce90
  bool Exists(const std::string &path, const CFilePolicy &policy) const;      // 0xb6d5fc
  char pad0[0x20];
  CFilePolicy policy;                       // +0x20
  char pad21[0x37];
  CFilePolicy userPolicy;                   // +0x58
  char pad59[0x37];
  CFilePolicy otherUserPolicy;              // +0x90
};
