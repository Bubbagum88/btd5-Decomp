// The messages of the newer co-op code between the game and its connections.
// MATCH 0x7db53c _GLOBAL__sub_I_MessageQueue.cpp
// MATCH 0x7db678 _ZN13CMessageQueueC2Ev
// MATCH 0x7db6f0 _ZN13CMessageQueueD2Ev
// MATCH 0x7db720 _ZN13CMessageQueue12AddSendQueueEm
// MATCH 0x7db910 _ZN13CMessageQueue15RemoveSendQueueEm
// MATCH 0x7dba38 _ZN13CMessageQueue15AddReceiveQueueEm
// MATCH 0x7dbc2c _ZN13CMessageQueue18RemoveReceiveQueueEm
// MATCH 0x7dbd54 _ZN13CMessageQueue18GetSendQueueLengthEm
// MATCH 0x7dbde0 _ZN13CMessageQueue7ReceiveER15CNetworkMessagem
// MATCH 0x7dbef0 _ZN13CMessageQueue15PopReceiveQueueEm
// MATCH 0x7dbfec _ZN13CMessageQueue4SendEmRK15CNetworkMessage
// MATCH 0x7dc104 _ZN13CMessageQueue16PushReceiveQueueEmRK15CNetworkMessage
// MATCH 0x7dc234 _ZN13CMessageQueue26FlushSendQueueToConnectionEP11CConnection
// MATCH 0x7dc544 _ZN13CMessageQueue32TransferConnectionToMessageQueueERS_m
// MATCH 0x7dc854 _ZN13CMessageQueue5AdoptEmm
// MATCH 0x7dd0d0 _ZNSt6__ndk16__treeINS_12__value_typeImNS_5queueI15CNetworkMessageNS_5dequeIS3_NS_9allocatorIS3_EEEEEEEENS_19__map_value_compareImS9_NS_4lessImEELb1EEENS5_IS9_EEE7destroyEPNS_11__tree_nodeIS9_PvEE
// MATCH 0x7dd114 _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE13__move_assignERS4_NS_17integral_constantIbLb1EEE
// MATCH 0x7dd2a8 _ZNSt6__ndk15dequeI15CNetworkMessageNS_9allocatorIS1_EEE13shrink_to_fitEv
// MATCH 0x7dd36c _ZNSt6__ndk114__split_bufferIP15CNetworkMessageNS_9allocatorIS2_EEE13shrink_to_fitEv
// MATCH 0x7dd520 _ZN5boost16exception_detail10clone_baseD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "message_queue.h"
#include "connection.h"
#include "../ability/logger.h"
#include "../ability/string_helper.h"

#define SOURCE "Networking/Core/Message/MessageQueue.cpp"
#define FAIL(message, line) AssertFailed(0, message, SOURCE, __PRETTY_FUNCTION__, line)

