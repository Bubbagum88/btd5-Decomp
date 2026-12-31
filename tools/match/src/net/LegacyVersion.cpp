// What kind of phone and which version of the game: the matchmaking server pairs equal versions only.
// MATCH 0x7bda64 _GLOBAL__sub_I_LegacyVersion.cpp
// MATCH 0x7bda14 _Z11GetPlatformv
// MATCH 0x7bda3c _Z14GetGameVersionv
#include <boost/system/error_code.hpp>
#include "legacy_messages.h"

extern int gPlatform __attribute__((visibility("default")));
extern int gVersion __attribute__((visibility("default")));  // 0xbe87a4

int GetPlatform() { return gPlatform == 0 ? 7 : gPlatform == 1 ? 3 : 0; }
int GetGameVersion() { return gVersion == 0 ? 0x25 : gVersion == 1 ? 8 : 0; }
