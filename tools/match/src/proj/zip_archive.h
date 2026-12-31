// Zip archives of the game. C_ZipArchive (with Init) and CUnzippedFile are named in the binary, the rest is ours.
#pragma once
#include "file_io.h"
#include "minizip.h"
#include <boost/thread/mutex.hpp>

// The functions minizip reads an archive with, and the archive they belong to.
struct SZipFunctions : zlib_filefunc_def {};

class C_ZipArchive {
public:
  C_ZipArchive();                                                                    // 0x884bc8
  ~C_ZipArchive();                                                                   // 0x884d0c
  bool Init(const std::string &path, const int32_t parts, const eFileOpenMode mode);  // 0x8843a8
  bool Contains(const std::string &name);                                            // 0x884e10
  IFile *Open(const std::string &name, std::string &problem);                        // 0x884ec0
  IFile *Open(const std::string &name, std::string &problem, const char *password);  // 0x884ecc
  const std::vector<std::string> &GetFiles(const std::string &folder) const;          // not in the binary
  const std::string &GetPath() const { return path; }
  int GetParts() const { return parts; }
  eFileOpenMode GetMode() const { return writer ? OPEN_WRITE : OPEN_READ; }
  bool IsOpen() const { return writer || reader; }

private:
  friend class CZipManager;
  void Close();

  std::string path;
  int parts;                                                // +0x18, files that the archive is split into, 0: one
  std::string unknown20;
  unzFile reader;                                           // +0x38
  zipFile writer;                                           // +0x40
  std::string current;                                      // +0x48, the last file found
  unz_file_pos currentPosition;                             // +0x60
  zlib_filefunc_def functions;                              // +0x70
  std::map<std::string, unz_file_pos> positions;            // +0xb0
  std::map<std::string, std::vector<std::string> > files;   // +0xc8, by folder
  std::map<std::string, std::vector<std::string> > folders;  // +0xe0
};

class CZipManager {
public:
  static CZipManager &Instance();                                               // 0x88413c
  C_ZipArchive *Find(const std::string &path);                                  // 0x8841f8
  C_ZipArchive *Open(const std::string &path, int parts, eFileOpenMode mode);   // 0x884228
  C_ZipArchive *FindFile(const std::string &name);                              // 0x884aa8

  std::map<std::string, C_ZipArchive *> archives;
  boost::mutex mutex;  // +0x18

private:
  static CZipManager *instance;
};

void SetZipFunctions(C_ZipArchive *archive, zlib_filefunc_def *functions);      // 0x8861b0

// SplitZip.cpp
voidpf split_zopen_file(voidpf opaque, const char *filename, int mode);         // 0x886574
uLong split_zread_file(voidpf opaque, voidpf stream, void *buf, uLong size);    // 0x8867e0
uLong split_zwrite_file(voidpf opaque, voidpf stream, const void *buf, uLong size);  // 0x886930
long split_ztell_file(voidpf opaque, voidpf stream);                            // 0x886938
long split_zseek_file(voidpf opaque, voidpf stream, uLong offset, int origin);  // 0x886a0c
int split_zclose_file(voidpf opaque, voidpf stream);                            // 0x886bc8
int split_zerror_file(voidpf opaque, voidpf stream);                            // 0x886c5c
