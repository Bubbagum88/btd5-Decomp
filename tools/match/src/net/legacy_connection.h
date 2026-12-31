// The connections of a co-op game (Networking/Legacy). Class names are in the binary, member and method names mostly ours.
#pragma once
#include <boost/thread/mutex.hpp>
#include <deque>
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

typedef unsigned long tConnectionHandle;

struct SNetworkHost {
  SNetworkHost() : port(0) {}
  SNetworkHost(std::string h, unsigned short p, std::string s = "") : host(h), service(s), port(p) {}
  std::string host, service;                        // +0x0
  unsigned short port;                              // +0x30
};

// The newer connection code. See gUseLegacyConnections.
class CConnectionManager;
class IConnectionDelegate {
public:
  IConnectionDelegate();                            // 0x76b054
  virtual ~IConnectionDelegate();                   // 0x76b0bc
  virtual void ConnectionOpened(tConnectionHandle handle) = 0;
  virtual void ConnectionAccepted(tConnectionHandle handle, tConnectionHandle listener) = 0;
  virtual void ConnectionReconnected(tConnectionHandle handle, const std::string &reason) = 0;
  virtual void ConnectionFailed(tConnectionHandle handle, const std::string &reason) = 0;
  virtual void ConnectionClosed(tConnectionHandle handle, const std::string &reason) = 0;
  virtual bool MessageReceived(tConnectionHandle handle, const CNetworkMessage &message) = 0;
  bool SendMessage(tConnectionHandle handle, const CNetworkMessage &message);  // 0x76b168

  char unknown[0x98];                               // +0x8
};

class CLegacyNetConnectionManager {
public:
  enum eConnectionStatus { kNotConnected, kConnecting, kConnected, kConnectionFailed, kDisconnected };
  class IConnectionDelegate {
  public:
    inline IConnectionDelegate() {}
    virtual ~IConnectionDelegate();                 // 0x7be340
    virtual void Update() {}                        // 0x7bb0a8
    virtual void ConnectionStateChanged(tConnectionHandle handle, eConnectionStatus status) = 0;
    virtual void OnMessage(tConnectionHandle handle, CNetworkMessage &message) = 0;

    boost::mutex mutex;                             // +0x8
  };
  tConnectionHandle Connect(int protocol, SNetworkHost host, IConnectionDelegate *delegate);  // 0x7be0a0
  bool Send(IConnectionDelegate *delegate, tConnectionHandle handle, CNetworkMessage message);  // 0x7be18c
  void Disconnect(tConnectionHandle handle);        // 0x7be194
  SNetworkHost GetHost(tConnectionHandle handle);   // 0x7be19c
  void GetCloseReason(std::string &reason, tConnectionHandle handle);  // 0x7be1a4
  static void Log(tConnectionHandle handle, const char *format, ...);  // 0x7be1b0
};
extern CLegacyNetConnectionManager *gLegacyConnections __attribute__((visibility("default")));  // 0xbe88d8
extern bool gUseLegacyConnections __attribute__((visibility("default")));  // 0xbe87a1
