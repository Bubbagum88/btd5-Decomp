// The message queue between two phones: a facade over the old and the new connection code. Class names and the signatures in
// the asserts are in the binary, other names are ours.
#pragma once
#define LEGACY_QUEUE_H
#include <deque>
#include <memory>
#include <string>
#include "legacy_connection.h"

enum eReachability { kUnknown, kWiFi, kCellular };

typedef unsigned short tPortNumber;
bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920
#define CHECK(condition, message, line) ((condition) || _NKAssert(0, message, SOURCE, __PRETTY_FUNCTION__, line))

class CLegacyNetworkQueueImpl : public CLegacyNetConnectionManager::IConnectionDelegate {
public:
  // Told about each message that went out.
  class ISentListener {
  public:
    virtual void MessageSent(tConnectionHandle handle, const CNetworkMessage &message) = 0;
  };
  CLegacyNetworkQueueImpl(const float receiveTimeout, const float pingInterval, const tPortNumber port, const bool watchReachability);
  virtual ~CLegacyNetworkQueueImpl();
  virtual void ConnectionStateChanged(tConnectionHandle handle, CLegacyNetConnectionManager::eConnectionStatus status);
  virtual void OnMessage(tConnectionHandle handle, CNetworkMessage &message);

  void Disconnect(int reason);
  void ClearReceived();
  void ClearSending();
  bool IsConnected() const;
  SNetworkHost GetHost() const;
  void Send(const CNetworkMessage &message);
  void Update(int s, const float &dt);
  void SetReachability(eReachability now);
  bool PopLatency(double &seconds);
  bool Receive(CNetworkMessage &message);
  void CopyMessages(const CLegacyNetworkQueueImpl &other);
  void AddLatency(double seconds) {
    latencies.push_back(seconds);
    if (latencies.size() > 10) latencies.pop_front();
  }

  CMessageList received, sending;                   // +0x30, +0x60
  tConnectionHandle handle;                         // +0x90
  int status;                                       // +0x98
  SNetworkHost host;                                // +0xa0
  std::string closeReason;                          // +0xd8
  int reachability;                                 // +0xf0
  ISentListener *listener;                          // +0xf8
  float receiveTimeout, pingInterval;               // +0x100, s
  int pausedState;                                  // +0x108
  float receiveTimer, pingTimer;                    // +0x10c
  std::deque<double> latencies;                     // +0x118, the last ten
  tPortNumber port;                                 // +0x148
  bool watchReachability;                           // +0x14a
};

class CTransitionalNetworkQueueImpl {
public:
  CTransitionalNetworkQueueImpl(std::shared_ptr<class CConnectionManager> manager, const float receiveTimeout, const float pingInterval,
                                const tPortNumber port, const bool watchReachability);  // 0x860344
  void Disconnect(int reason, bool now);            // 0x8605a8
  bool IsConnected() const;                         // 0x860f70
  SNetworkHost GetHost() const;                     // 0x860f80
  void Send(const CNetworkMessage &message);        // 0x860fd8
  void Update(int s, const float &dt);              // 0x860fe0
  void SetReachability(eReachability now);          // 0x861204
  bool Receive(CNetworkMessage &message);           // 0x86128c
  bool PopLatency(double &seconds);                 // 0x86138c

  char unknown[0x200];
};

struct SImpl;                                       // in LegacyNetworkQueue.cpp

class CLegacyNetworkQueue {
public:
  CLegacyNetworkQueue(std::shared_ptr<class CConnectionManager> manager, const float receiveTimeout, const float pingInterval,
                      const tPortNumber port, const bool watchReachability, const bool useTransitional);
  bool IsConnected() const;
  void Disconnect(int reason);
  SNetworkHost GetHost() const;
  void Send(const CNetworkMessage &message);
  void Update(int s, const float &dt);
  void SetReachability(eReachability now);
  bool Receive(CNetworkMessage &message);
  bool PopLatency(double &seconds);
  CLegacyNetConnectionManager::IConnectionDelegate *GetLegacyConnectionDelegate();

  std::string unknown0;
  int unknown18;
  std::string unknown20;
  bool unknown38;
  SImpl *impl;                                      // +0x40
};
