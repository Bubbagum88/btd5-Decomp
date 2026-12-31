// The message queue of the game on top of the newer connection code. Same job and same layout as CLegacyNetworkQueueImpl. The names of the
// class and of MessageReceived are in the binary.
#pragma once
#include "legacy_queue.h"
#include "connection_delegate.h"

class CTransitionalNetworkQueueImpl : public IConnectionDelegate {
public:
  enum eStatus { kNotConnected, kConnecting, kConnected, kConnectionFailed, kDisconnected };

  CTransitionalNetworkQueueImpl(std::shared_ptr<CConnectionManager> manager, const float receiveTimeout, const float pingInterval,
                                const tPortNumber port, const bool watchReachability);  // 0x860344
  virtual ~CTransitionalNetworkQueueImpl();         // 0x86041c
  virtual void ConnectionOpened(tConnectionHandle handle);
  virtual void ConnectionAccepted(tConnectionHandle handle);
  virtual void ConnectionReconnected(tConnectionHandle handle, const std::string &session);
  virtual void ConnectionFailed(tConnectionHandle handle);
  virtual void ConnectionClosed(tConnectionHandle handle);
  virtual bool MessageReceived(tConnectionHandle handle, const CNetworkMessage &message);

  // Keeps the session unless `end` is 0.
  void Disconnect(int end, int reason);             // 0x8605a8
  void ClearReceived();                             // 0x860650
  void ClearSending();                              // 0x8607d4
  bool IsConnected() const;                         // 0x860f70
  SNetworkHost GetHost() const;                     // 0x860f80
  void Send(const CNetworkMessage &message);        // 0x860fd8
  void Update(int s, const float &dt);              // 0x860fe0
  void SetReachability(eReachability now);          // 0x861204
  bool Receive(CNetworkMessage &message);           // 0x86128c
  bool PopLatency(double &seconds);                 // 0x86138c
  void AddLatency(double seconds) {
    latencies.push_back(seconds);
    if (latencies.size() > 10) latencies.pop_front();
  }

private:
  CMessageList received, sending;                   // +0xa0, +0xd0
  int unknown100;                                   // +0x100
  std::string unknown108;                           // +0x108
  tConnectionHandle handle;                         // +0x120
  int status;                                       // +0x128
  SNetworkHost host;                                // +0x130
  std::string closeReason;                          // +0x168
  int reachability;                                 // +0x180
  std::shared_ptr<CConnectionManager> manager;      // +0x188
  float receiveTimeout, pingInterval;               // +0x198, s
  bool reconnected;                                 // +0x1a0, until the next ping goes out
  int pausedState;                                  // +0x1a4
  float receiveTimer, pingTimer;                    // +0x1a8
  std::deque<double> latencies;                     // +0x1b0, the last ten
  int latency;                                      // +0x1e0, ms, goes out with the next ping
  tPortNumber port;                                 // +0x1e4
  bool watchReachability;                           // +0x1e6
  std::string session;                              // +0x1e8
};
