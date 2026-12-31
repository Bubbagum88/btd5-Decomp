// Files on Android.
#pragma once
#include "file_io.h"

class DroidFileIO : public CBaseFileIO {
public:
  DroidFileIO();
  virtual ~DroidFileIO() {}
  virtual uint64_t GetFreeDiskSpace(const std::string &path) const;
  virtual SFileIOResult CreateEmptyFile(const std::string &path, const CFilePolicy &policy, uint64_t size);
  virtual bool MakeFolder(const std::string &path);
};
