// Analytics events with named values, as other files see them. Names are ours.
#pragma once
#include <string>

class ReportEvent {
public:
  ReportEvent(const std::string &name);              // 0xb7f6d8
  ~ReportEvent();                                    // 0xb7f7b0
  ReportEvent &operator<<(const std::string &text);  // 0x691e34, a name or its value
  ReportEvent &operator<<(int value);                // 0x693278
  void *pad0[15];
};

class Reporter {
public:
  static Reporter *Get();                            // 0xb7e248
  void Send(ReportEvent &event, int, int, int);      // 0xb7ee5c
};
