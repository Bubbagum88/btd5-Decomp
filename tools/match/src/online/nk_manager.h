// The state of Ninja Kiwi's online service: the game's keys, the server's clock, the modules. SNKManagerBlackboard is in the binary.
#pragma once
#include <stdint.h>
#include <time.h>
#include <string>
#include "behaviour_tree.h"
#include "nk_cross_promo.h"
#include "nk_file_client.h"
#include "nk_modules.h"

// Checksums under the messages.
class NKSignature {
public:
  static const std::string MakeNonce(long startTime, long bootTime);  // 0x81999c
  static const std::string Sign(const std::string &session, const std::string &secret, const std::string &data, const std::string &nonce);        // 0x819c54
  static bool Verify(const std::string &session, const std::string &secret, const std::string &data, const std::string &signature);  // 0x819dc4
};
class NKSKUSettings {
public:
  typedef boost::function<void(bool)> LoadCallback;
  static NKSKUSettings *Get();     // 0x8102a4
  NKSKUSettings();                 // 0x810310
  const SNKSession &GetSession();  // 0x8103a0
  const std::string &GetUserID();  // 0x8103ac
  int GetAppID();                  // 0x8103cc
  int GetSkuID();                  // 0x8103d8
  int GetState();                  // 0x8103e4, 1 = the player is known
  int GetEnvironment();            // 0x8103f0
  const std::string &GetSecret();  // 0x8104ec
  void Load(const int &appID, const int &skuID, const std::string &secret, void *unknown, int environment, LoadCallback callback);  // 0x8103fc
private:
  class NKSKUSettingsImpl *impl;
};

// The modules, made when they are used first.
struct NKModules {
  NKModuleUtility *GetUtility() {
    if (utility == NULL) utility = new NKModuleUtility;
    return utility;
  }

  void *unknown0;
  NKModuleUtility *utility;  // +0x8
  void *unknown10[8];
  void *unknown50;
};

struct SNKManagerBlackboard : SNKErrorBlackboard {
  std::string cachedEtag;  // +0x60
  bool cached;             // +0x78
  std::string etag;        // +0x80
  std::string unknown98;
};

extern NKFileClient fileClient;  // 0xbf90e0

class NKManager {
public:
  NKManager();                       // 0x7f6700
  static NKManager *Get() {
    if (instance == NULL) instance = new NKManager();
    return instance;
  }
  void Init(const int &appID, const int &skuID, const std::string &secret, int environment, CFileSystem *files, CTextureManager *textures, void *unknown8,
            const std::string &platform, const NKSKUSettings::LoadCallback &callback);  // 0x7f6788
  NKSKUSettings *GetSettings();      // 0x7f69b4
  NKCrossPromo *GetCrossPromo();     // 0x7f6a10
  NKModules *GetModules();           // 0x7f6a18
  const std::string &GetSecret();    // 0x7f6a20
  int GetAppID();                    // 0x7f6a28
  int GetSkuID();                    // 0x7f6a30
  void SyncTime(bool again);         // 0x7f6a38
  int64_t GetLocalTime();            // 0x7f6bbc
  bool IsTimeSynced();               // 0x7f6ce8
  int64_t GetTime();                 // 0x7f6cf0
  time_t GetStartTime() { return startTime; }

  SNKManagerBlackboard *GetBlackboard() { return blackboard; }
  bool IsSigned(const std::string &data, const std::string &signature) { return NKSignature::Verify(GetSettings()->GetSession().token, GetSecret(), data, signature); }

private:
  void RequestTime();                                                     // 0x7f6a54
  void OnServerTime(const NKError *error, NKResponseUtilityTime answer);  // 0x7f6b30

  static NKManager *instance;        // 0xbf9e20
  static int unsyncedReads;          // 0xbf9e28

  CFileSystem *files;                // +0x0
  int appID;                         // +0x8
  int skuID;                         // +0xc
  std::string secret;                // +0x10
  bool live, unknown29[7];           // +0x28, environment is not 3
  bool ready;                        // +0x30
  int64_t serverTime;                // +0x38, milliseconds
  int64_t localTime;                 // +0x40, when serverTime came
  time_t startTime;                  // +0x48
  bool synced;                       // +0x50
  bool syncing;                      // +0x51
  int attempts;                      // +0x54
  NKSKUSettings *settings;           // +0x58
  NKCrossPromo *crossPromo;          // +0x60
  NKModules *modules;                // +0x68
  SNKManagerBlackboard *blackboard;  // +0x70
  std::string unknown78;
};
