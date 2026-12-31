// The first packing of co-op messages: KIWI, the data, FN.
// MATCH 0x7b61f0 _GLOBAL__sub_I_KIWI.cpp
// MATCH 0x7b6350 _ZN4KIWI17DecodeNextMessageER11CRingBufferIhLm65535EER15CNetworkMessage
// MATCH 0x7b66f4 _ZN11CRingBufferIhLm65535EE6SearchEPKhm
// MATCH 0x7b697c _ZN4KIWI6EncodeERNSt6__ndk16vectorIhNS0_9allocatorIhEEEERK15CNetworkMessage
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "packets.h"
#include "../ability/logger.h"

#define SOURCE "Networking/Protocols/Realtime/KIWI/KIWI.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define CHECK(condition, message, line) ((condition) || AssertFailed(0, message, SOURCE, __PRETTY_FUNCTION__, line))

namespace KIWI {
extern const unsigned char kStart[4] = {'K', 'I', 'W', 'I'};
extern const unsigned char kFinish[2] = {'F', 'N'};
size_t kStartLength = sizeof(kStart);               // 0xb6d620
size_t kFinishLength = sizeof(kFinish);

bool DecodeNextMessage(tPacketReceiveBuffer &buffer, CNetworkMessage &message) {
  if (buffer.GetLength() <= kStartLength + kFinishLength) return false;
  size_t length = buffer.GetLength();
  size_t start = buffer.Search(kStart, kStartLength);
  if (start == length) return false;
  start += kStartLength;
  buffer.Seek(start);
  size_t finish = buffer.Search(kFinish, kFinishLength);
  if (finish == buffer.GetLength()) return false;
  size_t size = finish - start;
  message.data.resize(size);
  for (size_t i = 0; i < size; ++i) buffer.Read((unsigned char &)message.data[i]);
  finish += kFinishLength;
  if (!CHECK(buffer.Discard(finish) == finish, "Unable to discard bytes from ring buffer after parsing message", 0x84)) return false;
  if (message.data.size() == 0) {
    LOG(0x8d, "Target message is invalid (no bytes in internal buffer)");
    return false;
  }
  return true;
}
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message) {
  unsigned size = message.data.size();
  packet.resize(kStartLength + size + kFinishLength);
  unsigned char *to = &packet[0];
  memcpy(to, kStart, kStartLength);
  to += kStartLength;
  memcpy(to, &message.data[0], size);
  to += size;
  memcpy(to, kFinish, kFinishLength);
}
}
