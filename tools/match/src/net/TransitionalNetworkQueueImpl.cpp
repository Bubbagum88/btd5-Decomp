// The message queue of the game on top of the newer connection code. A connection that drops keeps its queues and its session.
// MATCH 0x860208 _GLOBAL__sub_I_TransitionalNetworkQueueImpl.cpp
// MATCH 0x860344 _ZN29CTransitionalNetworkQueueImplC2ENSt6__ndk110shared_ptrI18CConnectionManagerEEfftb
// MATCH 0x86041c _ZN29CTransitionalNetworkQueueImplD2Ev
// MATCH 0x8605a8 _ZN29CTransitionalNetworkQueueImpl10DisconnectEii
// MATCH 0x860638 _ZN29CTransitionalNetworkQueueImplD0Ev
// MATCH 0x860650 _ZN29CTransitionalNetworkQueueImpl13ClearReceivedEv
// MATCH 0x8607d4 _ZN29CTransitionalNetworkQueueImpl12ClearSendingEv
// MATCH 0x860958 _ZN29CTransitionalNetworkQueueImpl18ConnectionAcceptedEm
// MATCH 0x860988 _ZN29CTransitionalNetworkQueueImpl21ConnectionReconnectedEmRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x86099c _ZN29CTransitionalNetworkQueueImpl16ConnectionOpenedEm
// MATCH 0x860a24 _ZN29CTransitionalNetworkQueueImpl16ConnectionFailedEm
// MATCH 0x860a88 _ZN29CTransitionalNetworkQueueImpl16ConnectionClosedEm
// MATCH 0x860aec _ZN29CTransitionalNetworkQueueImpl15MessageReceivedEmRK15CNetworkMessage
// MATCH 0x860f70 _ZNK29CTransitionalNetworkQueueImpl11IsConnectedEv
// MATCH 0x860f80 _ZNK29CTransitionalNetworkQueueImpl7GetHostEv
// MATCH 0x860fd8 _ZN29CTransitionalNetworkQueueImpl4SendERK15CNetworkMessage
// MATCH 0x860fe0 _ZN29CTransitionalNetworkQueueImpl6UpdateEiRKf
// MATCH 0x861204 _ZN29CTransitionalNetworkQueueImpl15SetReachabilityE13eReachability
// MATCH 0x86128c _ZN29CTransitionalNetworkQueueImpl7ReceiveER15CNetworkMessage
// MATCH 0x86138c _ZN29CTransitionalNetworkQueueImpl10PopLatencyERd
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <cstring>
#include <ctime>
#include <sstream>
#include "transitional_queue.h"
#include "connection_manager.h"
#include "legacy_messages.h"

#define SOURCE "Networking/Legacy/Multiplayer/Impl/TransitionalNetworkQueueImpl.cpp"

double GetTime();                                   // 0x77c5a0
std::string GetReasonText(CConnectionStats::eReason reason);  // 0x861678

static std::string GetDateText() {
  std::stringstream text;
  {
    time_t now;
    char buffer[80];
    time(&now);
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %I:%M:%S", localtime(&now));
    text << std::string(buffer);
  }
  return text.str();
}

