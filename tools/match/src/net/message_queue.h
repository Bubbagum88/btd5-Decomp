// The queue between the network thread and the game: for each connection the messages to send and those that came in.
// Class and function names are in the binary.
#pragma once
#include <boost/thread/recursive_mutex.hpp>
#include <deque>
#include <map>
#include <queue>
#include "network_message.h"

class CConnection;

class CMessageQueue {
public:
  CMessageQueue();
  ~CMessageQueue();
  void AddSendQueue(const tConnectionHandle handle);
  void RemoveSendQueue(const tConnectionHandle handle);
  void AddReceiveQueue(const tConnectionHandle handle);
  void RemoveReceiveQueue(const tConnectionHandle handle);
  unsigned GetSendQueueLength(const tConnectionHandle handle);
  // Copies the oldest message. PopReceiveQueue removes it.
  bool Receive(CNetworkMessage &message, tConnectionHandle handle);
  bool PopReceiveQueue(const tConnectionHandle handle);
  bool Send(const tConnectionHandle handle, const CNetworkMessage &message);
  bool PushReceiveQueue(const tConnectionHandle handle, const CNetworkMessage &message);
  bool FlushSendQueueToConnection(CConnection *connection);
  // Moves both queues of a connection to another object.
  void TransferConnectionToMessageQueue(CMessageQueue &target, const tConnectionHandle handle);
  // Gives the queues of an old connection to the one that replaces it.
  void Adopt(const tConnectionHandle oldHandle, const tConnectionHandle newHandle);

private:
  typedef std::queue<CNetworkMessage> tQueue;
  typedef std::map<tConnectionHandle, tQueue> tQueueMap;

  static tQueue *Find(tQueueMap &queues, const tConnectionHandle handle) {
    tQueueMap::iterator it = queues.find(handle);
    if (it == queues.end()) return NULL;
    return &it->second;
  }

  tQueueMap sendQueues;                             // +0x0
  tQueueMap receiveQueues;                          // +0x18
  unsigned maxSendLength, maxReceiveLength;         // +0x30, 0x14000 messages each
  boost::recursive_mutex mutex;                     // +0x38
};
