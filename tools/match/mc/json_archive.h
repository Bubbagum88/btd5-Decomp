// Reads JSON text straight into the game's types (`archive >> value`). Only what its callers need; names are ours.
#pragma once
#include <deque>
#include <exception>
#include <string>

struct JsonArchiveException : std::exception {
  virtual ~JsonArchiveException() throw();
};

class JsonInputArchive {
public:
  JsonInputArchive() : state(0) {}
  ~JsonInputArchive();                  // 0x66ff14
  void Open(const std::string &text);   // 0xbcd590

private:
  void *unused0;
  std::deque<char> a, b, c;             // +0x8, their element types aren't known
  void *unused98;
  std::deque<char> d;                   // +0xa0
  int state;                            // +0xd0
};
