// What the phones of a co-op game send to each other. Class names are in the binary, member and method names are ours.
#pragma once
#include <string>
#include <vector>

typedef unsigned long tConnectionHandle;

class CNetworkMessage {
public:
  CNetworkMessage() : id(0), written(0), read(0), time(0), failed(false), unknown39(false) { id = NextId(); }
  unsigned GetSize() const { return data.size(); }
  static unsigned long NextId() {
    static unsigned long count = 0;                 // 0xb84258, one for the whole game
    return ++count;
  }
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
  // A number, as it is in memory.
  template <class T> void Write(const T &value) {
    data.resize(data.size() + sizeof(T));
    memcpy(&data[written], &value, sizeof(T));
    written += sizeof(T);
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
    text = std::string((const char *)&data[read], length);
    read = end;
    return true;
  }
  template <class T> bool Read(T &value) {
    if (failed) return false;
    unsigned end = read + sizeof(T);
    if (end > data.size()) {
      failed = true;
      return false;
    }
    memcpy(&value, &data[read], sizeof(T));
    read = end;
    return true;
  }

  std::vector<unsigned char> data;                      // +0x8
  unsigned long id;                                 // +0x20
  unsigned written, read;                           // +0x28, where the next one goes and comes from
  unsigned long time;                               // +0x30, when it came in, in ms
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
