// What the TCP and the UDP side share. All names are ours.
#pragma once
#include <boost/asio.hpp>
#include "transport.h"

namespace Transport {

struct Shared {
  static Shared *Get(Shared **shared);              // 0x86ecf0

  size_t references;                                // +0x0
  boost::asio::io_service service;                  // +0x8
  size_t connections, listeners, timers;            // +0x18, the last handles
};

const uint32_t kMagic = 0xbaadf00d;                 // the callbacks check for it, so a deleted one does no harm
template <typename T> inline bool IsValid(const T *data) { return data && data->magic == kMagic; }

}
