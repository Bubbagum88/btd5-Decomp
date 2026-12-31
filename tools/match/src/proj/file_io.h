// Files of the game. The class names, SFileIOResult, eFileOpenMode, eWriteSyncBehaviour and the functions of
// CFile whose names are in an error text (Open, Close, SyncToDisk, ReadString, ReadBytes, ReadBytes_Internal,
// WriteString, WriteBytes) are in the binary, the other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <map>
#include <stdint.h>
#include <string>
#include <vector>

enum eFileIOError {
  FILE_IO_OK = 0,
  FILE_IO_FAILED = 1,
  FILE_IO_NOT_CREATED = 2,
  FILE_IO_UNUSABLE = 3,
  FILE_IO_ERROR = 5,
  FILE_IO_PARTIAL = 6,
  FILE_IO_NOT_RESIZED = 7,
  FILE_IO_NO_SOURCE = 9,
  FILE_IO_NOTHING_TO_WRITE = 10,
  FILE_IO_READ_ONLY = 12,
  FILE_IO_NO_BUFFER = 13,
  FILE_IO_EMPTY_BUFFER = 14
};

struct SFileIOResult {
  SFileIOResult() : error(FILE_IO_FAILED), transferred(0), attempted(0) {}
  eFileIOError error;
  uint64_t transferred;  // +0x8
  uint64_t attempted;    // +0x10
  std::string message;   // +0x18
};

class IFile {
public:
  enum eWriteSyncBehaviour { SYNC = 0, NO_SYNC = 1 };

  virtual ~IFile() {}
  virtual void Close(eWriteSyncBehaviour sync) = 0;
  virtual const std::string &GetPath() const = 0;                                                    // +0x18
  virtual uint64_t GetSize() const = 0;
  virtual void SetPosition(uint64_t position) = 0;
  virtual uint64_t GetPosition() const = 0;
  virtual bool ReadString(std::string &text) = 0;                                                    // +0x38
  virtual SFileIOResult ReadStringWithResult(std::string &text) = 0;
  virtual uint64_t ReadBytes(uint8_t *const buffer, const uint64_t length) = 0;
  virtual SFileIOResult ReadBytesWithResult(uint8_t *const buffer, const uint64_t length) = 0;
  virtual bool WriteString(const std::string &text, eWriteSyncBehaviour sync) = 0;
  virtual SFileIOResult WriteStringWithResult(const std::string &text, eWriteSyncBehaviour sync) = 0;
  virtual uint64_t WriteBytes(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync) = 0;
  virtual SFileIOResult WriteBytesWithResult(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync) = 0;
};

// The folders of the game. FOLDER_ASSETS are the files of the APK.
enum eFileFolder { FOLDER_DOCUMENTS = 0, FOLDER_CACHE = 1, FOLDER_ASSETS = 3, FOLDER_EXTERNAL = 5 };

// Where a file can be, in the order that they are tried: the last one added first.
class CFilePolicy {
public:
  enum eType { ARCHIVE = 0, FOLDER = 1, PATH = 2 };
  struct SPlace {
    SPlace(eType type, int folder, const std::string &path) : type(type), folder(folder), path(path) {}
    eType type;
    int folder;        // +0x4
    std::string path;  // +0x8, the archive or the path
  };

  CFilePolicy();                                                // 0x79bc54
  void AddFolder(eFileFolder folder);                           // 0x79bc88
  void AddPlace(eType type, const std::string &path);           // 0x79c108
  const std::vector<SPlace> &GetPlaces() const;                 // 0x79c298
  void SetName(const std::string &name);                        // 0x79c2a0
  const std::string &GetName() const { return name; }
  bool IsWritable() const { return isWritable; }

private:
  void UpdateWritable() {
    bool writable = true;
    for (unsigned i = 0; i < places.size() && writable; ++i) {
      if (places[i].type == ARCHIVE) writable = false;
      else if (places[i].type == FOLDER) writable = places[i].folder != FOLDER_ASSETS;
    }
    isWritable = writable;
  }

  std::string name;
  std::vector<SPlace> places;  // +0x18
  bool isWritable;             // +0x30
};

enum eFileOpenMode { OPEN_READ = 1, OPEN_WRITE = 2, OPEN_APPEND = 4 };

struct CFilePlatformData;
class C_ZipArchive;

