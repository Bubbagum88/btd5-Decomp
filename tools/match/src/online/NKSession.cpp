// The player who is signed in to the online service. File name chosen, class name from its events.
// MATCH 0x8102a4 _ZN9NKSession3GetEv
// MATCH 0x810304 _ZN10SNKSessionC2Ev
// MATCH 0x810310 _ZN9NKSessionC2Ev
// MATCH 0x81035c _ZN9NKSession7DestroyEv
// MATCH 0x8103a0 _ZN9NKSession10GetSessionEv
// MATCH 0x8103ac _ZN9NKSession9GetUserIDEv
// MATCH 0x8103b8 _Z15IsSessionLoggedv
// MATCH 0x8103cc _ZN9NKSession8GetAppIDEv
// MATCH 0x8103d8 _ZN9NKSession8GetSkuIDEv
// MATCH 0x8103e4 _ZN9NKSession8GetStateEv
// MATCH 0x8103f0 _ZN9NKSession14GetEnvironmentEv
// MATCH 0x8103fc _ZN9NKSession4LoadERKiS1_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPviN5boost9function1IvbEE
// MATCH 0x8104ec _ZN9NKSession9GetSecretEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <stdlib.h>
#include "console_variable.h"
#include "nk_manager.h"

bool IsSessionLogged();  // 0x8103b8

// In the order of NKSession::GetState.
static const std::string kStateNames[] = {"NKSessionStateOpening",  "NKSessionStateOpen",            "NKSessionStateOpenNewUser", "NKSessionStateNoChange",
                                          "NKSessionStateSwitched", "NKSessionStateSwitchedNewUser", "NKSessionStateClosed",      "NKSessionStateClosedLoginFailed"};
static CConsoleVariable sessionLogging("link.session.logging", "Flag if we should allow LiNK session logging", "0");  // 0xbfbb90

NKSession *NKSession::instance = NULL;

// 0x8102a4
NKSession *NKSession::Get() { return NKManager::Get()->GetSettings(); }

// 0x810304
SNKSession::SNKSession() : expires(0) {}

// 0x810310
NKSession::NKSession() : impl(new NKSessionImpl(this)) { atexit(Destroy); }

NKSession::~NKSession() { delete impl; }

// 0x81035c
void NKSession::Destroy() {
  if (instance) {
    delete instance;
    instance = NULL;
  }
}

// 0x8103a0
const SNKSession &NKSession::GetSession() { return impl->session; }

// 0x8103ac
const std::string &NKSession::GetUserID() { return impl->user.id; }

// 0x8103b8
bool IsSessionLogged() { return sessionLogging.GetInt() != 0; }

// 0x8103cc
int NKSession::GetAppID() { return impl->appID; }

// 0x8103d8
int NKSession::GetSkuID() { return impl->skuID; }

// 0x8103e4
int NKSession::GetState() { return impl->state; }

// 0x8103f0
int NKSession::GetEnvironment() { return impl->environment; }

// 0x8103fc
void NKSession::Load(const int &appID, const int &skuID, const std::string &secret, void *unknown, int environment, LoadCallback callback) {
  impl->Load(appID, skuID, secret, unknown, environment, callback);
}

// 0x8104ec
const std::string &NKSession::GetSecret() { return impl->secret; }
