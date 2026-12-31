// The second packing of co-op messages, and the third, which numbers them and can start a lost connection again.
// MATCH 0x807bf8 _GLOBAL__sub_I_NKMulti.cpp
// MATCH 0x807d58 _ZN7NKMulti2V117DecodeNextMessageEPhjRmR15CNetworkMessage
// MATCH 0x808140 _ZN7NKMulti2V14DumpEPKhm
// MATCH 0x808320 _ZN7NKMulti2V117DecodeNextMessageER11CRingBufferIhLm65535EER15CNetworkMessage
// MATCH 0x8088c4 _ZN11CRingBufferIhLm65535EE4SeekEm
// MATCH 0x80892c _ZN7NKMulti2V14DumpER11CRingBufferIhLm65535EE
// MATCH 0x808b90 _ZN11CRingBufferIhLm65535EE7DiscardEm
// MATCH 0x808c48 _ZN7NKMulti2V16EncodeERNSt6__ndk16vectorIhNS1_9allocatorIhEEEERK15CNetworkMessage
// MATCH 0x808f24 _ZN7NKMulti2V24ReadERjR11CRingBufferIhLm65535EE
// MATCH 0x808d9c _ZN7NKMulti2V24ReadERtR11CRingBufferIhLm65535EE
// MATCH 0x808f9c _ZN7NKMulti2V24ReadERNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEjR11CRingBufferIhLm65535EE
// NEAR  0x8090e4 _ZN7NKMulti2V216DecodeNextPacketERNS0_7SPacketER11CRingBufferIhLm65535EE
// MATCH 0x809980 _ZN7NKMulti2V215EncodeHandshakeERNSt6__ndk16vectorIhNS1_9allocatorIhEEEERKNS1_12basic_stringIcNS1_11char_traitsIcEENS3_IcEEEEjjj
// MATCH 0x809c2c _ZN7NKMulti2V212EncodeHangUpERNSt6__ndk16vectorIhNS1_9allocatorIhEEEEjj
// MATCH 0x809d4c _ZN7NKMulti2V217EncodeAcknowledgeERNSt6__ndk16vectorIhNS1_9allocatorIhEEEEj
// MATCH 0x809e64 _ZN7NKMulti2V213EncodeMessageERNSt6__ndk16vectorIhNS1_9allocatorIhEEEEjjRK15CNetworkMessage
// MATCH 0x809fbc _ZN7NKMulti2V216EncodeUnreliableERNSt6__ndk16vectorIhNS1_9allocatorIhEEEERK15CNetworkMessage
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <sstream>
#include "packets.h"
#include "../ability/logger.h"

#define SOURCE "Networking/Protocols/Realtime/NKMulti/NKMulti.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
#define CHECK(condition, message, line) ((condition) || AssertFailed(0, message, SOURCE, __PRETTY_FUNCTION__, line))

