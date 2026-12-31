// BTD5
// MATCH 0x7a4b74 __cxx_global_array_dtor
// MATCH 0x7a4c98 _GLOBAL__sub_I_Screen.cpp
// MATCH 0x7a4dd4 _Z16GetPlatformNamesPvRNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES7_
// MATCH 0x7a4e2c _ZN7CScreen8InstanceEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "screen.h"

static CScreen *screen;                    // 0xbe7bf0

// Names of the platform and its store. The callers aren't known, so the first parameter could be anything.
void GetPlatformNames(void *, std::string &platform, std::string &store) {
  platform = "";
  store = "";
  platform = "android";
  store = "google";
}

CScreen *CScreen::Instance() {
  if (!screen) screen = new CScreen;
  return screen;
}
