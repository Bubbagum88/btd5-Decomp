// The reporter behind the asserts of the co-op code (0x7d90b8, 0x7d9204). Class name in the binary.
#pragma once

class NKAssertReporter {
public:
  static NKAssertReporter *Instance();              // 0x7d90b8
  void Report(const char *file, const char *function, int line, const char *format, ...);  // 0x7d9204
};
#define REPORT(line, ...) NKAssertReporter::Instance()->Report(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
