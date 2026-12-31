// The save file in the cloud of the LiNK account. SaveCloudResponse, LoadCloudResponse and LinkIDSRequestCallback are in the
// binary, the other names are ours.
#pragma once
#include "../menu/cloud_save.h"
#include "nk_module.h"
#include "play_services.h"

struct IBasePointers;

class CLinkCloud : public CCloudSaveSystem, public CAchievementScoreDelegate {
public:
  CLinkCloud(CBaseFileIO *files);                  // 0x7cf814
  virtual ~CLinkCloud();                           // 0x7cf85c
  virtual bool SignIn(void *user);                 // 0x7cf94c, user = CGameSystemPointers
  virtual bool IsAvailable();                      // 0x7cfcbc
  virtual void Synchronise();                      // 0x7cfce8
  virtual bool Upload(byte *data, unsigned bytes);  // 0x7cfd14
  virtual bool IsBusy();                           // 0x7d01a0
  virtual void Download();                         // 0x7d08a4
  virtual void OnLogin();                          // 0x7d04b8
  virtual void OnLoginFailed(int error);           // 0x7d0848

private:
  void UpdatePlayer();                             // 0x7cf988
  void Load();                                     // 0x7cfb60
  void LoadCloudResponse(const NKError *error, NKResponseStorageLoad response);   // 0x7d01b8
  void SaveCloudResponse(const NKError *error, NKResponseStorageSave response);   // 0x7cffa8
  void LinkIDSRequestCallback(const struct NKError *error, const NKResponseUserLinkGoogleplayIds &response);  // 0x7d068c

  bool isDirty;                                    // +0x58, load again
  int unknown5c;
  bool isSaving;                                   // +0x60
  bool unknown61;
  bool isLoading;                                  // +0x62
  std::string identifier;                          // +0x68, name of the file in the cloud
  void *file;                                      // +0x80, the last one that was loaded
  int fileSize;                                    // +0x88
  IBasePointers *systems;                          // +0x90
};
