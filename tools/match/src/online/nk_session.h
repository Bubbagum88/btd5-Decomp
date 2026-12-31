// The player who is signed in to the online service. Class name from the events (NKSessionStateOpen ..).
#pragma once
#include <queue>
#include <map>
#include "nk_module.h"

class NKSession {
public:
  typedef boost::function1<void, bool> LoadCallback;
  static NKSession *Get();     // 0x8102a4
  NKSession();                 // 0x810310
  const SNKSession &GetSession();  // 0x8103a0
  const std::string &GetUserID();  // 0x8103ac
  int GetAppID();                  // 0x8103cc
  int GetSkuID();                  // 0x8103d8
  int GetState();                  // 0x8103e4, 1 = open
  int GetEnvironment();            // 0x8103f0
  const std::string &GetSecret();  // 0x8104ec
  void Load(const int &appID, const int &skuID, const std::string &secret, void *unknown, int environment, LoadCallback callback);  // 0x8103fc
  static void Destroy();           // 0x81035c
  ~NKSession();

private:
  static NKSession *instance;      // 0xbfb9f0
  class NKSessionImpl *impl;
};

// The player as the server knows them.
struct NKUser {
  NKUser() : unknown48(0), unknown80(0), unknown88(false), unknown90(0), unknownB0(0), unknownB8(0) {}
  std::string id;               // +0x0
  std::string unknown18;
  std::string unknown30;
  int64_t unknown48;
  std::string unknown50;
  std::string unknown68;
  int64_t unknown80;
  bool unknown88;
  int64_t unknown90;
  std::vector<std::string> unknown98;
  int64_t unknownB0;
  int64_t unknownB8;
};

class NKSessionImpl {
public:
  class IPart {  // unknown class with a destructor
  public:
    virtual ~IPart() {}
  };
  NKSessionImpl(NKSession *owner);  // 0x810a88
  ~NKSessionImpl();                 // 0x810ba8
  void Load(const int &appID, const int &skuID, const std::string &secret, void *unknown, int environment, NKSession::LoadCallback callback);  // 0x810e58

  IPart *unknown0;
  NKSession *owner;                 // +0x8
  bool ready, unknown11;            // +0x10
  bool unknown12, unknown13, unknown14, unknown15;
  int appID, skuID;                 // +0x18
  std::string secret;               // +0x20
  int environment;                  // +0x38
  NKSession::LoadCallback callback; // +0x40
  std::map<int, IPart *> parts;     // +0x60
  int state;                        // +0x78, 1 = open, 6 = closed
  SNKSession session;               // +0x80
  NKUser user;                      // +0xa0
  NKError error;                    // +0x160
  std::queue<boost::shared_ptr<IPart> > waiting;  // +0x1b8
  void *unknown1e8;
};
