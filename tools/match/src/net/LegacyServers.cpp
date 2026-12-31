// The matchmaking server for each kind of phone.
// MATCH 0x7cac64 _GLOBAL__sub_I_LegacyServers.cpp
// MATCH 0x7cada0 _Z18GetMatchmakingHostv
// MATCH 0x7cae50 _Z18GetMatchmakingPortv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <string>

extern int gPlatform __attribute__((visibility("default")));

std::string GetMatchmakingHost() {
  switch (gPlatform) {
    case 0: return "battles-mobile.ninjakiwi.com";
    case 1: return "live.btd5mobile.ninjakiwi.com";
  }
  return "";
}

unsigned short GetMatchmakingPort() { return gPlatform == 0 ? 0x539 : gPlatform == 1 ? 0x921 : 0; }
