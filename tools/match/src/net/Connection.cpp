// One connection of the newer co-op code: handshake, sending, receiving, coming back after it was lost, and hanging up.
// MATCH 0x76bb30 _ZN11CConnectionC2EbbNS_9eProtocolERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x76bd5c _ZN11CConnection8SetStateENS_6eStateE
// MATCH 0x76bdf4 _ZN11CConnection13SendHandshakeEv
// MATCH 0x76bf80 _ZNSt6__ndk110shared_ptrI14CDeliveryQueueED2Ev
// MATCH 0x76bfc0 _ZN11CRingBufferINSt6__ndk16vectorIhNS0_9allocatorIhEEEELm1024EED2Ev
// MATCH 0x76c018 _ZN11CConnection22SendReconnectHandshakeEv
// MATCH 0x76c0a0 _ZNK11CConnection8GetStateEv
// MATCH 0x76c0b0 _ZN11CConnection10SendHangUpEv
// MATCH 0x76c1b0 _ZNK11CConnection10IsReliableEv
// MATCH 0x76c1c0 _ZNK11CConnection8IsHungUpEv
// MATCH 0x76c1dc _ZNK11CConnection8IsServerEv
// MATCH 0x76c1ec _ZNK11CConnection11GetProtocolEv
// MATCH 0x76c1fc _ZN11CConnection9FlushSendEv
// NEAR  0x76c4a8 _ZN11CConnection7ReceiveER13CMessageQueue
// MATCH 0x76cdac _ZN7NKMulti2V27SPacketD2Ev
// MATCH 0x76cdec _ZN11CConnection4SendERK15CNetworkMessage
// MATCH 0x76cdfc _ZN11CConnection6UpdateEf
// MATCH 0x76ce8c _ZN11CConnection11HasOutgoingEv
// MATCH 0x76ceb8 _ZN11CConnection6HangUpEv
// MATCH 0x76cf18 _ZN11CConnection5AdoptEPS_
// MATCH 0x76d034 _ZL12GetStateNameN11CConnection6eStateE
// MATCH 0x76d158 _ZNSt6__ndk120__shared_ptr_emplaceI14CDeliveryQueueNS_9allocatorIS1_EEED2Ev
// MATCH 0x76d17c _ZNSt6__ndk120__shared_ptr_emplaceI14CDeliveryQueueNS_9allocatorIS1_EEED0Ev
// MATCH 0x76d1a8 _ZNSt6__ndk120__shared_ptr_emplaceI14CDeliveryQueueNS_9allocatorIS1_EEE16__on_zero_sharedEv
// MATCH 0x76d1b0 _ZNSt6__ndk120__shared_ptr_emplaceI14CDeliveryQueueNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// MATCH 0x76d1b4 _ZN14CDeliveryQueueD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "connection.h"
#include "../ability/logger.h"
#include "../ability/string_helper.h"

#define SOURCE "Networking/Core/ConnectionManager/Connection/Connection.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define FAIL(message, line) AssertFailed(0, message, SOURCE, __PRETTY_FUNCTION__, line)

static std::string GetStateName(CConnection::eState state);

