// What the managers of the seasonal events use. Class names are in the binary, member names are ours.
#pragma once
#include <string>
#include "../ability/bloon.h"
#include "../ability/events.h"
#include "json_read.h"
#include "profile.h"
#include "boss_manager.h"

// Settings that the server sends for this version of the app.
class NKSKUSettings {
public:
  static NKSKUSettings *Get();                       // 0x80b760
  json_spirit::mValue GetValue(const std::string &name, bool inherit);  // 0x80b774
};
struct CBossUpdatedEvent : IEvent {};               // in the binary
