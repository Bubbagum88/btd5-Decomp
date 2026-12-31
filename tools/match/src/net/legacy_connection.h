// The connections of a co-op game (Networking/Legacy). Class names are in the binary, member and method names mostly ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/thread/mutex.hpp>
#include <deque>
#include "connection_delegate.h"
#include "network_message.h"

// The messages waiting to go out or to be read. The code shows a class around the deque, its name is ours.
class CMessageList {
public:
  bool empty() const { return messages.empty(); }
  CNetworkMessage &front() { return messages.front(); }
  void pop_front() { messages.pop_front(); }
  void push_back(const CNetworkMessage &message) { messages.push_back(message); }

  std::deque<CNetworkMessage> messages;
};

struct SNetworkHost {
  SNetworkHost() : port(0) {}
  SNetworkHost(std::string h, unsigned short p, std::string s = "") : host(h), service(s), port(p) {}
  std::string host, service;                        // +0x0
  unsigned short port;                              // +0x30
};

class CNetMgrImpl;                                    // net_manager_impl.h
class CLegacyNetConnectionManager {
public:
  enum eConnectionStatus { kNotConnected, kConnecting, kConnected, kConnectionFailed, kDisconnected };
  enum eConnectionType { kOutgoing, kIncoming, kInvalidType };
  class IConnectionDelegate {
  public:
    inline IConnectionDelegate() {}
    virtual ~IConnectionDelegate();                 // 0x7be340
    virtual void ConnectionAccepted(tConnectionHandle handle, eConnectionStatus status, int port) {}  // 0x7bb0a8
    virtual void ConnectionStateChanged(tConnectionHandle handle, eConnectionStatus status) = 0;
    virtual void OnMessage(tConnectionHandle handle, CNetworkMessage &message) = 0;
    void ConnectionStateChanged_(tConnectionHandle handle, eConnectionStatus status);  // 0x7be434

    boost::mutex mutex;                             // +0x8
  };
  CLegacyNetConnectionManager();                    // 0x7bde40
  ~CLegacyNetConnectionManager();                   // 0x7be038
  void Update(const float &dt);                     // 0x7be098
  tConnectionHandle Connect(int protocol, SNetworkHost host, IConnectionDelegate *delegate);  // 0x7be0a0
  void SetConnectionDelegate(tConnectionHandle handle, IConnectionDelegate *delegate);  // 0x7be184
  bool Send(IConnectionDelegate *delegate, tConnectionHandle handle, CNetworkMessage message);  // 0x7be18c
  void Disconnect(tConnectionHandle handle);        // 0x7be194
  SNetworkHost GetHost(tConnectionHandle handle);   // 0x7be19c
  void GetCloseReason(std::string &reason, tConnectionHandle handle);  // 0x7be1a4
  static bool IsAddress(const std::string &host);   // 0x7be1ac, an IPv4 address instead of a name
  static void Log(tConnectionHandle handle, const char *format, ...);  // 0x7be1b0
  boost::shared_ptr<CNetMgrImpl> GetImpl() { return impl; }

  boost::shared_ptr<CNetMgrImpl> impl;              // +0x0
};
extern CLegacyNetConnectionManager *gLegacyConnections;  // 0xbe88d8
extern bool gUseLegacyConnections;  // 0xbe87a1
