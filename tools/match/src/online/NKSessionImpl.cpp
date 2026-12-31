// The state behind NKSession. File name chosen.
// MATCH 0x7fbb4c _ZN6NKUserD2Ev
// MATCH 0x81061c _GLOBAL__sub_I_NKSessionImpl.cpp
// MATCH 0x810a7c _Z16SetUnknownBfbc88Pv
// MATCH 0x810a88 _ZN13NKSessionImplC2EP9NKSession
// MATCH 0x810ba8 _ZN13NKSessionImplD2Ev
// MATCH 0x810e58 _ZN13NKSessionImpl4LoadERKiS1_RKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPviN5boost9function1IvbEE
// MATCH 0x810fa8 _ZN6NKUseraSEOS_
// MATCH 0x81114c _ZN5boost9function1IvbEaSERKS1_
// MATCH 0x811208 _ZNSt6__ndk112__deque_baseIN5boost10shared_ptrIN13NKSessionImpl5IPartEEENS_9allocatorIS5_EEE5clearEv
// MATCH 0x811364 _ZNSt6__ndk16__treeINS_12__value_typeIiPN13NKSessionImpl5IPartEEENS_19__map_value_compareIiS5_NS_4lessIiEELb1EEENS_9allocatorIS5_EEE7destroyEPNS_11__tree_nodeIS5_PvEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "nk_manager.h"

bool IsSessionLogged();  // 0x8103b8, only a log text was here
void *unknownBfbc88 = NULL;  // 0xbfbc88, never read

// 0x810a7c
void SetUnknownBfbc88(void *value) { unknownBfbc88 = value; }

// 0x810a88
NKSessionImpl::NKSessionImpl(NKSession *o)
    : unknown0(NULL), owner(o), ready(false), unknown12(false), unknown13(false), unknown14(false), unknown15(false), appID(-1), skuID(-1), environment(4), state(6), unknown1e8(NULL) {}

// 0x810ba8
NKSessionImpl::~NKSessionImpl() {
  while (!waiting.empty()) waiting.pop();
  for (std::map<int, IPart *>::iterator it = parts.begin(); it != parts.end(); ++it) delete it->second;
  parts.clear();
  if (unknown0) {
    delete unknown0;
    unknown0 = NULL;
  }
}

// 0x810e58
void NKSessionImpl::Load(const int &app, const int &version, const std::string &key, void *unknown, int where, NKSession::LoadCallback done) {
  state = 6;
  appID = app;
  skuID = version;
  secret = key;
  unknown1e8 = unknown;
  environment = where;
  session = SNKSession();
  user = NKUser();
  callback = done;
  if (app > 0 && version > 0 && key != "") {
    ready = true;
  } else {
    IsSessionLogged();
  }
}
