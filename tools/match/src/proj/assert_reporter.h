// Where failed asserts and engine log lines go. The class name NKAssertReporter is ours; `_NKAssert`,
// its file and its signature are in the binary.
#pragma once
#include <cstdarg>
#include <list>
#include <boost/thread/mutex.hpp>

class IAssertListener {
public:
  virtual ~IAssertListener() {}
  virtual void Unknown10() = 0;
  virtual void Unknown18() = 0;
  virtual void Text(const char *text) = 0;
};

class NKAssertReporter {
public:
  static NKAssertReporter &Instance();                                                             // 0x7d90b8
  void Report(const char *file, const char *function, int line, const char *format, ...);          // 0x7d9204
  void ReportV(const char *file, const char *function, int line, const char *format, va_list args);  // 0x7d9268
  void LogV(const char *format, va_list args);                                                     // 0x7d942c

private:
  NKAssertReporter();  // 0x7d9114

  std::list<IAssertListener *> listeners;
  boost::mutex *mutex;  // +0x18

  static NKAssertReporter *instance;
};
