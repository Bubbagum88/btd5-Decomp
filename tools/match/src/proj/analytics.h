// What the game reports to the analytics server (0x770158-0x771308). Class names are guesses.
#pragma once
#include <map>
#include <string>

class CTrackingEvent {
public:
  CTrackingEvent(std::string name);                     // 0x7711e0
  ~CTrackingEvent();                                    // 0x7712a8
  // First a name, then its value.
  CTrackingEvent &operator<<(const std::string &text);  // 0x38e1b8

private:
  bool named;                                 // false after a name
  std::string key;                            // +0x8
  std::string name;                           // +0x20
  bool failed;                                // +0x38
  long unknown40;
  std::string unknown48;
  std::map<std::string, std::string> values;  // +0x60
};

class CTracking {
public:
  static CTracking *Get();                                                           // 0x770200
  void Send(const CTrackingEvent &event, bool unknown2, int unknown3, int unknown4);  // 0x770b28
};
