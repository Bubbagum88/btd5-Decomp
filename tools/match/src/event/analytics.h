// What the game reports to the analytics server (0x770158-0x771308). Class names are guesses.
#pragma once
#include <map>
#include <string>
#include "../ability/string_helper.h"

class CTrackingEvent {
public:
  CTrackingEvent(std::string name);         // 0x7711e0
  ~CTrackingEvent();                        // 0x7712a8
  CTrackingEvent &Add(const std::string &key, const std::string &value);    // 0x38ec48
  template <class T> CTrackingEvent &Add(const std::string &key, T value);  // 0x38eda0 for int
  // First a name, then its value.
  CTrackingEvent &operator<<(const std::string &text);                      // 0x38e1b8
  CTrackingEvent &operator<<(int number) {
    if (!named) {
      Add(key, StringHelper::Format("%d", number));
      named = true;
    } else {
      named = false;
      failed = true;
    }
    return *this;
  }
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
  static CTracking *Get();                                                                  // 0x770200
  std::string GetDeviceID();                                                                // 0x770e68
  void Send(const CTrackingEvent &event, bool unknown2, bool unknown3, int unknown4);       // 0x770b28
};