CMessageQueue::CMessageQueue() : maxSendLength(0x14000), maxReceiveLength(0x14000) {}
CMessageQueue::~CMessageQueue() {}
void CMessageQueue::AddSendQueue(const tConnectionHandle handle) {
  mutex.lock();
  if (handle == 0) {
    REPORT(0x1f, "Connection handle 0 is invalid - couldn't add send queue");
  } else if (sendQueues.find(handle) != sendQueues.end()) {
    REPORT(0x28, "Attempted to replace existing send queue for connection %lu", handle);
  } else {
    sendQueues.insert(tQueueMap::value_type(handle, tQueue()));
  }
  mutex.unlock();
}
void CMessageQueue::RemoveSendQueue(const tConnectionHandle handle) {
  mutex.lock();
  if (handle == 0) {
    REPORT(0x3f, "Invalid connection handle - couldn't remove send queue");
  } else {
    tQueueMap::iterator it = sendQueues.find(handle);
    if (it != sendQueues.end()) sendQueues.erase(it);
  }
  mutex.unlock();
}
void CMessageQueue::AddReceiveQueue(const tConnectionHandle handle) {
  mutex.lock();
  if (handle == 0) {
    REPORT(0x5a, "Connection handle %llu is invalid - couldn't add receive queue", handle);
  } else if (receiveQueues.find(handle) != receiveQueues.end()) {
    REPORT(0x62, "Attempted to replace existing receive queue for connection %llu", handle);
  } else {
    receiveQueues.insert(tQueueMap::value_type(handle, tQueue()));
  }
  mutex.unlock();
}
void CMessageQueue::RemoveReceiveQueue(const tConnectionHandle handle) {
  mutex.lock();
  if (handle == 0) {
    REPORT(0x79, "Invalid connection handle - couldn't remove receive queue");
  } else {
    tQueueMap::iterator it = receiveQueues.find(handle);
    if (it != receiveQueues.end()) receiveQueues.erase(it);
  }
  mutex.unlock();
}
unsigned CMessageQueue::GetSendQueueLength(const tConnectionHandle handle) {
  mutex.lock();
  tQueue *queue = Find(sendQueues, handle);
  if (queue) {
    unsigned length = queue->size();
    mutex.unlock();
    return length;
  }
  mutex.unlock();
  return 0;
}
bool CMessageQueue::Receive(CNetworkMessage &message, tConnectionHandle handle) {
  bool received = false;
  mutex.lock();
  tQueue *queue = Find(receiveQueues, handle);
  if (queue && !queue->empty()) {
    unsigned size = queue->front().GetSize();
    if (size == 0) {
      REPORT(0xb2, "Received zero-length message from receive queue for connection %lu - message was dropped", handle);
    } else {
      message = queue->front();
    }
    received = size != 0;
  }
  mutex.unlock();
  return received;
}
bool CMessageQueue::PopReceiveQueue(const tConnectionHandle handle) {
  bool popped = false;
  mutex.lock();
  tQueue *queue = Find(receiveQueues, handle);
  if (queue && !queue->empty()) {
    queue->pop();
    popped = true;
  }
  mutex.unlock();
  return popped;
}
bool CMessageQueue::Send(const tConnectionHandle handle, const CNetworkMessage &message) {
  if (message.GetSize() == 0) {
    REPORT(0xdd, "Attempted to add empty message to send queue (connection %llu)", handle);
    return false;
  }
  bool sent = false;
  mutex.lock();
  tQueue *queue = Find(sendQueues, handle);
  if (queue && queue->size() < maxSendLength) {
    queue->push(message);
    sent = true;
  } else {
    REPORT(0xfd, "Something's wrong with the send queue...");
  }
  mutex.unlock();
  return sent;
}
bool CMessageQueue::PushReceiveQueue(const tConnectionHandle handle, const CNetworkMessage &message) {
  mutex.lock();
  tQueue *queue = Find(receiveQueues, handle);
  if (!queue) {
    AddReceiveQueue(handle);
    queue = Find(receiveQueues, handle);
  }
  bool room = queue->size() < maxReceiveLength;
  if (room) {
    queue->push(message);
  } else {
    REPORT(0x128, "Exceeded maximum receive queue length for connection %llu (max length is %lu)", handle, maxReceiveLength);
  }
  mutex.unlock();
  return room;
}
bool CMessageQueue::FlushSendQueueToConnection(CConnection *connection) {
  tConnectionHandle handle = connection->handle;
  if (handle == 0) {
    std::string text = StringHelper::Format<unsigned long>("Can't flush to invalid connection handle %llu", handle);
    FAIL(text.c_str(), 0x137);
    return false;
  }
  mutex.lock();
  tQueue *queue = Find(sendQueues, handle);
  if (queue && !queue->empty()) {
    bool sent;
    do {
      CNetworkMessage message(queue->front());
      sent = connection->Send(message);
      if (sent) queue->pop();
    } while (sent & !queue->empty());
  }
  mutex.unlock();
  return connection->FlushSend();
}
void CMessageQueue::TransferConnectionToMessageQueue(CMessageQueue &target, const tConnectionHandle handle) {
  mutex.lock();
  target.AddSendQueue(handle);
  tQueue *from = Find(sendQueues, handle);
  tQueue *to = Find(target.sendQueues, handle);
  if (from && to) {
    *to = *from;
    *from = tQueue();
  } else {
    REPORT(0x184, "ERROR! - Unable to transfer contents of send queue - both source and target send queues must exist");
  }
  target.AddReceiveQueue(handle);
  from = Find(receiveQueues, handle);
  to = Find(target.receiveQueues, handle);
  if (from && to) {
    *to = *from;
    *from = tQueue();
  } else {
    REPORT(0x197, "ERROR! Unable to transfer contents of receive queue - both source and target send queues must exist");
  }
  mutex.unlock();
}
void CMessageQueue::Adopt(const tConnectionHandle oldHandle, const tConnectionHandle newHandle) {
  mutex.lock();
  if (sendQueues.find(newHandle) != sendQueues.end()) {
    std::string text = StringHelper::Format<unsigned long>("## Message Queue - Send queue already exists for new connection %lu", newHandle);
    FAIL(text.c_str(), 0x1c0);
  }
  tQueueMap::iterator send = sendQueues.find(oldHandle);
  if (send != sendQueues.end()) {
    sendQueues.insert(tQueueMap::value_type(newHandle, send->second));
    sendQueues.erase(send);
  } else {
    std::string text = StringHelper::Format<unsigned long>("## Message Queue - No send queue exists for old connection %lu", oldHandle);
    FAIL(text.c_str(), 0x1d7);
  }
  if (receiveQueues.find(newHandle) != receiveQueues.end()) {
    std::string text = StringHelper::Format<unsigned long>("## Message Queue - Receive queue already exists for new connection %lu", newHandle);
    FAIL(text.c_str(), 0x1ef);
  }
  tQueueMap::iterator receive = receiveQueues.find(oldHandle);
  if (receive != receiveQueues.end()) {
    receiveQueues.insert(tQueueMap::value_type(newHandle, receive->second));
    receiveQueues.erase(receive);
  } else {
    std::string text = StringHelper::Format<unsigned long>("## Message Queue - No receive queue exists for old connection %lu", oldHandle);
    FAIL(text.c_str(), 0x206);
  }
  mutex.unlock();
}
