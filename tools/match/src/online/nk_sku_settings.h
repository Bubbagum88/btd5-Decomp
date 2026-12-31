// Settings that the server sends for this version of the app. Class names, method names of the Impl class and file name are from the binary.
#pragma once
#include <vector>
#include "../bloon/event_manager.h"
#include "../net/timers.h"
#include "nk_file_client_impl.h"

struct NKSKUSettingsAvailableEvent : IEvent {};
struct NKSKUSettingsCacheAvailableEvent : IEvent {};
struct NKSKUSettingsUpdatedEvent : IEvent {};

// What the game's files get at the start.
struct SSystems {
  void *unknown0[5];
  CFileSystem *files;     // +0x28
  void *unknown30[18];
  CEventManager *events;  // +0xc0
};

typedef uint32_t uint32;
class NKSKUSettingsImpl {
public:
  typedef boost::function1<void, const NKError *> LoadCallback;
  NKSKUSettingsImpl();   // 0x80c6c8
  ~NKSKUSettingsImpl();  // 0x80c7fc
  json_spirit::mValue GetValue(const std::string &name, bool useCache) const;  // 0x80c924
  bool Load(const SSystems &systems, const int &appID, const int &skuID, const std::vector<std::string> &skus, const std::string &folder, LoadCallback callback);  // 0x80c9d4
  void Retry(uint32_t attempt);  // 0x80d298

  json_spirit::mObject settings;  // +0x0
  json_spirit::mObject cached;    // +0x18
  int appID, skuID;               // +0x30
  std::vector<std::string> skus;  // +0x38, names of this version, best first
  std::string sku;                // +0x50, the first of them that the server knows
  std::string branch;             // +0x68
  std::string file;               // +0x80
  std::string folder;             // +0x98
  std::string etag;               // +0xb0
  bool loaded, loading, again, failed;  // +0xc8
  uint32_t attempt;               // +0xcc
  CLocalTimer timer;              // +0xd0, since the last failure
  bool cacheLoaded;               // +0xf0
  int loads;                      // +0xf4

private:
  std::string GetFileName(int appID, int skuID, std::string branch);  // 0x80cbc0
  void LoadBuildMap(bool first, uint32_t attempt);                                   // 0x80cdb4
  void BuildMapDownloadCallback(const bool, const std::string &, const std::string &, const NKError *, const bool, const uint32_t);  // 0x80d2b0
  void LoadSettings(bool first, uint32_t attempt);                                   // 0x80d718
  void FileDownloadCallback(const bool, const std::string &, const std::string &, const NKError *, const bool, const uint32_t);  // 0x80dba8
  void ProcessCachedData(const std::string &, const std::string &);                  // 0x80e13c
  bool ReadSKUSettingsFile(boost::shared_ptr<IFile>, json_spirit::mObject &, std::string);  // 0x80e4b8
  void ProcessCachedBuildMap(const std::string &, const std::string &, bool, uint32);  // 0x80e988
  bool ReadSKUBuildMapFile(boost::shared_ptr<IFile>);                                // 0x80ec98
  std::string GetBranch(std::string name, json_spirit::mValue map);           // 0x80f354
  void Fail(uint32_t n) {
    attempt = n;
    failed = true;
    timer.Reset();
    again = false;
  }

  LoadCallback callback;  // +0xf8
  CFileSystem *files;     // +0x118
  CEventManager *events;  // +0x120
};

class NKSKUSettings {
public:
  static NKSKUSettings *Get();                      // 0x80b760
  NKSKUSettings() : impl(new NKSKUSettingsImpl) {}
  const json_spirit::mObject &GetAll();              // 0x80b76c
  json_spirit::mValue GetValue(const std::string &name, bool useCache);  // 0x80b774
  bool IsLoaded();                                   // 0x80b77c
  uint32_t GetFailedAttempt();                       // 0x80b788
  bool IsCacheLoaded();                              // 0x80b794
  bool IsLoading();                                  // 0x80b7a0
  bool Load(const SSystems &systems, const int &appID, const int &skuID, const std::vector<std::string> &skus, const std::string &folder,
            NKSKUSettingsImpl::LoadCallback callback);  // 0x80b7ac
  void Retry(uint32_t attempt);                      // 0x80b8a4

private:
  static NKSKUSettings instance;  // 0xbfb0d0
  boost::shared_ptr<NKSKUSettingsImpl> impl;
};
