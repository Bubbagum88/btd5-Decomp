// The queue on the old connection code: what goes out, what came in, pings and the receive timeout.
// MATCH 0x7cb518 _GLOBAL__sub_I_LegacyNetworkQueueImpl.cpp
// MATCH 0x7cb654 _ZN23CLegacyNetworkQueueImplC2Efftb
// MATCH 0x7cb788 _ZN23CLegacyNetworkQueueImplD2Ev
// NEAR  0x7cb870 _ZN23CLegacyNetworkQueueImpl10DisconnectEi
// MATCH 0x7cb8b0 _ZNSt6__ndk112__deque_baseIdNS_9allocatorIdEEED2Ev
// MATCH 0x7cb96c _ZN23CLegacyNetworkQueueImplD0Ev
// MATCH 0x7cb984 _ZN23CLegacyNetworkQueueImpl13ClearReceivedEv
// MATCH 0x7cbb08 _ZN23CLegacyNetworkQueueImpl12ClearSendingEv
// MATCH 0x7cbc8c _ZN23CLegacyNetworkQueueImpl22ConnectionStateChangedEmN27CLegacyNetConnectionManager17eConnectionStatusE
// MATCH 0x7cbf84 _ZNK23CLegacyNetworkQueueImpl11IsConnectedEv
// MATCH 0x7cbf94 _ZNK23CLegacyNetworkQueueImpl7GetHostEv
// MATCH 0x7cbfec _ZN23CLegacyNetworkQueueImpl4SendERK15CNetworkMessage
// MATCH 0x7cbff4 _ZN23CLegacyNetworkQueueImpl6UpdateEiRKf
// MATCH 0x7cc3d4 _ZL11GetDateTextv
// MATCH 0x7cc654 _ZN23CLegacyNetworkQueueImpl15SetReachabilityE13eReachability
// MATCH 0x7cc724 _ZN23CLegacyNetworkQueueImpl10PopLatencyERd
// MATCH 0x7cc7b4 _ZN23CLegacyNetworkQueueImpl7ReceiveER15CNetworkMessage
// MATCH 0x7cc8b4 _ZN23CLegacyNetworkQueueImpl9OnMessageEmR15CNetworkMessage
// MATCH 0x7ccb74 _ZN9LegacyNet21CLatencyReportMessageD2Ev
// MATCH 0x7ccbc0 _ZN9LegacyNet21CLatencyReportMessageD0Ev
// MATCH 0x7ccc0c _ZN9LegacyNet21CLatencyReportMessage6DecodeERK15CNetworkMessage
// MATCH 0x7cce2c _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE6assignINS_16__deque_iteratorIS1_PKS1_RS7_PKS8_lLl64EEEEEvT_SD_PNS_9enable_ifIXsr33__is_cpp17_random_access_iteratorISD_EE5valueEvE4typeE
// MATCH 0x7cd124 _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE8__appendINS_16__deque_iteratorIS1_PKS1_RS7_PKS8_lLl64EEEEEvT_SD_PNS_9enable_ifIXsr27__is_cpp17_forward_iteratorISD_EE5valueEvE4typeE
// MATCH 0x7cd3bc _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE14__erase_to_endENS_16__deque_iteratorIS1_PKS1_RS6_PKS7_lLl64EEE
// MATCH 0x7cd58c _ZNSt6__ndk14copyIPK15CNetworkMessageS1_PS1_RS1_PS4_lLl64EEENS_16__deque_iteratorIT0_T1_T2_T3_T4_XT5_EEET_SE_SD_PNS_9enable_ifIXsr33__is_cpp17_random_access_iteratorISE_EE5valueEvE4typeE
// MATCH 0x7cd7bc _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE19__add_back_capacityEm
// MATCH 0x7ce1a4 _ZNSt6__ndk15dequeIdNS_9allocatorIdEEE19__add_back_capacityEv
// MATCH 0x7ce798 _ZNSt6__ndk114__split_bufferIPdNS_9allocatorIS1_EEE9push_backEOS1_
// MATCH 0x7ce944 _ZNSt6__ndk114__split_bufferIPdNS_9allocatorIS1_EEE10push_frontEOS1_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <cstring>
#include <ctime>
#include <sstream>
#include "legacy_queue.h"
#include "legacy_messages.h"

double GetTime();                                   // 0x77c5a0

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

CLegacyNetworkQueueImpl::CLegacyNetworkQueueImpl(const float r, const float p, const tPortNumber n, const bool w)
    : handle(0), reachability(kUnknown), listener(0), receiveTimeout(r), pingInterval(p),
      pausedState(0), receiveTimer(0), pingTimer(0), port(n), watchReachability(w) {
  host.port = 0;
  status = CLegacyNetConnectionManager::kNotConnected;
}

CLegacyNetworkQueueImpl::~CLegacyNetworkQueueImpl() { Disconnect(0); }

void CLegacyNetworkQueueImpl::Disconnect(int reason) {
  if (reason == 0) {
    ClearReceived();
    ClearSending();
    gLegacyConnections->Disconnect(handle);
    status = CLegacyNetConnectionManager::kNotConnected;
    receiveTimer = 0;
  }
}

void CLegacyNetworkQueueImpl::ClearReceived() {
  while (!received.empty()) {
    CNetworkMessage message = received.front();
    received.pop_front();
  }
}

void CLegacyNetworkQueueImpl::ClearSending() {
  while (!sending.empty()) {
    CNetworkMessage message = sending.front();
    sending.pop_front();
  }
}