CConnection::CConnection(bool server, bool reliable, eProtocol protocol, const std::string &session)
    : unknown0(false), shookHands(false), reconnected(false), handle(0), unknown160e8(0), queue(std::make_shared<CDeliveryQueue>()),
      interval(1), timer(1), session(session), protocol(protocol), state(kCreated), reliable(reliable), server(server), lastSequence(0) {
  if (protocol == kNKMulti2) {
    if (server) {
      SetState(kWaitClientHandshake);
    } else {
      SetState(kWaitServerHandshake);
      SendHandshake();
    }
  }
  if (!this->reliable) queue->unordered = true;
}
void CConnection::SetState(eState state) {
  std::string from = GetStateName(this->state);
  std::string to = GetStateName(state);
  this->state = state;
}
void CConnection::SendHandshake() {
  if (state == kWaitHangupAck || state == kHungUp || state == kHungUpSaturated) return;
  std::vector<unsigned char> packet;
  bool reconnect = shookHands;
  NKMulti::V2::EncodeHandshake(packet, std::string(session), reconnect, queue->GetSent(), queue->GetReceivedSequence());
  if (!packets.Write(packet)) SetState(kHungUpSaturated);
}
void CConnection::SendReconnectHandshake() {
  if (server) {
    LOG(0x52, "Only client connections can attempt to reconnect");
    return;
  }
  if (!shookHands) {
    LOG(0x57, "Cannot reconnect an existing connection until the initial handshake has been completed");
    return;
  }
  SetState(kWaitServerHandshake);
  SendHandshake();
}
CConnection::eState CConnection::GetState() const { return state; }
void CConnection::SendHangUp() {
  if (state != kWaitHangupAck) return;
  std::vector<unsigned char> packet;
  NKMulti::V2::EncodeHangUp(packet, lastSequence, queue->GetReceivedSequence());
  bool room = packets.Write(packet);
  if (!room) SetState(kHungUpSaturated);
}
bool CConnection::IsReliable() const { return reliable; }
bool CConnection::IsHungUp() const {
  return state == kWaitHangupAck || state == kWaitSendHangupAck || state == kHungUp || state == kHungUpSaturated;
}
bool CConnection::IsServer() const { return server; }
CConnection::eProtocol CConnection::GetProtocol() const { return protocol; }
bool CConnection::FlushSend() {
  if (reliable && !(state == kActive && !unknown16108.empty() && !reconnected)) return true;
  if (protocol == kNKMulti2 && state != kActive) return true;
  bool room = true;
  CNetworkMessage message;
  uint32_t sequence = 0, acknowledged = 0;
  std::vector<unsigned char> packet;
  while (queue->GetNext(message, sequence, acknowledged) & room) {
    packet.clear();
    switch (protocol) {
      case kKIWI: KIWI::Encode(packet, message); break;
      case kNKMulti1: NKMulti::V1::Encode(packet, message); break;
      case kNKMulti2:
        if (reliable)
          NKMulti::V2::EncodeMessage(packet, sequence, acknowledged, message);
        else
          NKMulti::V2::EncodeUnreliable(packet, message);
        break;
    }
    bool written = packets.Write(packet);
    if (written) continue;
    room = false;
    LOG(0x12d, "Connection %llu send buffer has reached maximum size (%lu)", handle, packets.GetLength());
  }
  return room;
}
CConnection::eReceiveResult CConnection::Receive(CMessageQueue &messages) {
  switch (protocol) {
    case kNKMulti2: {
      bool any = false, answer = false;
      {
      NKMulti::V2::SPacket packet;
      while (NKMulti::V2::DecodeNextPacket(packet, received)) {
        switch (packet.type) {
          case NKMulti::V2::kHandshake: {
            session = packet.session;
            eState now = state;
            if (now == kWaitServerHandshake) {
              shookHands = true;
              SetState(kActive);
              if (packet.reconnect == 0 && reliable) {
                queue->SetReceivedSequence(packet.sequence);
                queue->Acknowledge(packet.acknowledged);
              }
            } else if (now == kWaitClientHandshake) {
              if (packet.reconnect == 0) {
                if (reliable) {
                  queue->SetReceivedSequence(packet.sequence);
                  queue->Acknowledge(packet.acknowledged);
                }
                SetState(kWaitHandshakeAck);
                SendHandshake();
              } else {
                reconnected = true;
                SetState(kWaitAdopt);
              }
              answer = true;
            }
            break;
          }
          case NKMulti::V2::kHangUp:
            if (reliable) {
              std::vector<unsigned char> reply;
              NKMulti::V2::EncodeAcknowledge(reply, packet.sequence);
              bool room = packets.Write(reply);
              if (!room) {
                SetState(kHungUpSaturated);
              } else {
                SetState(kWaitSendHangupAck);
                answer = true;
              }
            }
            break;
          case NKMulti::V2::kMessage:
            if (packet.message.GetSize() == 0) {
              std::string text = StringHelper::Format<unsigned long>("## Connection - Received 0-length message over connection %llu", handle);
              FAIL(text.c_str(), 0x1c9);
            } else {
              queue->Receive(packet.message, packet.sequence, packet.acknowledged);
              if (state == kWaitHandshakeAck) {
                shookHands = true;
                SetState(kActive);
              }
            }
            break;
          case NKMulti::V2::kAcknowledge: {
            eState now = state;
            if (now == kWaitHandshakeAck) {
              shookHands = true;
              SetState(kActive);
            } else if (now == kWaitHangupAck) {
              if (lastSequence == packet.acknowledged) SetState(kHungUp);
            }
            if (reliable) queue->Acknowledge(packet.acknowledged);
            break;
          }
        }
      }
      CNetworkMessage message;
      while (queue->GetReceived(message)) {
        messages.PushReceiveQueue(handle, message);
        any = true;
      }
      if (protocol == kNKMulti2 && reliable) {
        size_t waiting = queue->GetWaiting();
        uint32_t sequence = 0;
        bool must = queue->TakeAcknowledge(sequence);
        if (waiting == 0 && must) {
          std::vector<unsigned char> reply;
          NKMulti::V2::EncodeAcknowledge(reply, sequence);
          bool room = packets.Write(reply);
          answer = true;
        }
      }
      }
      if (any) return any && answer ? kReceivedBoth : kReceivedMessage;
      return answer ? kMustAnswer : kReceivedNothing;
    }
    case kNKMulti1: {
      bool none = true;
      CNetworkMessage message;
      while (NKMulti::V1::DecodeNextMessage(received, message)) {
        if (message.GetSize() == 0) {
          std::string text = StringHelper::Format<unsigned long>("Received 0-length message over connection %llu", handle);
          FAIL(text.c_str(), 0x24a);
        } else {
          messages.PushReceiveQueue(handle, message);
          none = false;
        }
      }
      if (!none) return kReceivedMessage;
      break;
    }
    case kKIWI: {
      bool none = true;
      CNetworkMessage message;
      while (KIWI::DecodeNextMessage(received, message)) {
        if (message.GetSize() == 0) {
          std::string text = StringHelper::Format<unsigned long>("Received 0-length message over connection %lu", handle);
          FAIL(text.c_str(), 0x263);
        } else {
          messages.PushReceiveQueue(handle, message);
          none = false;
        }
      }
      if (!none) return kReceivedMessage;
      break;
    }
  }
  return kReceivedNothing;
}
bool CConnection::Send(const CNetworkMessage &message) { return queue->Send(message); }
void CConnection::Update(float seconds) {
  if (protocol == kNKMulti2) {
    switch (state) {
      case kWaitServerHandshake:
      case kWaitHandshakeAck:
        timer -= seconds;
        if (timer <= 0) {
          SendHandshake();
          timer = interval;
        }
        break;
      case kActive: queue->Update(seconds); break;
      case kWaitHangupAck:
        timer -= seconds;
        if (timer <= 0) {
          SendHangUp();
          timer = interval;
        }
        break;
      default: break;
    }
  } else {
    queue->Update(seconds);
  }
}
bool CConnection::HasOutgoing() { return state == kWaitHandshakeAck || state == kWaitHangupAck || queue->HasOutgoing(); }
void CConnection::HangUp() {
  if (IsHungUp()) return;
  SetState(kWaitHangupAck);
  lastSequence = queue->GetSent();
  SendHangUp();
}
void CConnection::Adopt(CConnection *other) {
  if (state != kWaitAdopt) {
    LOG(0x2e7, "Cannot adopt a connection if we're not in the 'WaitAdopt' state");
    return;
  }
  if (!server || !other->server) {
    LOG(0x2eb, "Cannot adopt a connection into this one unless both are server connections");
    return;
  }
  adopted = other->handle;
  queue = other->queue;
  shookHands = true;
  reconnected = false;
  SetState(kWaitHandshakeAck);
  SendHandshake();
}
static std::string GetStateName(CConnection::eState state) {
  std::string name;
  switch (state) {
    case CConnection::kCreated: name = "Created"; break;
    case CConnection::kWaitClientHandshake: name = "WaitClientHandshake"; break;
    case CConnection::kWaitServerHandshake: name = "WaitServerHandshake"; break;
    case CConnection::kWaitHandshakeAck: name = "WaitHandshakeAck"; break;
    case CConnection::kWaitAdopt: name = "WaitAdopt"; break;
    case CConnection::kActive: name = "Active"; break;
    case CConnection::kWaitHangupAck: name = "WaitHangupAck"; break;
    case CConnection::kWaitSendHangupAck: name = "WaitSendHangupAck"; break;
    case CConnection::kHungUp: name = "HungUp"; break;
    case CConnection::kHungUpSaturated: name = "HungUpSaturated"; break;
  }
  return name;
}
