// The newer connection code. Class and the names of its functions are in the binary where the comment says so.
#pragma once
#include "connection_delegate.h"
#include "connection_map.h"

class CConnectionManager {
public:
  // A connection has something to send (0) or to read (1).
  enum eTracking { kSending = 0, kReceiving = 1 };
  void TrackDelegate(tConnectionHandle handle, IConnectionDelegate *delegate, eTracking tracking);  // 0x765d38
  void RemoveDelegate(IConnectionDelegate *delegate);  // 0x7669d4
};