CTransitionalNetworkQueueImpl::CTransitionalNetworkQueueImpl(std::shared_ptr<CConnectionManager> m, const float r, const float p,
                                                             const tPortNumber n, const bool w)
    : unknown100(0), handle(0), status(kNotConnected), reachability(kUnknown), manager(m), receiveTimeout(r), pingInterval(p),
      reconnected(false), pausedState(0), receiveTimer(0), pingTimer(0), latency(0), port(n), watchReachability(w) {
  host.port = 0;
}
CTransitionalNetworkQueueImpl::~CTransitionalNetworkQueueImpl() { Disconnect(0, 0); }
void CTransitionalNetworkQueueImpl::Disconnect(int end, int reason) {
  status = kDisconnected;
  receiveTimer = 0;
  if (end) {
    manager->Disconnect(handle, false);
  } else {
    ClearReceived();
    ClearSending();
    manager->SetCloseReason(handle, (CConnectionStats::eReason)reason);
    if (!session.empty()) manager->Disconnect(session);
  }
}
void CTransitionalNetworkQueueImpl::ClearReceived() {
  while (!received.empty()) {
    CNetworkMessage message = received.front();
    received.pop_front();
  }
}
void CTransitionalNetworkQueueImpl::ClearSending() {
  while (!sending.empty()) {
    CNetworkMessage message = sending.front();
    sending.pop_front();
  }
}
void CTransitionalNetworkQueueImpl::ConnectionAccepted(tConnectionHandle h) {
  handle = h;
  status = kConnected;
  manager->GetHost(host, h);
  receiveTimer = 0;
  pingTimer = 0;
}
void CTransitionalNetworkQueueImpl::ConnectionReconnected(tConnectionHandle h, const std::string &session) {
  reconnected = true;
  ConnectionOpened(h);
}
void CTransitionalNetworkQueueImpl::ConnectionOpened(tConnectionHandle h) {
  if (handle == h) {
    status = kConnected;
  } else if (status == kConnected) {
    Disconnect(1, 0);
    handle = h;
    status = kConnected;
  }
  manager->GetHost(host, handle);
  receiveTimer = 0;
  pingTimer = reconnected ? 6 : 0;
}
void CTransitionalNetworkQueueImpl::ConnectionFailed(tConnectionHandle h) {
  if (handle == h) status = kConnectionFailed;
  closeReason = GetReasonText(manager->GetCloseReason(h));
}
void CTransitionalNetworkQueueImpl::ConnectionClosed(tConnectionHandle h) {
  if (handle == h) status = kDisconnected;
  closeReason = GetReasonText(manager->GetCloseReason(h));
}
bool CTransitionalNetworkQueueImpl::MessageReceived(tConnectionHandle h, const CNetworkMessage &message) {
  if (handle == h) {
    receiveTimer = 0;
    std::string date = GetDateText();
    LegacyNet::CLatencyTestMessage ping(0, 0, 0, 0);
    if (ping.Decode(message)) {
      if (!reconnected) {
        unsigned long sent = ping.time;
        unsigned long now = (unsigned long)(GetTime() * 1000.0);
        unsigned long time = now - sent;
        latency = time;
        AddLatency(time / 1000.0);
      }
    } else {
      received.push_back(message);
    }
  } else {
    _NKAssert(0, std::string("Received message from an unexpected connection handle").c_str(), SOURCE, __PRETTY_FUNCTION__, 0xfc);
  }
  return true;
}
bool CTransitionalNetworkQueueImpl::IsConnected() const { return status == kConnected; }
SNetworkHost CTransitionalNetworkQueueImpl::GetHost() const { return host; }
void CTransitionalNetworkQueueImpl::Send(const CNetworkMessage &message) { sending.push_back(message); }
void CTransitionalNetworkQueueImpl::Update(int s, const float &dt) {
  if (pausedState == s) return;
  pausedState = s;
  while (!sending.empty() && IsConnected()) {
    if (SendMessage(handle, sending.front())) sending.pop_front();
  }
  if (IsConnected()) {
    if (pingTimer >= 0) {
      pingTimer -= dt;
    } else {
      reconnected = false;
      pingTimer = pingInterval;
      LegacyNet::CLatencyTestMessage ping((unsigned long)(GetTime() * 1000.0), 0, 0, latency);
      Send(ping);
    }
    if (receiveTimer < receiveTimeout) {
      receiveTimer += fminf(dt, 0.05f);
    } else {
      manager->Log(handle, "Receive timer expired (local dead-man switch) - disconnecting network queue");
      Disconnect(1, 0);
      receiveTimer = 0;
    }
  }
}
void CTransitionalNetworkQueueImpl::SetReachability(eReachability now) {
  if (status == kConnected && reachability != now && watchReachability) {
    if (now == kCellular && reachability == kWiFi) {
      Disconnect(1, 0);
    } else if (reachability == kCellular && now == kWiFi) {
      Disconnect(1, 0);
    } else if (now == kUnknown) {
      Disconnect(1, 0);
    }
    reachability = now;
  }
}
bool CTransitionalNetworkQueueImpl::Receive(CNetworkMessage &message) {
  if (status != kConnected || received.empty()) return false;
  message = received.front();
  received.pop_front();
  return true;
}
bool CTransitionalNetworkQueueImpl::PopLatency(double &seconds) {
  bool any = !latencies.empty();
  if (any) {
    seconds = latencies.front();
    latencies.pop_front();
  }
  return any;
}
