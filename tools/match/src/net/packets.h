// How a message is packed for the wire. Namespaces and DecodeNextMessage are in the binary, Encode is our name.
#pragma once
#include <cstdint>
#include <vector>
#include "network_message.h"

namespace KIWI {
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message);  // 0x7b697c
}
namespace NKMulti {
namespace V1 {
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message);  // 0x808c48
bool DecodeNextMessage(uint8_t *buffer, uint32_t size, size_t &used, CNetworkMessage &message);  // 0x807d58
}
}
