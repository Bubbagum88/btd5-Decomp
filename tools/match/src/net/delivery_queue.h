// What a numbered connection still has to send, and what came in out of order. The class name is in the binary, the rest is ours.
#pragma once

#include <boost/thread/mutex.hpp>
#include "network_message.h"
#include "ring_buffer.h"

class CDeliveryQueue {
public:
  CDeliveryQueue();                                 // 0x77a5e4
  bool Send(const CNetworkMessage &message);        // 0x77a848
  bool GetNext(CNetworkMessage &message, uint32_t &sequence, uint32_t &acknowledged);  // 0x77aadc, the next one to send
  bool Receive(const CNetworkMessage &message, uint32_t sequence, uint32_t acknowledged);  // 0x77b064
  bool GetReceived(CNetworkMessage &message);       // 0x77b1f8, the next one in order
  uint32_t GetSent();                               // 0x77b45c
  bool TakeAcknowledge(uint32_t &sequence);         // 0x77b530, true once after something came in
  size_t GetWaiting();                              // 0x77b620, how many were never sent
  uint32_t GetReceivedSequence();                   // 0x77b740
  void SetReceivedSequence(uint32_t sequence);      // 0x77b814
  void Acknowledge(uint32_t sequence);              // 0x77b8e8
  void Update(float seconds);                       // 0x77b9bc
  bool HasOutgoing();                               // 0x77bac4

  bool unordered;                                   // +0x0, no numbers, nothing is sent twice

private:
  struct SEntry {
    CNetworkMessage message;
    uint32_t sequence;                              // +0x40
  };
  typedef CRingBuffer<SEntry, 1024> tEntries;
  void DropAcknowledged(uint32_t sequence);         // 0x77aee8

  tEntries outgoing, incoming;                      // +0x8, +0x12090
  uint32_t received, acknowledged, sent;            // +0x24118, they count bytes
  bool mustAcknowledge;                             // +0x24124
  boost::mutex mutex;                               // +0x24128
  float interval, timer;                            // +0x24150, until everything is sent again
};
