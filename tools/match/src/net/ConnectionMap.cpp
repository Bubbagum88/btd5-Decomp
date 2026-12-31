// The open connections of the newer co-op code, by handle.
// MATCH 0x76d3a4 _GLOBAL__sub_I_ConnectionMap.cpp
// MATCH 0x76d4e0 _ZN14CConnectionMap13AddConnectionERP11CConnectionS1_
// MATCH 0x76d640 _ZN14CConnectionMap13GetConnectionEm
// MATCH 0x76d688 _ZN14CConnectionMap13GetConnectionERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x76d7b8 _ZN14CConnectionMap11GetPreviousEP11CConnection
// MATCH 0x76d904 _ZN14CConnectionMap16RemoveConnectionEP11CConnection
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "connection_map.h"

#define SOURCE "Networking/Core/ConnectionManager/Connection/ConnectionMap.cpp"

void CConnectionMap::AddConnection(CConnection *&existing, CConnection *connection) {
  existing = NULL;
  tConnectionHandle handle = connection->handle;
  tMap::iterator it = connections.find(handle);
  if (it != connections.end()) {
    existing = it->second;
    return;
  }
  connections[handle] = connection;
}
CConnection *CConnectionMap::GetConnection(tConnectionHandle handle) {
  tMap::iterator it = connections.find(handle);
  if (it == connections.end()) return NULL;
  return it->second;
}
CConnection *CConnectionMap::GetConnection(const std::string &session) {
  for (tMap::iterator it = connections.begin(); it != connections.end(); ++it) {
    if (it->second->session == session) return it->second;
  }
  return NULL;
}
CConnection *CConnectionMap::GetPrevious(CConnection *connection) {
  for (tMap::iterator it = connections.begin(); it != connections.end(); ++it) {
    CConnection *other = it->second;
    if (other != connection && other->session == connection->session && !other->garbage) return other;
  }
  return NULL;
}
void CConnectionMap::RemoveConnection(CConnection *connection) {
  tMap::iterator it = connections.find(connection->handle);
  if (it != connections.end() && it->second == connection) {
    connections.erase(it);
    return;
  }
  REPORT(0x52, "ERROR: Couldn't remove connection with ID %lu", connection->handle);
}
