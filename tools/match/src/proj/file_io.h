// Files of the game. The class names and OpenFile are in the binary, the other names are ours.
#pragma once
#include <string>

class IFile {
public:
  virtual ~IFile();
  virtual void unknown2();
  virtual const std::string &GetPath() const;   // +0x18
  virtual void unknown4();
  virtual void unknown5();
  virtual void unknown6();
  virtual bool Read(std::string &text);         // +0x38
};

class CFilePolicy {
  char unknown0[8];
};

enum eFileOpenMode { OPEN_READ = 1 };

class CBaseFileIO {
public:
  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, eFileOpenMode mode);  // 0x75934c
  bool FileExists(const std::string &path, const CFilePolicy &policy);                      // 0x7598e8

  char unknown0[0x20];
  CFilePolicy assets;    // +0x20
};
