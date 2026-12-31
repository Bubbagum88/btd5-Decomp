// The game's side of the newer connection code. See gUseLegacyConnections. Class and SendMessage are named in the binary.
#pragma once
#include <memory>
#include <string>
#include <boost/thread/recursive_mutex.hpp>
#include "message_queue.h"

class CConnectionManager;

class IConnectionDelegate {
public:
  IConnectionDelegate();                            // 0x76b054
  virtual ~IConnectionDelegate();                   // 0x76b0bc
  virtual void ConnectionOpened(tConnectionHandle handle) = 0;
  virtual void ConnectionAccepted(tConnectionHandle handle) = 0;
  virtual void ConnectionReconnected(tConnectionHandle handle, const std::string &session) = 0;
  virtual void ConnectionFailed(tConnectionHandle handle) = 0;
  virtual void ConnectionClosed(tConnectionHandle handle) = 0;
  virtual bool MessageReceived(tConnectionHandle handle, const CNetworkMessage &message) = 0;
  bool SendMessage(tConnectionHandle handle, const CNetworkMessage &message);  // 0x76b168

  // Called by the connection manager.
  void AddQueues(tConnectionHandle handle);         // 0x76b560
  void RemoveQueues(tConnectionHandle handle);      // 0x76b5a8
  void SetManager(const std::shared_ptr<CConnectionManager> &manager);  // 0x76b5f0
  void AdoptQueues(tConnectionHandle oldHandle, tConnectionHandle newHandle);  // 0x76b680
  void TransferConnection(IConnectionDelegate *target, tConnectionHandle handle);  // 0x76b6c8
  void Accepted(tConnectionHandle handle);          // 0x76b724
  void Opened(tConnectionHandle handle);            // 0x76b764
  void Reconnected(tConnectionHandle handle, const std::string &session);  // 0x76b7a4
  void Failed(tConnectionHandle handle);            // 0x76b7f4
  void Closed(tConnectionHandle handle);            // 0x76b834
  bool Received(tConnectionHandle handle, const CNetworkMessage &message);  // 0x76b874

  std::shared_ptr<CConnectionManager> manager;      // +0x8
  CMessageQueue queue;                              // +0x18
  boost::recursive_mutex mutex;                     // +0x78
};
