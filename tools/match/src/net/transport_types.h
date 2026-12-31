// The handles of the transport layer.
#pragma once
#include "network_message.h"

namespace Transport {

// What the transport calls the things it made: a number and its own data.
struct Connection {
  tConnectionHandle handle;                         // +0x0
  void *data;                                       // +0x8
};
struct Listener {
  tConnectionHandle handle;
  void *data;
};

}
