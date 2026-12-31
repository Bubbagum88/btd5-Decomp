// What the game gives the newer connection code to be told about its connections.
// MATCH 0x76af18 _GLOBAL__sub_I_ConnectionDelegate.cpp
// MATCH 0x76b054 _ZN19IConnectionDelegateC2Ev
// MATCH 0x76b0bc _ZN19IConnectionDelegateD2Ev
// MATCH 0x76b164 _ZN19IConnectionDelegateD0Ev
// MATCH 0x76b168 _ZN19IConnectionDelegate11SendMessageEmRK15CNetworkMessage
// MATCH 0x76b338 _ZN12StringHelper6FormatIJmjEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x76b560 _ZN19IConnectionDelegate9AddQueuesEm
// MATCH 0x76b5a8 _ZN19IConnectionDelegate12RemoveQueuesEm
// MATCH 0x76b5f0 _ZN19IConnectionDelegate10SetManagerERKNSt6__ndk110shared_ptrI18CConnectionManagerEE
// MATCH 0x76b680 _ZN19IConnectionDelegate11AdoptQueuesEmm
// MATCH 0x76b6c8 _ZN19IConnectionDelegate18TransferConnectionEPS_m
// MATCH 0x76b724 _ZN19IConnectionDelegate8AcceptedEm
// MATCH 0x76b764 _ZN19IConnectionDelegate6OpenedEm
// MATCH 0x76b7a4 _ZN19IConnectionDelegate11ReconnectedEmRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x76b7f4 _ZN19IConnectionDelegate6FailedEm
// MATCH 0x76b834 _ZN19IConnectionDelegate6ClosedEm
// MATCH 0x76b874 _ZN19IConnectionDelegate8ReceivedEmRK15CNetworkMessage
// MATCH 0x753c04 _ZN5boost15recursive_mutexD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "connection_manager.h"
#include "../ability/logger.h"
#include "../ability/string_helper.h"

#define SOURCE "Networking/Core/ConnectionManager/Delegate/ConnectionDelegate.cpp"
#define FAIL(message, line) _NKAssert(0, message, SOURCE, __PRETTY_FUNCTION__, line)

IConnectionDelegate::IConnectionDelegate() {}
IConnectionDelegate::~IConnectionDelegate() {
  if (manager) manager->RemoveDelegate(this);
}
bool IConnectionDelegate::SendMessage(tConnectionHandle handle, const CNetworkMessage &message) {
  if (handle == 0) {
    REPORT(0x23, "Attempted to send message over delegate that isn't connected");
    return false;
  }
  if (message.GetSize() == 0) {
    REPORT(0x29, "Attempted to send empty message over network (connection %llu)", handle);
    return false;
  }
  mutex.lock();
  bool sent = queue.Send(handle, message);
  if (!sent) {
    std::string text = StringHelper::Format<unsigned long, unsigned>(
        "Unable to send message over network (connection %llu, queue size is %lu)", handle, queue.GetSendQueueLength(handle));
    FAIL(text.c_str(), 0x36);
  }
  mutex.unlock();
  if (manager) manager->TrackDelegate(handle, this, CConnectionManager::kSending);
  return sent;
}
void IConnectionDelegate::AddQueues(tConnectionHandle handle) {
  mutex.lock();
  queue.AddSendQueue(handle);
  queue.AddReceiveQueue(handle);
  mutex.unlock();
}
void IConnectionDelegate::RemoveQueues(tConnectionHandle handle) {
  mutex.lock();
  queue.RemoveSendQueue(handle);
  queue.RemoveReceiveQueue(handle);
  mutex.unlock();
}
void IConnectionDelegate::SetManager(const std::shared_ptr<CConnectionManager> &manager) {
  mutex.lock();
  this->manager = manager;
  mutex.unlock();
}
void IConnectionDelegate::AdoptQueues(tConnectionHandle oldHandle, tConnectionHandle newHandle) {
  mutex.lock();
  queue.Adopt(oldHandle, newHandle);
  mutex.unlock();
}
void IConnectionDelegate::TransferConnection(IConnectionDelegate *target, tConnectionHandle handle) {
  mutex.lock();
  target->mutex.lock();
  queue.TransferConnectionToMessageQueue(target->queue, handle);
  target->mutex.unlock();
  mutex.unlock();
}
void IConnectionDelegate::Accepted(tConnectionHandle handle) {
  mutex.lock();
  ConnectionAccepted(handle);
  mutex.unlock();
}
void IConnectionDelegate::Opened(tConnectionHandle handle) {
  mutex.lock();
  ConnectionOpened(handle);
  mutex.unlock();
}
void IConnectionDelegate::Reconnected(tConnectionHandle handle, const std::string &session) {
  mutex.lock();
  ConnectionReconnected(handle, session);
  mutex.unlock();
}
void IConnectionDelegate::Failed(tConnectionHandle handle) {
  mutex.lock();
  ConnectionFailed(handle);
  mutex.unlock();
}
void IConnectionDelegate::Closed(tConnectionHandle handle) {
  mutex.lock();
  ConnectionClosed(handle);
  mutex.unlock();
}
bool IConnectionDelegate::Received(tConnectionHandle handle, const CNetworkMessage &message) {
  mutex.lock();
  bool consumed = MessageReceived(handle, message);
  mutex.unlock();
  return consumed;
}
