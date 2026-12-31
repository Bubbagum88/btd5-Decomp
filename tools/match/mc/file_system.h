// Access to the game's files. CFilePolicy is in the binary, the other names are ours.
#pragma once
#include <string>

class CFilePolicy {
public:
  CFilePolicy(const CFilePolicy &other);
  ~CFilePolicy();
};

class IFile {
public:
  virtual ~IFile();
  virtual void Close(int unknown);          // +0x10
  virtual void v18();
  virtual unsigned long Size();             // +0x20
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

class C_ZipArchive {
public:
  IFile *OpenFile(const std::string &name, int mode, const char *password);   // 0xcb14dc
  void Close();                             // 0xcb147c, the object isn't deleted
};

class CBaseFileIO {
public:
  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, int mode);  // 0xb6ce90
  C_ZipArchive *OpenArchive(const std::string &path, int unknown, int mode);  // 0xb6cd00
  bool Exists(const std::string &path, const CFilePolicy &policy) const;      // 0xb6d5fc
  bool FileDelete(const std::string &path, const CFilePolicy &policy);        // 0xb6d8c8
  bool FileRename(const std::string &from, const std::string &to, const CFilePolicy &policy);  // 0xb6dd7c
  std::string FullPath(int userKind, const std::string &path) const;          // 0xb6c918
  char pad0[0x20];
  CFilePolicy policy;                       // +0x20
  char pad21[0x37];
  CFilePolicy userPolicy;                   // +0x58
  char pad59[0x37];
  CFilePolicy otherUserPolicy;              // +0x90
};
