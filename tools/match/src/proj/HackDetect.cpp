// BTD5
// MATCH 0x76efc4 __cxx_global_array_dtor
// MATCH 0x76f0e8 __cxx_global_array_dtor.23
// MATCH 0x76f498 _GLOBAL__sub_I_HackDetect.cpp
// MATCH 0x76f9e4 _ZN10HackDetect6ReportERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x76fb40 _ZN19CEvent_HackDetectedD2Ev
// MATCH 0x76fb80 _ZN19CEvent_HackDetectedD0Ev
// Reports a detected hack as an event, at most three times. CEvent_HackDetected is in the binary; the other names
// are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <string>
#include "events.h"

class CEvent_HackDetected : public IEvent {
public:
  CEvent_HackDetected(std::string what, std::string where) : kind(8), what(what), where(where) {}
  virtual ~CEvent_HackDetected() {}

  int kind;           // +0x8
  std::string what;   // +0x10
  std::string where;  // +0x28
};

struct HackDetect {
  static void Report(const std::string &what);  // 0x76f9e4

  static CEventManager *events;  // 0xbe3f50
  static unsigned reports;       // 0xbe3f58
};
CEventManager *HackDetect::events;
unsigned HackDetect::reports;

void HackDetect::Report(const std::string &what) {
  if (reports < 3 && events) {
    events->Post(new CEvent_HackDetected(what, "unknown"));
    ++reports;
  }
}
