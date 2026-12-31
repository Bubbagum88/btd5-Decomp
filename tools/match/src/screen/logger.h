// The game's logger. Names are ours.
#pragma once

class Logger {
public:
  static Logger &Get();                                                         // 0x7d90b8
  void Log(const char *file, const char *function, int line, const char *format, ...);  // 0x7d9204
};
