// The queue between the network thread and the game. Class and function names are in the binary.
#pragma once
#include "legacy_connection.h"

class CMessageQueue {
public:
  bool PushReceiveQueue(const tConnectionHandle handle, const CNetworkMessage &message);  // 0x7dc104
};
