// The game's logger. Names are ours.
#pragma once
#include <cstdarg>

class Logger {
public:
  static Logger &Get();                                                         // 0xbec934
  void Log(const char *file, const char *function, int line, const char *format, ...);  // 0xbeca2c
  void Trace(const char *text, va_list arguments);                               // 0x7d942c
};
