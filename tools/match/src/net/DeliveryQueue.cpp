// Numbers the messages of a connection, keeps them until the other side has them and sorts what comes in.
// MATCH 0x77a5e4 _ZN14CDeliveryQueueC2Ev
// MATCH 0x77a7e8 _ZN11CRingBufferIN14CDeliveryQueue6SEntryELm1024EED2Ev
// MATCH 0x77a848 _ZN14CDeliveryQueue4SendERK15CNetworkMessage
// MATCH 0x77a9bc _ZN11CRingBufferIN14CDeliveryQueue6SEntryELm1024EE12WriteCheckedERKS1_
// MATCH 0x77aadc _ZN14CDeliveryQueue7GetNextER15CNetworkMessageRjS2_
// MATCH 0x77ac84 _ZN11CRingBufferIN14CDeliveryQueue6SEntryELm1024EE11ReadCheckedERS1_
// MATCH 0x77adcc _ZN11CRingBufferIN14CDeliveryQueue6SEntryELm1024EE7DiscardEm
// MATCH 0x77aee8 _ZN14CDeliveryQueue16DropAcknowledgedEj
// MATCH 0x77b064 _ZN14CDeliveryQueue7ReceiveERK15CNetworkMessagejj
// 0x77b1f8 GetReceived is written but not close enough for match.py (612 bytes, ours 620).
// MATCH 0x77b45c _ZN14CDeliveryQueue7GetSentEv
// MATCH 0x77b530 _ZN14CDeliveryQueue15TakeAcknowledgeERj
// MATCH 0x77b620 _ZN14CDeliveryQueue10GetWaitingEv
// MATCH 0x77b740 _ZN14CDeliveryQueue19GetReceivedSequenceEv
// MATCH 0x77b814 _ZN14CDeliveryQueue19SetReceivedSequenceEj
// MATCH 0x77b8e8 _ZN14CDeliveryQueue11AcknowledgeEj
// MATCH 0x77b9bc _ZN14CDeliveryQueue6UpdateEf
// MATCH 0x77bac4 _ZN14CDeliveryQueue11HasOutgoingEv
// MATCH 0x77bbc0 _ZN11CRingBufferIN14CDeliveryQueue6SEntryELm1024EE4TakeERS1_Rm5eTake
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <cstdlib>
#include "delivery_queue.h"

CDeliveryQueue::CDeliveryQueue() : unordered(false), received(0), acknowledged(0), sent(0), mustAcknowledge(false), interval(0.5f), timer(0.5f) {
  sent = rand();
}
bool CDeliveryQueue::Send(const CNetworkMessage &message) {
  mutex.lock();
  SEntry entry;
  entry.message = message;
  entry.sequence = sent + message.data.size();
  bool done = outgoing.WriteChecked(entry).state == kWriteDone;
  if (done) sent = entry.sequence;
  mutex.unlock();
  return done;
}
bool CDeliveryQueue::GetNext(CNetworkMessage &message, uint32_t &sequence, uint32_t &acknowledged) {
  mutex.lock();
  bool found = false;
  {
    SEntry entry;
    SReadResult result = outgoing.ReadChecked(entry);
    if (result.state == kReadAll) {
      message = entry.message;
      sequence = entry.sequence;
      acknowledged = received;
      if (unordered) {
        outgoing.Discard(1);
        found = true;
      } else {
        found = true;
      }
    }
  }
  mutex.unlock();
  return found;
}
void CDeliveryQueue::DropAcknowledged(uint32_t sequence) {
  acknowledged = sequence;
  size_t position = outgoing.GetPosition();
  outgoing.Rewind();
  SEntry entry;
  while (outgoing.ReadChecked(entry).state == kReadAll && acknowledged >= entry.sequence) {
    outgoing.Discard(1);
    --position;
    timer = interval;
  }
  outgoing.Seek(position);
}
bool CDeliveryQueue::Receive(const CNetworkMessage &message, uint32_t sequence, uint32_t acknowledged) {
  mutex.lock();
  bool done = false;
  if (!unordered) DropAcknowledged(acknowledged);
  if (!unordered && sequence <= received) {
    mustAcknowledge = true;
  } else {
    SEntry entry;
    entry.message = message;
    entry.sequence = sequence;
    done = incoming.WriteChecked(entry).state == kWriteDone;
  }
  mutex.unlock();
  return done;
}
bool CDeliveryQueue::GetReceived(CNetworkMessage &message) {
  mutex.lock();
  size_t count = incoming.GetLength();
  bool found = false;
  for (size_t i = 0; i < count && !found; ++i) {
    SEntry entry;
    incoming.Pop(entry);
    uint32_t size = entry.message.data.size();
    if (unordered || entry.sequence == received + size) {
      message = entry.message;
      received = entry.sequence;
      mustAcknowledge = true;
      found = true;
    } else {
      incoming.WriteChecked(entry);
    }
  }
  mutex.unlock();
  return found;
}
uint32_t CDeliveryQueue::GetSent() {
  mutex.lock();
  uint32_t sequence = sent;
  mutex.unlock();
  return sequence;
}
bool CDeliveryQueue::TakeAcknowledge(uint32_t &sequence) {
  mutex.lock();
  bool must = mustAcknowledge;
  if (must) {
    mustAcknowledge = false;
    sequence = received;
  }
  mutex.unlock();
  return must;
}
size_t CDeliveryQueue::GetWaiting() {
  mutex.lock();
  size_t waiting = outgoing.GetLength() - outgoing.GetPosition();
  mutex.unlock();
  return waiting;
}
uint32_t CDeliveryQueue::GetReceivedSequence() {
  mutex.lock();
  uint32_t sequence = received;
  mutex.unlock();
  return sequence;
}
void CDeliveryQueue::SetReceivedSequence(uint32_t sequence) {
  mutex.lock();
  received = sequence;
  mutex.unlock();
}
void CDeliveryQueue::Acknowledge(uint32_t sequence) {
  mutex.lock();
  DropAcknowledged(sequence);
  mutex.unlock();
}
void CDeliveryQueue::Update(float seconds) {
  mutex.lock();
  size_t position = outgoing.GetPosition();
  if (!unordered && position != 0 && timer > 0) {
    timer -= seconds;
    if (timer <= 0) {
      timer = interval;
      outgoing.Rewind();
    }
  }
  mutex.unlock();
}
bool CDeliveryQueue::HasOutgoing() {
  mutex.lock();
  size_t length = outgoing.GetLength();
  mutex.unlock();
  return length != 0;
}
