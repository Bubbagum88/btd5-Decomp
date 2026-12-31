// One connection of the newer co-op code. Class, Receive, FlushSend, Adopt and the names of the states are in the binary.
#pragma once
#include <memory>
#include "delivery_queue.h"
#include "legacy_connection.h"
#include "message_queue.h"
#include "packets.h"

namespace Transport {
// What the transport knows a connection by.
struct Connection {
  tConnectionHandle handle;                         // +0x0
  unsigned long address;                            // +0x8, meaning not known
};
}

class CConnection {
public:
  enum eProtocol { kKIWI = 0, kNKMulti1 = 1, kNKMulti2 = 2 };
  enum eState {
    kCreated = 0, kWaitClientHandshake = 1, kWaitServerHandshake = 2, kWaitHandshakeAck = 3, kWaitAdopt = 4, kActive = 5,
    kWaitHangupAck = 6, kWaitSendHangupAck = 7, kHungUp = 8, kHungUpSaturated = 9
  };
  enum eReceiveResult { kReceivedNothing = 0, kReceivedMessage = 1, kMustAnswer = 2, kReceivedBoth = 3 };

  CConnection(bool server, bool reliable, eProtocol protocol, const std::string &session);  // 0x76bb30
  void SendReconnectHandshake();                    // 0x76c018
  eState GetState() const;                          // 0x76c0a0
  void SendHangUp();                                // 0x76c0b0
  bool IsReliable() const;                          // 0x76c1b0
  bool IsHungUp() const;                            // 0x76c1c0
  bool IsServer() const;                            // 0x76c1dc
  eProtocol GetProtocol() const;                    // 0x76c1ec
  bool FlushSend();                                 // 0x76c1fc
  eReceiveResult Receive(CMessageQueue &queue);     // 0x76c4a8
  bool Send(const CNetworkMessage &message);        // 0x76cdec
  void Update(float seconds);                       // 0x76cdfc
  bool HasOutgoing();                               // 0x76ce8c
  void HangUp();                                    // 0x76ceb8
  void Adopt(CConnection *other);                   // 0x76cf18

  void SetState(eState state);                      // 0x76bd5c
  void SendHandshake();                             // 0x76bdf4

  bool garbage;                                     // +0x0, closed, waits to be deleted
  bool shookHands;                                  // +0x1, it was active once
  bool reconnected;                                 // +0x2, the other side came back, waits for its old connection
  tConnectionHandle handle, adopted;                // +0x8
  SNetworkHost host;                                // +0x18
  CRingBuffer<std::vector<unsigned char>, 1024> packets;  // +0x50, to send
  tPacketReceiveBuffer received;                    // +0x60a8

  int closeReason;                                  // +0x160e8, for the statistics
  std::shared_ptr<CDeliveryQueue> queue;            // +0x160f0
  float interval, timer;                            // +0x16100, until a handshake or hang-up is sent again
  std::vector<Transport::Connection> transports;    // +0x16108, the last one is in use
  std::string session;                              // +0x16120
  eProtocol protocol;                               // +0x16138
  eState state;                                     // +0x1613c
  bool reliable, server;                            // +0x16140
  uint32_t lastSequence;                            // +0x16144, of the hang-up
};
