// Saves in a cloud. This is the base, that has no cloud; the ones of the stores are derived from it. The class name and
// CBaseFileIO are in the binary, the other names are ours.
// MATCH 0x7605ec _GLOBAL__sub_I_CloudSaveSystem.cpp
// MATCH 0x76074c _ZN16CCloudSaveSystemC2EP11CBaseFileIO
// MATCH 0x7607c4 _ZN16CCloudSaveSystemD2Ev
// MATCH 0x7607e4 _ZN16CCloudSaveSystemD0Ev
// MATCH 0x760814 _ZN16CCloudSaveSystem5StartERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEPv
// MATCH 0x760868 _ZN16CCloudSaveSystem6UpdateEf
// MATCH 0x760894 _ZN16CCloudSaveSystem10UploadFileERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7609dc _ZN16CCloudSaveSystem9WriteFileEPhj
// MATCH 0x760a90 _ZN16CCloudSaveSystem11GetFileNameEv
// MATCH 0x760a9c _ZN16CCloudSaveSystem6SignInEPv
// MATCH 0x760aa4 _ZN16CCloudSaveSystem11IsAvailableEv
// MATCH 0x760aac _ZN16CCloudSaveSystem11SynchroniseEv
// MATCH 0x760ab0 _ZN16CCloudSaveSystem6UploadEPhj
// MATCH 0x760ab8 _ZN16CCloudSaveSystem8DownloadEv
// MATCH 0x760ac0 _ZN16CCloudSaveSystem7ResolveEv
// MATCH 0x760ac4 _ZN16CCloudSaveSystem10GetVersionEv
// MATCH 0x4c34c8 _ZN12StringHelper6FormatIjjEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_T_T0_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../loaders/string_helper.h"
#include "../loaders/json_file.h"

class CCloudSaveSystem {
public:
  CCloudSaveSystem(CBaseFileIO *files);
  virtual ~CCloudSaveSystem();
  virtual std::string GetFileName();
  virtual bool SignIn(void *user);
  virtual bool IsAvailable();
  virtual void Synchronise();
  virtual bool Upload(byte *data, unsigned bytes);
  virtual bool Download();
  virtual void Resolve();

  void Start(const std::string &file, void *user);
  void Update(float dt);
  void UploadFile(const std::string &file);
  bool WriteFile(byte *data, unsigned bytes);
  std::string GetVersion();

private:
  bool isSignedIn, isReady, unknowna;              // +0x8
  float wait;                                      // +0xc, seconds
  std::string fileName;                            // +0x10
  int unknown28;
  unsigned versionHigh, versionLow;                // +0x2c
  void *unknown38;
  float interval;                                  // +0x40, seconds
  CBaseFileIO *files;                              // +0x48
};

CCloudSaveSystem::CCloudSaveSystem(CBaseFileIO *f)
    : isSignedIn(false), isReady(false), unknowna(false), wait(0), versionHigh(0), versionLow(0), unknown38(0), files(f) {
  fileName = "";
}

CCloudSaveSystem::~CCloudSaveSystem() {}

void CCloudSaveSystem::Start(const std::string &file, void *user) {
  if (isSignedIn) return;
  fileName = file;
  isSignedIn = SignIn(user);
}

void CCloudSaveSystem::Update(float dt) {
  wait -= dt;
  if (wait < 0) {
    wait = interval;
    Synchronise();
  }
}

// Sends a file to the cloud, and what was sent goes to the local copy of the cloud's file.
void CCloudSaveSystem::UploadFile(const std::string &name) {
  if (!isSignedIn) return;
  IFile *file = files->OpenFile(name, files->savePath, kRead);
  if (!file) return;
  uint64 size = file->GetSize();
  if (!size) return;
  byte *data = new byte[size];
  unsigned bytes = file->ReadBytes(data, file->GetSize());
  if (bytes) {
    Upload(data, bytes);
    delete file;
    std::string cloudName = GetFileName();
    IFile *copy = files->OpenFile(cloudName, files->savePath, kWrite);
    if (copy) {
      copy->WriteBytes(data, bytes, IFile::kNoSync);
      delete copy;
    }
  }
  delete[] data;
}

bool CCloudSaveSystem::WriteFile(byte *data, unsigned bytes) {
  std::string name = GetFileName();
  IFile *file = files->OpenFile(name, files->savePath, kWrite);
  if (file) {
    file->WriteBytes(data, bytes, IFile::kNoSync);
    delete file;
  }
  return file != 0;
}

std::string CCloudSaveSystem::GetFileName() { return fileName; }
bool CCloudSaveSystem::SignIn(void *user) { return false; }
bool CCloudSaveSystem::IsAvailable() { return true; }
void CCloudSaveSystem::Synchronise() {}
bool CCloudSaveSystem::Upload(byte *data, unsigned bytes) { return false; }
bool CCloudSaveSystem::Download() { return false; }
void CCloudSaveSystem::Resolve() {}

std::string CCloudSaveSystem::GetVersion() {
  if (!versionHigh && !versionLow) return "";
  return StringHelper::Format<unsigned, unsigned>("0x%x:0x%x", versionHigh, versionLow);
}
