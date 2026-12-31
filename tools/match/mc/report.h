// Analytics events with named values, as other files see them. Names are ours.
#pragma once
#include <map>
#include <string>
#include "string_helper.h"

class ReportEvent {
public:
  ReportEvent(const std::string &name);              // 0xb7f6d8
  ~ReportEvent();                                    // 0xb7f7b0
  ReportEvent &operator<<(const std::string &text);  // 0x691e34, a name or its value
  ReportEvent &operator<<(int value);                // 0x693278
  ReportEvent &Add(const std::string &name, int value) {   // 0x8a8d7c
    values.insert(std::make_pair(name, StringHelper::Format(std::string("%d"), value)));
    return *this;
  }
  ReportEvent &With(const std::string &name, const std::string &value) {
    values.insert(std::make_pair(name, value));
    return *this;
  }
  void *pad0[12];
  std::map<std::string, std::string> values;         // +0x60
};

class Reporter {
public:
  static Reporter *Get();                            // 0xb7e248
  void SetFlag(const std::string &name, const std::string &value);   // 0xb7edfc, for crash reports; a guess
  void SendDetails(const std::string &name, const std::map<std::string, std::string> &details);  // 0xb7ed8c
  void Send(ReportEvent &event, int, int, int);      // 0xb7ee5c
};
