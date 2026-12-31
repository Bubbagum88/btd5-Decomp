// The co-op message queue, a facade over two versions: Networking/Legacy/Multiplayer/LegacyNetworkQueue.cpp.
// MATCH 0x7caf9c _GLOBAL__sub_I_LegacyNetworkQueue.cpp
// MATCH 0x7cb0d8 _ZN19CLegacyNetworkQueueC2ENSt6__ndk110shared_ptrI18CConnectionManagerEEfftbb
// MATCH 0x7cb290 _ZNK19CLegacyNetworkQueue11IsConnectedEv
// MATCH 0x7cb2ac _ZN19CLegacyNetworkQueue10DisconnectEi
// MATCH 0x7cb2cc _ZNK19CLegacyNetworkQueue7GetHostEv
// MATCH 0x7cb2e8 _ZN19CLegacyNetworkQueue4SendERK15CNetworkMessage
// MATCH 0x7cb304 _ZN19CLegacyNetworkQueue6UpdateEiRKf
// MATCH 0x7cb320 _ZN19CLegacyNetworkQueue15SetReachabilityE13eReachability
// MATCH 0x7cb33c _ZN19CLegacyNetworkQueue7ReceiveER15CNetworkMessage
// MATCH 0x7cb358 _ZN19CLegacyNetworkQueue10PopLatencyERd
// MATCH 0x7cb374 _ZN19CLegacyNetworkQueue27GetLegacyConnectionDelegateEv
// MATCH 0x750a04 _ZNSt6__ndk110shared_ptrI18CConnectionManagerED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <cstring>
#define SOURCE "Networking/Legacy/Multiplayer/LegacyNetworkQueue.cpp"
#include "legacy_queue.h"
#include "transitional_queue.h"

struct SImpl {
  SImpl(bool t) : legacy(0), transitional(0), useTransitional(t) {}
  CLegacyNetworkQueueImpl *GetLegacy() {
    if (!CHECK(!useTransitional, "GetLegacy() on transitional queue", 0x27)) return 0;
    return legacy;
  }
  CLegacyNetworkQueueImpl *legacy;                  // +0x0
  CTransitionalNetworkQueueImpl *transitional;
  bool useTransitional;                             // +0x10
};

CLegacyNetworkQueue::CLegacyNetworkQueue(std::shared_ptr<class CConnectionManager> manager, const float receiveTimeout,
                                         const float pingInterval, const tPortNumber port, const bool watchReachability,
                                         const bool useTransitional)
    : unknown18(0), unknown20(""), unknown38(false) {
  impl = new SImpl(useTransitional);
  SImpl *impl = this->impl;
  if (useTransitional) {
    if (CHECK(manager, "Please specify a connection manager when constructing transitional network queue", 0x44)) {
      impl->transitional = new CTransitionalNetworkQueueImpl(manager, receiveTimeout, pingInterval, port, watchReachability);
    }
  } else {
    impl->legacy = new CLegacyNetworkQueueImpl(receiveTimeout, pingInterval, port, watchReachability);
  }
}

bool CLegacyNetworkQueue::IsConnected() const {
  return impl->useTransitional ? impl->transitional->IsConnected() : impl->legacy->IsConnected();
}

void CLegacyNetworkQueue::Disconnect(int reason) {
  if (impl->useTransitional) {
    impl->transitional->Disconnect(reason, false);
  } else {
    impl->legacy->Disconnect(reason);
  }
}

SNetworkHost CLegacyNetworkQueue::GetHost() const {
  return impl->useTransitional ? impl->transitional->GetHost() : impl->legacy->GetHost();
}

void CLegacyNetworkQueue::Send(const CNetworkMessage &message) {
  if (impl->useTransitional) {
    impl->transitional->Send(message);
  } else {
    impl->legacy->Send(message);
  }
}

void CLegacyNetworkQueue::Update(int s, const float &dt) {
  if (impl->useTransitional) {
    impl->transitional->Update(s, dt);
  } else {
    impl->legacy->Update(s, dt);
  }
}

void CLegacyNetworkQueue::SetReachability(eReachability now) {
  if (impl->useTransitional) {
    impl->transitional->SetReachability(now);
  } else {
    impl->legacy->SetReachability(now);
  }
}

bool CLegacyNetworkQueue::Receive(CNetworkMessage &message) {
  return impl->useTransitional ? impl->transitional->Receive(message) : impl->legacy->Receive(message);
}

bool CLegacyNetworkQueue::PopLatency(double &seconds) {
  return impl->useTransitional ? impl->transitional->PopLatency(seconds) : impl->legacy->PopLatency(seconds);
}

CLegacyNetConnectionManager::IConnectionDelegate *CLegacyNetworkQueue::GetLegacyConnectionDelegate() {
  SImpl *impl = this->impl;
  if (!CHECK(!impl->useTransitional, "Can't access transitional net queue as a legacy delegate", 0x186)) return 0;
  return impl->GetLegacy();
}