void CLegacyNetworkQueueImpl::ConnectionStateChanged(tConnectionHandle h, CLegacyNetConnectionManager::eConnectionStatus now) {
  std::string before;
  switch (status) {
    case CLegacyNetConnectionManager::kNotConnected: before = "Not connected"; break;
    case CLegacyNetConnectionManager::kConnecting: before = "Connecting"; break;
    case CLegacyNetConnectionManager::kConnected: before = "Connected"; break;
    case CLegacyNetConnectionManager::kConnectionFailed: before = "Connection failed"; break;
    case CLegacyNetConnectionManager::kDisconnected: before = "Disconnected"; break;
  }
  std::string after;
  switch (now) {
    case CLegacyNetConnectionManager::kNotConnected: after = "Not connected"; break;
    case CLegacyNetConnectionManager::kConnecting: after = "Connecting"; break;
    case CLegacyNetConnectionManager::kConnected: after = "Connected"; break;
    case CLegacyNetConnectionManager::kConnectionFailed: after = "Connection failed"; break;
    case CLegacyNetConnectionManager::kDisconnected: after = "Disconnected"; break;
  }
  CLegacyNetConnectionManager::Log(handle, "Old status was '%s'", before.c_str());
  CLegacyNetConnectionManager::Log(h, "New status is '%s'", after.c_str());
  handle = h;
  status = now;
  CLegacyNetConnectionManager *connections = gLegacyConnections;
  if (now == CLegacyNetConnectionManager::kDisconnected) {
    connections->GetCloseReason(closeReason, h);
    receiveTimer = 0;
  } else if (now == CLegacyNetConnectionManager::kConnected) {
    host = connections->GetHost(h);
  }
}

bool CLegacyNetworkQueueImpl::IsConnected() const { return status == CLegacyNetConnectionManager::kConnected; }

SNetworkHost CLegacyNetworkQueueImpl::GetHost() const { return host; }

void CLegacyNetworkQueueImpl::Send(const CNetworkMessage &message) { sending.push_back(message); }

void CLegacyNetworkQueueImpl::Update(int s, const float &dt) {
  if (pausedState == s) return;
  CLegacyNetConnectionManager *connections = gLegacyConnections;
  while (!sending.empty() && IsConnected()) {
    if (connections->Send(this, handle, sending.front())) {
      if (listener) listener->MessageSent(handle, sending.front());
      sending.pop_front();
    }
  }
  if (status == CLegacyNetConnectionManager::kConnected) {
    if (pingTimer < pingInterval) {
      pingTimer += dt;
    } else {
      LegacyNet::CLatencyTestMessage ping((unsigned long)(GetTime() * 1000.0), 0, 0, 0);
      Send(ping);
      pingTimer = 0;
      std::string date = GetDateText();
    }
    if (receiveTimer < receiveTimeout) {
      receiveTimer += fminf(dt, 0.05f);
    } else {
      std::string date = GetDateText();
      CLegacyNetConnectionManager::Log(handle, "~~ Receive timer expired at %s (local dead-man switch) - disconnecting network queue",
                                       date.c_str());
      gLegacyConnections->Disconnect(handle);
      status = CLegacyNetConnectionManager::kNotConnected;
      receiveTimer = 0;
    }
  }
}

void CLegacyNetworkQueueImpl::SetReachability(eReachability now) {
  if (status == CLegacyNetConnectionManager::kConnected && reachability != now && watchReachability) {
    bool disconnect = true;
    if (now == kCellular && reachability == kWiFi) {
      CLegacyNetConnectionManager::Log(handle, "Disconnecting due to reachability change (WiFi/Ethernet became Cellular)");
    } else if (now == kWiFi && reachability == kCellular) {
      CLegacyNetConnectionManager::Log(handle, "Disconnecting due to reachability change (Cellular became WiFi/Ethernet)");
    } else if (now == kUnknown) {
      CLegacyNetConnectionManager::Log(handle, "Disconnecting due to reachability change (%s became Unknown)",
                                       reachability == kWiFi ? "WiFi/Ethernet" : "Cellular");
    } else {
      disconnect = false;
    }
    if (disconnect) {
      gLegacyConnections->Disconnect(handle);
      status = CLegacyNetConnectionManager::kNotConnected;
      receiveTimer = 0;
    }
    reachability = now;
  }
}

bool CLegacyNetworkQueueImpl::PopLatency(double &seconds) {
  bool any = !latencies.empty();
  if (any) {
    seconds = latencies.front();
    latencies.pop_front();
  }
  return any;
}

bool CLegacyNetworkQueueImpl::Receive(CNetworkMessage &message) {
  if (status != CLegacyNetConnectionManager::kConnected || received.empty()) return false;
  message = received.front();
  received.pop_front();
  return true;
}

void CLegacyNetworkQueueImpl::OnMessage(tConnectionHandle h, CNetworkMessage &message) {
  receiveTimer = 0;
  std::string date = GetDateText();
  LegacyNet::CLatencyTestMessage ping(0, 0, 0, 0);
  if (ping.Decode(message)) {
    unsigned long sent = ping.time;
    unsigned long now = (unsigned long)(GetTime() * 1000.0);
    unsigned long time = now - sent;
    CLegacyNetConnectionManager::Log(handle, "Ping: %u", time);
    AddLatency(time / 1000.0);
    LegacyNet::CLatencyReportMessage report(time);
    sending.push_back(report);
  } else {
    received.push_back(message);
    CLegacyNetConnectionManager::Log(h, "Reset receive timer");
  }
}

// Not in the game, but this file holds the code of a copied queue: the linker dropped the method that used it.
void CLegacyNetworkQueueImpl::CopyMessages(const CLegacyNetworkQueueImpl &other) { received = other.received; }
