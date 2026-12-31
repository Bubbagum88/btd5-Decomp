// BTD5
// MATCH 0x7d91a8 _ZNSt6__ndk110__list_impIP15IAssertListenerNS_9allocatorIS2_EEED2Ev
// MATCH 0x7d90b8 _ZN16NKAssertReporter8InstanceEv
// MATCH 0x7d9114 _ZN16NKAssertReporterC2Ev
// MATCH 0x7d9204 _ZN16NKAssertReporter6ReportEPKcS1_iS1_z
// MATCH 0x7d9268 _ZN16NKAssertReporter7ReportVEPKcS1_iS1_St9__va_list
// MATCH 0x7d942c _ZN16NKAssertReporter4LogVEPKcSt9__va_list
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <cstdio>
#include <cstring>
#include <boost/thread/locks.hpp>
#include "analytics.h"
#include "assert_reporter.h"

static char message[0x5000];
static char line_text[0x5000];

NKAssertReporter *NKAssertReporter::instance = 0;

NKAssertReporter &NKAssertReporter::Instance() {
  if (!instance) instance = new NKAssertReporter;
  return *instance;
}

NKAssertReporter::NKAssertReporter() : mutex(new boost::mutex) {}

void NKAssertReporter::Report(const char *file, const char *function, int line, const char *format, ...) {
  if (format) {
    va_list args;
    va_start(args, format);
    ReportV(file, function, line, format, args);
    va_end(args);
  }
}

static int AfterLastSlash(const char *path) {
  int i = (int)strlen(path);
  while (i >= 0) {
    if (path[i] == '/') return i + 1;
    --i;
  }
  return i;
}

void NKAssertReporter::ReportV(const char *file, const char *function, int line, const char *format, va_list args) {
  boost::unique_lock<boost::mutex> lock(*mutex);
  if (format) {
    vsnprintf(message, 0x4ffe, format, args);
    message[0x4fff] = 0;
    const char *name = file + AfterLastSlash(file);
    sprintf(line_text, ">> %s:%d %s %s", name, line, function, message);
    for (std::list<IAssertListener *>::iterator i = listeners.begin(); i != listeners.end(); ++i) (*i)->Text(line_text);
    DGAnalytics::Get()->Log("ERROR: %s(%d) %s %s", name, line, function, message);
  }
}

void NKAssertReporter::LogV(const char *format, va_list args) {
  static char text[0x5000] = " > ";
  if (format && *format) {
    boost::unique_lock<boost::mutex> lock(*mutex);
    vsnprintf(text + 3, 0x4ffd, format, args);
    text[0x4fff] = 0;
    for (std::list<IAssertListener *>::iterator i = listeners.begin(); i != listeners.end(); ++i) (*i)->Text(text);
  }
}
