// The report of a failed check. Class and function names are in the binary.
#pragma once

class NKAssertReporter {
public:
  static NKAssertReporter &Instance();                                                       // 0x7d90b8
  void Report(const char *file, const char *function, int line, const char *format, ...);    // 0x7d9204
};