namespace NKMulti {
extern const unsigned char kStart[5] = {'N', 'K', 'M', 'l', 't'};
extern const unsigned char kFinish[2] = {'F', 'n'};
static const unsigned kMaxLength = 0x8000;
namespace V1 {
uint8_t kVersion = 1;                               // 0xb6f6e0

inline std::string Dump(const uint8_t *data, size_t size) {
  std::stringstream text;
  text << std::hex;
  for (uint32_t i = 0; i < size; ++i) text << data[i] << " ";
  return text.str();
}
bool DecodeNextMessage(uint8_t *buffer, uint32_t bufferSize, size_t &used, CNetworkMessage &message) {
  size_t size = used;
  if (size < 10) return false;
  if (size > bufferSize) {
    LOG(0x6b, "Packet buffer index has overrun the buffer's maximum size (index: %u, size: %u)", used, bufferSize);
    used = 0;
    return false;
  }
  uint8_t *end = buffer + size;
  uint8_t *start = buffer;
  for (ptrdiff_t i = 0; i < (ptrdiff_t)size; ++i, ++start)
    if (memcmp(start, kStart, sizeof(kStart)) == 0) break;
  if (start == end) return false;
  if (start + 6 > end) return false;
  uint8_t version = start[5];
  if (version != kVersion) {
    LOG(0x95, "Received message with wrong version code (expected %d, received %d)", kVersion, version);
    LOG(0x96, "Dropping buffered data: %s", Dump(buffer, used).c_str());
    used = 0;
    return false;
  }
  uint8_t *data = start + 8;
  if (data > end) return false;
  uint16_t length = *(uint16_t *)(start + 6);
  if (length == 0) {
    LOG(0xa9, "Data length of 0 is not supported");
    used = 0;
    return false;
  }
  if (length > kMaxLength) {
    LOG(0xb0, "Specified length is larger than maximum (length: %u, maximum: %u)", length, kMaxLength);
    LOG(0xb1, "Dropping buffered data: %s", Dump(buffer, used).c_str());
    used = 0;
    return false;
  }
  uint8_t *finish = data + length;
  if (finish > end) return false;
  if (finish + 2 > end) return false;
  if (memcmp(finish, kFinish, sizeof(kFinish)) != 0) {
    LOG(0xd4, "Finish code not present after specified data length (%u)", length);
    LOG(0xd5, "Dropping buffered data: %s", Dump(buffer, used).c_str());
    used = 0;
    return false;
  }
  message.data.resize(length);
  memcpy(&message.data[0], data, length);
  size_t done = (start - buffer) + length + 10;
  used = size - done;
  memmove(buffer, buffer + done, size - done);
  if (message.data.size() == 0) {
    LOG(0xf3, "## NKMulti - Target message is invalid (no bytes in internal buffer)");
    return false;
  }
  return true;
}
inline std::string Dump(tPacketReceiveBuffer &buffer) {
  std::stringstream text;
  text << std::hex;
  for (uint32_t i = 0; i < buffer.GetLength(); ++i) {
    uint8_t value;
    buffer.Read(value);
    uint8_t shown = value;
    text << shown << " ";
  }
  buffer.Rewind();
  return text.str();
}
bool DecodeNextMessage(tPacketReceiveBuffer &buffer, CNetworkMessage &message) {
  if (buffer.GetLength() < 10) return false;
  size_t before = buffer.GetPosition();
  size_t total = buffer.GetLength();
  size_t start = buffer.Search(kStart, sizeof(kStart));
  if (start == total) return false;
  if (start + 6 > total) return false;
  buffer.Seek(start + 5);
  uint8_t version;
  buffer.Read(version);
  if (version != kVersion) {
    LOG(0x142, "Received message with wrong version code (expected %d, received %d)", kVersion, version);
    LOG(0x143, "Dropping buffered data: %s", Dump(buffer).c_str());
    buffer.Clear();
    return false;
  }
  size_t data = start + 8;
  if (data > total) {
    buffer.Seek(before);
    return false;
  }
  buffer.Seek(start + 6);
  uint8_t low, high;
  buffer.Read(low);
  buffer.Read(high);
  uint16_t length = low | high << 8;
  if (length == 0) {
    LOG(0x164, "## NKMulti - Data length of 0 is not supported");
    buffer.Clear();
    return false;
  }
  if (length > kMaxLength) {
    LOG(0x16b, "## NKMulti - Specified length is larger than maximum (length: %u, maximum: %u)", length, kMaxLength);
    LOG(0x16c, "## NKMulti - Dropping buffered data: %s", Dump(buffer).c_str());
    buffer.Clear();
    return false;
  }
  size_t finish = data + length;
  size_t end = finish + 2;
  if (end > total) {
    buffer.Seek(before);
    return false;
  }
  if (buffer.Search(kFinish, sizeof(kFinish)) != finish) {
    LOG(0x183, "Finish code not present after specified data length (%u)", length);
    LOG(0x184, "Dropping buffered data: %s", Dump(buffer).c_str());
    buffer.Clear();
    return false;
  }
  buffer.Seek(data);
  message.data.resize(length);
  for (size_t i = 0; i < length; ++i) buffer.Read((uint8_t &)message.data[i]);
  if (!CHECK(buffer.Discard(end) == end, "Unable to discard bytes from ring buffer after parsing message", 0x1a5)) return false;
  if (message.data.size() == 0) {
    LOG(0x1b1, "## NKMulti - Target message is invalid (no bytes in internal buffer)");
    return false;
  }
  return true;
}
void Encode(std::vector<unsigned char> &packet, const CNetworkMessage &message) {
  uint16_t length = message.data.size();
  packet.resize(length + 10ul);
  uint8_t *to = &packet[0];
  memcpy(to, kStart, sizeof(kStart));
  to[5] = kVersion;
  *(uint16_t *)(to + 6) = length;
  to += 8;
  memcpy(to, &message.data[0], length);
  memcpy(to + length, kFinish, sizeof(kFinish));
}
}
namespace V2 {
uint8_t kVersion = 2;                               // 0xb6f6e4

SReadResult Read(uint16_t &value, tPacketReceiveBuffer &buffer) {
  uint8_t low, high;
  SReadResult result = buffer.ReadChecked(low);
  if (result.state == kReadAll) {
    result = buffer.ReadChecked(high);
    if (result.state == kReadAll) value = high << 8 | low;
  }
  return result;
}
SReadResult Read(uint32_t &value, tPacketReceiveBuffer &buffer) {
  uint16_t low, high;
  SReadResult result = Read(low, buffer);
  if (result.state == kReadAll) {
    result = Read(high, buffer);
    if (result.state == kReadAll) value = high << 16 | low;
  }
  return result;
}
SReadResult Read(std::string &text, uint32_t length, tPacketReceiveBuffer &buffer) {
  SReadResult result;
  text.resize(length, 0);
  for (size_t i = 0; i < length; ++i) {
    uint8_t value;
    result = buffer.ReadChecked(value);
    if (result.state != kReadAll) break;
    text[i] = value;
  }
  return result;
}
#define STOP_UNLESS_READ(result, wait) \
  if (result.state != kReadAll) {      \
    if (result.state == wait)          \
      buffer.Seek(before);             \
    else                               \
      buffer.Clear();                  \
    return false;                      \
  }
bool DecodeNextPacket(SPacket &packet, tPacketReceiveBuffer &buffer) {
  size_t before = buffer.GetPosition();
  size_t total = buffer.GetLength();
  if (total < 5) return false;
  size_t start = buffer.Search(kStart, sizeof(kStart));
  if (start == total)
    buffer.Discard(total - 6);
  else
    buffer.Seek(start + 5);
  if (start == total) return false;
  std::string session;
  uint8_t flags;
  if (!buffer.Read(flags)) {
    buffer.Seek(before);
    return false;
  }
  bool reliable = true;
  bool reconnect = false;
  int type = kHangUp;
  switch (flags & 3) {
    case kHandshake: {
      uint8_t version;
      if (!buffer.Read(version)) {
        buffer.Seek(before);
        return false;
      }
      if (version != kVersion) {
        LOG(0x30c, "## NKMulti - Received message with wrong version code (expected %d, received %d)", kVersion, version);
        buffer.Clear();
        return false;
      }
      uint16_t length = 0;
      SReadResult result = Read(length, buffer);
      STOP_UNLESS_READ(result, kReadEmpty)
      if (length > 0x200) {
        LOG(0x32b, "## NKMulti - Session ID length is too large: %u (expected < %u)", length, 0x200);
        buffer.Clear();
        return false;
      }
      result = Read(session, length, buffer);
      STOP_UNLESS_READ(result, kReadEmpty)
      type = kHandshake;
      reconnect = flags >> 4 & 1;
      break;
    }
    case kHangUp: break;
    case kMessage: type = kMessage; reliable = (flags & 0x10) == 0; break;
    case kAcknowledge: type = kAcknowledge; break;
    default: return false;
  }
  uint32_t sequence = 0, acknowledged = 0;
  if (type == kAcknowledge || (reliable && !reconnect)) {
    if (type != kAcknowledge) {
      SReadResult result = Read(sequence, buffer);
      STOP_UNLESS_READ(result, kReadPartial)
    }
    SReadResult result = Read(acknowledged, buffer);
    STOP_UNLESS_READ(result, kReadPartial)
  }
  if (type == kMessage) {
    uint16_t length;
    SReadResult result = Read(length, buffer);
    STOP_UNLESS_READ(result, kReadPartial)
    if (length == 0) {
      LOG(0x3a3, "Data length of 0 is not supported");
      buffer.Clear();
      return false;
    }
    if (length > kMaxLength) {
      LOG(0x3aa, "Specified length is larger than maximum (length: %u, maximum: %u)", length, kMaxLength);
      LOG(0x3ab, "Dropping buffered data: %s", V1::Dump(buffer).c_str());
      buffer.Clear();
      return false;
    }
    size_t size = length;
    packet.message.data.resize(size);
    for (size_t i = 0; i < length; ++i) buffer.Read((uint8_t &)packet.message.data[i]);
  }
  size_t done = buffer.GetPosition();
  size_t discarded = buffer.Discard(done);
  if (!CHECK(discarded == done, "Unable to discard bytes from ring buffer after parsing message", 0x3cb)) return false;
  if (type == kMessage && packet.message.data.size() == 0) {
    LOG(0x3d7, "## NKMulti - Target message is invalid (no bytes in internal buffer)");
    return false;
  }
  packet.type = type;
  packet.session = session;
  packet.reconnect = reconnect;
  packet.reliable = reliable;
  packet.sequence = sequence;
  packet.acknowledged = acknowledged;
  return true;
}
void EncodeHandshake(std::vector<unsigned char> &packet, const std::string &session, unsigned reconnect, uint32_t sequence, uint32_t acknowledged) {
  uint16_t length = session.length();
  if (reconnect == 1) {
    packet.resize(length + 9ul);
    uint8_t *to = &packet[0];
    memcpy(to, kStart, sizeof(kStart));
    to[5] = kHandshake | 0x10;
    to[6] = kVersion;
    *(uint16_t *)(to + 7) = length;
    memcpy(to + 9, session.data(), length);
  } else {
    packet.resize(length + 17ul);
    uint8_t *to = &packet[0];
    memcpy(to, kStart, sizeof(kStart));
    to[5] = kHandshake;
    to[6] = kVersion;
    *(uint16_t *)(to + 7) = length;
    to += 9;
    memcpy(to, session.data(), length);
    to += length;
    *(uint32_t *)to = sequence;
    *(uint32_t *)(to + 4) = acknowledged;
  }
}
void EncodeHangUp(std::vector<unsigned char> &packet, uint32_t sequence, uint32_t acknowledged) {
  packet.resize(14);
  uint8_t *to = &packet[0];
  memcpy(to, kStart, sizeof(kStart));
  to[5] = kHangUp;
  *(uint32_t *)(to + 6) = sequence;
  *(uint32_t *)(to + 10) = acknowledged;
}
void EncodeAcknowledge(std::vector<unsigned char> &packet, uint32_t acknowledged) {
  packet.resize(10);
  uint8_t *to = &packet[0];
  memcpy(to, kStart, sizeof(kStart));
  to[5] = kAcknowledge;
  *(uint32_t *)(to + 6) = acknowledged;
}
void EncodeMessage(std::vector<unsigned char> &packet, uint32_t sequence, uint32_t acknowledged, const CNetworkMessage &message) {
  uint16_t length = message.data.size();
  packet.resize(length + 16ul);
  uint8_t *to = &packet[0];
  memcpy(to, kStart, sizeof(kStart));
  to[5] = kMessage;
  *(uint32_t *)(to + 6) = sequence;
  *(uint32_t *)(to + 10) = acknowledged;
  *(uint16_t *)(to + 14) = length;
  memcpy(to + 16, &message.data[0], length);
}
void EncodeUnreliable(std::vector<unsigned char> &packet, const CNetworkMessage &message) {
  uint16_t length = message.data.size();
  packet.resize(length + 8ul);
  uint8_t *to = &packet[0];
  memcpy(to, kStart, sizeof(kStart));
  to[5] = kMessage | 0x10;
  *(uint16_t *)(to + 6) = length;
  memcpy(to + 8, &message.data[0], length);
}
}
}
