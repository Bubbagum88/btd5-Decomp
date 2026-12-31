// The game's logger. Names are ours.
#pragma once

class Logger {
public:
  static Logger &Get();                                                         // 0xbec934
  void Log(const char *file, const char *function, int line, const char *format, ...);  // 0xbeca2c
};
