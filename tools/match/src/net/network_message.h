// What the phones of a co-op game send to each other. Class names are in the binary, member and method names are ours.
#pragma once
#include <string>
#include <vector>

static unsigned long s_messageCount;

class CNetworkMessage {
public:
  CNetworkMessage() : id(0), written(0), read(0), unknown30(0), failed(false), unknown39(false) { id = ++s_messageCount; }
  virtual ~CNetworkMessage() {}
  // Takes the bytes of another message and reads them.
  virtual bool Decode(const CNetworkMessage &message) { return true; }

  // A string: its length (four bytes), then its bytes.
  void Write(const std::string &text) {
    unsigned length = text.length();
    data.resize(data.size() + 4 + length);
    *(unsigned *)&data[written] = length;
    if (length) memcpy(&data[written + 4ul], text.data(), length);
    written += length + 4;
  }
  void Write(const std::string &a, const std::string &b) {
    Write(a);
    Write(b);
  }
  bool Read(std::string &text) {
    if (failed) return false;
    if (read + 4ul > data.size()) {
      failed = true;
      return false;
    }
    unsigned length = *(unsigned *)&data[read];
    read += 4;
    unsigned end = read + length;
    if (end > data.size() || end < read) {
      failed = true;
      return false;
    }
    text = std::string(&data[read], length);
    read = end;
    return true;
  }

  std::vector<char> data;                           // +0x8
  unsigned long id;                                 // +0x20
  unsigned written, read;                           // +0x28, where the next one goes and comes from
  unsigned long unknown30;
  bool failed, unknown39;                           // +0x38
};

namespace LegacyNet {
// An event of the game.
class CGameEventNetworkMessage : public CNetworkMessage {
public:
  CGameEventNetworkMessage(const std::string &p) {
    CNetworkMessage::Write("GE", p);
  }
  virtual bool Decode(const CNetworkMessage &message) {
    data = message.data;
    std::string kind;
    return Read(kind) && kind == "GE" && Read(payload);
  }
  std::string payload;                              // +0x40
};
}

class CLegacyNetConnectionManager {
public:
  class IConnectionDelegate;
};

// The queue that sends them.
class CLegacyNetworkQueue {
public:
  void Send(const CNetworkMessage &message);        // 0x7cb2e8
  void Disconnect(bool unknown);                    // 0x7cb2ac, name is a guess
  CLegacyNetConnectionManager::IConnectionDelegate *GetLegacyConnectionDelegate();  // 0x7cb374, in the binary
};
