// How a message is packed for the wire. Namespaces, SPacket and the Decode functions are in the binary, the other names are ours.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
#include "network_message.h"
#include "ring_buffer.h"

// The first packing: a start code, the data, an end code.
namespace KIWI {
bool DecodeNextMessage(tPacketReceiveBuffer &buffer, CNetworkMessage &message);  // 0x7b6350
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message);  // 0x7b697c
}
namespace NKMulti {
namespace V1 {
bool DecodeNextMessage(uint8_t *buffer, uint32_t size, size_t &used, CNetworkMessage &message);  // 0x807d58
bool DecodeNextMessage(tPacketReceiveBuffer &buffer, CNetworkMessage &message);  // 0x808320
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message);  // 0x808c48
}
namespace V2 {
enum ePacketType { kHandshake = 0, kHangUp = 1, kMessage = 2, kAcknowledge = 3 };
struct SPacket {
  int type;                                         // +0x0
  std::string session;                              // +0x8
  unsigned reconnect;                                   // +0x20, the handshake of a session that lost its connection, without numbers
  bool reliable;                                    // +0x24
  uint32_t sequence, acknowledged;                  // +0x28
  CNetworkMessage message;                          // +0x30
};
bool DecodeNextPacket(SPacket &packet, tPacketReceiveBuffer &buffer);  // 0x8090e4
void EncodeHandshake(std::vector<unsigned char> &packet, const std::string &session, unsigned reconnect, uint32_t sequence, uint32_t acknowledged);  // 0x809980
void EncodeHangUp(std::vector<unsigned char> &packet, uint32_t sequence, uint32_t acknowledged);  // 0x809c2c
void EncodeAcknowledge(std::vector<unsigned char> &packet, uint32_t acknowledged);  // 0x809d4c
void EncodeMessage(std::vector<unsigned char> &packet, uint32_t sequence, uint32_t acknowledged, const CNetworkMessage &message);  // 0x809e64
void EncodeUnreliable(std::vector<unsigned char> &packet, const CNetworkMessage &message);  // 0x809fbc
}
}
