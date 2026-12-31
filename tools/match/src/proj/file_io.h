// Files of the game. The class names, SFileIOResult, eFileOpenMode, eWriteSyncBehaviour and the functions of
// CFile whose names are in an error text (Open, Close, SyncToDisk, ReadString, ReadBytes, ReadBytes_Internal,
// WriteString, WriteBytes) are in the binary, the other names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <stdint.h>
#include <string>

enum eFileIOError {
  FILE_IO_OK = 0,
  FILE_IO_FAILED = 1,
  FILE_IO_UNUSABLE = 3,
  FILE_IO_ERROR = 5,
  FILE_IO_PARTIAL = 6,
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

class CFilePolicy {
  char unknown0[8];
};

enum eFileOpenMode { OPEN_READ = 1, OPEN_WRITE = 2, OPEN_APPEND = 4 };

struct CFilePlatformData;

class CBaseFileIO {
public:
  class CFile : public IFile {
  public:
    explicit CFile(CBaseFileIO *io);                                                                           // 0x77d670
    virtual ~CFile();                                                                                          // 0x77d8cc
    bool Open(const std::string &path, eFileOpenMode mode, std::string &problem);                              // 0x77d998
    virtual void Close(eWriteSyncBehaviour sync);                                                              // 0x77ddf8
    virtual const std::string &GetPath() const { return path; }                                                // 0x77f614
    virtual uint64_t GetSize() const;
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
    void UpdateSize();                                                                                         // 0x77dd98
    void SyncToDisk();                                                                                         // 0x77df3c
    bool CheckUsable(std::string &problem, eFileOpenMode mode) const;                                          // 0x77e134
    SFileIOResult ReadBytes_Internal(uint8_t *const buffer, const size_t length);                              // 0x77e698

    CBaseFileIO *io;                              // +0x8
    std::string path;                             // +0x10
    uint64_t size;                                // +0x28
    uint64_t position;                            // +0x30
    eFileOpenMode mode;                           // +0x38
    boost::shared_ptr<CFilePlatformData> platform;  // +0x40
  };

  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, eFileOpenMode mode);  // 0x75934c
  bool FileExists(const std::string &path, const CFilePolicy &policy);                      // 0x7598e8

  char unknown0[0x20];
  CFilePolicy assets;    // +0x20
};