class CBaseFileIO {
public:
  class CFile : public IFile {
  public:
    explicit CFile(void *unknown);                                                                           // 0x77d670
    virtual ~CFile();                                                                                          // 0x77d8cc
    bool Open(const std::string &path, eFileOpenMode mode, std::string &problem);                              // 0x77d998
    virtual void Close(eWriteSyncBehaviour sync);                                                              // 0x77ddf8
    virtual const std::string &GetPath() const { return path; }                                                // 0x77f614
    virtual uint64_t GetSize() const;                      // 0x75a718
    virtual void SetPosition(uint64_t p) { position = p; }                                                     // 0x77f61c
    virtual uint64_t GetPosition() const { return position; }                                                  // 0x77f624
    virtual bool ReadString(std::string &text);                                                                // 0x77e380
    virtual SFileIOResult ReadStringWithResult(std::string &text);                                             // 0x77e428
    virtual uint64_t ReadBytes(uint8_t *const buffer, const uint64_t length);                                  // 0x77ea28
    virtual SFileIOResult ReadBytesWithResult(uint8_t *const buffer, const uint64_t length);                   // 0x77eabc
    virtual bool WriteString(const std::string &text, eWriteSyncBehaviour sync);                               // 0x77ed70
    virtual SFileIOResult WriteStringWithResult(const std::string &text, eWriteSyncBehaviour sync);            // 0x77ee18
    virtual uint64_t WriteBytes(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync);         // 0x77ee40
    virtual SFileIOResult WriteBytesWithResult(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync);  // 0x77eed4

  private:
    void UpdateSize() const;                                                                                   // 0x77dd98
    void SyncToDisk();                                                                                         // 0x77df3c
    bool CheckUsable(std::string &problem, eFileOpenMode mode) const;                                          // 0x77e134
    SFileIOResult ReadBytes_Internal(uint8_t *const buffer, const size_t length);                              // 0x77e698

    void *unknown8;                                // +0x8
    std::string path;                             // +0x10
    mutable uint64_t size;                             // +0x28
    uint64_t position;                            // +0x30
    eFileOpenMode mode;                           // +0x38
    boost::shared_ptr<CFilePlatformData> platform;  // +0x40
  };

  CBaseFileIO();                                                                                  // 0x758b10
  virtual ~CBaseFileIO();                                                                         // 0x75a730
  virtual uint64_t GetFreeDiskSpace(const std::string &path) const = 0;
  virtual SFileIOResult CreateEmptyFile(const std::string &path, const CFilePolicy &policy, uint64_t size) = 0;
  virtual void CheckPath(const std::string &path) {}                                              // 0x75a714
  virtual void Rename(const std::string &from, const std::string &to);                            // 0x75a16c
  virtual bool ListFolder(const std::string &folder, const std::string &ending, std::vector<std::string> *files,
                          std::vector<std::string> *folders);                                     // 0x75a190
  virtual bool MakeFolder(const std::string &path) = 0;

  std::string GetPath(eFileFolder folder, const std::string &name) const;                         // 0x758e84
  std::string GetFolder(eFileFolder folder) const;                                                // 0x758f5c
  void SetFolder(eFileFolder folder, const std::string &path);                                    // 0x758fb0
  C_ZipArchive *OpenArchive(const std::string &path, int unknown, eFileOpenMode mode);             // 0x759228
  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, eFileOpenMode mode);        // 0x75934c
  IFile *OpenFromArchive(const std::string &path, const std::string &archive, std::string &problem);  // 0x75967c
  IFile *OpenPath(const std::string &path, eFileOpenMode mode, std::string &problem);             // 0x7597a4
  bool FileExists(const std::string &path, const CFilePolicy &policy);                            // 0x7598e8
  bool PathExists(const std::string &path);                                                       // 0x759a44
  bool FileDelete(const std::string &path, const CFilePolicy &policy);                            // 0x759ae0
  bool FileCopy(const std::string &from, const CFilePolicy &fromPolicy, const std::string &to, const CFilePolicy &toPolicy,
                IFile::eWriteSyncBehaviour sync);                                                 // 0x759c48
  bool FileMove(const std::string &from, const CFilePolicy &fromPolicy, const std::string &to, const CFilePolicy &toPolicy,
                IFile::eWriteSyncBehaviour sync);                                                 // 0x759f10
  bool FileRename(const std::string &from, const std::string &to, const CFilePolicy &policy);     // 0x759f58

private:
  CFile *NewFile() { return new CFile(0); }
  bool ArchiveContains(const std::string &archive, const std::string &path);

  std::map<eFileFolder, std::string> folders;     // +0x8

public:
  CFilePolicy assets;                             // +0x20
  CFilePolicy documents;                          // +0x58
  CFilePolicy cache;                              // +0x90
  CFilePolicy external;                           // +0xc8

private:
  std::map<std::string, CFilePolicy *> policies;  // +0x100
  std::string archivePassword;                    // +0x118
};
