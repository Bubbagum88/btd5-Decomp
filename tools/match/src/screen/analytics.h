// What the game reports to the analytics server (0x770158-0x771308). Class names are guesses.
#pragma once
#include <map>
#include <string>
#include "string_helper.h"

class CTrackingEvent {
public:
  CTrackingEvent(std::string name);         // 0x7711e0
  ~CTrackingEvent();                        // 0x7712a8
  CTrackingEvent &Add(const std::string &key, const std::string &value) {  // 0x38ec48
    values.insert(std::pair<std::string, std::string>(key, value));
    return *this;
  }
  template <class T> CTrackingEvent &Add(const std::string &key, T value);
  CTrackingEvent &Add(const std::string &key, int value) {  // 0x38eda0
    values.insert(std::pair<std::string, std::string>(key, StringHelper::Format("%d", value)));
    return *this;
  }
  CTrackingEvent &operator<<(int value);  // 0x427884, a value written as "%d"
  // Names and values in turn.
  CTrackingEvent &operator<<(const std::string &text) {  // 0x38e1b8
    if (wantsName) {
      key = text;
      wantsName = false;
    } else {
      values.insert(std::pair<std::string, std::string>(key, text));
      wantsName = true;
    }
    return *this;
  }
  bool wantsName;
  std::string key;                            // +0x8
  std::string name;                           // +0x20
  bool unknown38;
  long unknown40;
  std::string unknown48;
  std::map<std::string, std::string> values;  // +0x60
};
template <> inline CTrackingEvent &CTrackingEvent::Add(const std::string &key, unsigned value) {
  values.insert(std::pair<std::string, std::string>(key, StringHelper::Format("%u", value)));
  return *this;
}

class IAnalytics;
class IAnalytics;
class CTracking {
public:
  static CTracking *Get();                                                                  // 0x770200
  void AddBackend(IAnalytics *backend, std::string key, const struct SVersion &version, bool on);  // 0x770294, name is a guess
  void SetSessionID(int id);                                                                // 0x770ef8
  std::string GetDeviceID();                                                                // 0x770e68, name is a guess
  void Flush();                                                                             // 0x770868, name is a guess
  void Begin(std::string name, const std::map<std::string, std::string> &values);  // 0x7709dc, name is a guess
  void Log(std::string name, const std::map<std::string, std::string> &values);  // 0x770a50
  void Log(const std::string &name, const std::string &value);                            // 0x770ac4
  void Send(const CTrackingEvent &event, bool unknown2, int unknown3, int unknown4);          // 0x770b28
};
