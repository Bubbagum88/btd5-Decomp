// Files inside the game's archives. CBaseFileIO is in the binary, the other names are ours.
#pragma once
#include <string>

class CFile {
public:
  virtual ~CFile();
  virtual void Unknown2();
  virtual void Unknown3();
  virtual void Unknown4();
  virtual void Unknown5();
  virtual void Unknown6();
  virtual void Unknown7();
  virtual void Unknown8();
  virtual unsigned Read(void *to, unsigned bytes);  // +0x48
};
class CArchive {
public:
  CFile *Open(const std::string &name, const std::string &password);  // 0x884ec0
};
class CArchives {
public:
  static CArchives &Get();           // 0x88413c
  CArchive *Find(std::string name);  // 0x884aa8, the archive that has the file
};
