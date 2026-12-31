// An open port of the newer connection code.
// MATCH 0x7d1804 _GLOBAL__sub_I_Listener.cpp
// MATCH 0x7d1940 _ZNK9CListener10IsReliableEv
// MATCH 0x7d1948 _ZNK9CListener11GetProtocolEv
// MATCH 0x7d1950 _ZNK9CListener7GetHostEv
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "listener.h"

bool CListener::IsReliable() const { return reliable; }
CConnection::eProtocol CListener::GetProtocol() const { return protocol; }
const SNetworkHost &CListener::GetHost() const { return host; }
