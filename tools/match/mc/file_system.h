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
  virtual void v10();
  virtual void v18();
  virtual void v20();
  virtual void v28();
  virtual void v30();
  virtual void ReadAll(std::string &text);  // +0x38
};

class CFileSystem {
public:
  CFile *Open(const std::string &path, const CFilePolicy &policy, int mode);  // 0xb6ce90
};
