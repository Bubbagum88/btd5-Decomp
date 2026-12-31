// Saves in a cloud. This is the base, that has no cloud; CLinkCloud is the one of Android. The class names and CBaseFileIO are in
// the binary, the other names are ours.
#pragma once
#include <string>

typedef unsigned char byte;
class CBaseFileIO;

class CCloudSaveSystem {
public:
  CCloudSaveSystem(CBaseFileIO *files);
  virtual ~CCloudSaveSystem();
  virtual std::string GetFileName();
  virtual bool SignIn(void *user);
  virtual bool IsAvailable();
  virtual void Synchronise();
  virtual bool Upload(byte *data, unsigned bytes);
  virtual bool IsBusy();
  virtual void Download();

  void Start(const std::string &file, void *user);
  void Update(float dt);
  void UploadFile(const std::string &file);
  bool WriteFile(byte *data, unsigned bytes);
  std::string GetErrorText();
  bool IsUsable() const { return isSignedIn && isReady; }

protected:
  bool isSignedIn, isReady, unknowna;              // +0x8, isReady = the player is known
  float wait;                                      // +0xc, seconds
  std::string fileName;                            // +0x10
  bool hasCloudFile;                               // +0x28, the local copy was written
  unsigned saveError, loadError;                   // +0x2c
  void *unknown38;
  float interval;                                  // +0x40, seconds
  CBaseFileIO *files;                              // +0x48
};
