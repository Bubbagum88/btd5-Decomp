// The open connections of the newer co-op code. Class and RemoveConnection are named in the binary.
#pragma once
#include <map>
#include "connection.h"

class CConnectionMap {
public:
  typedef std::map<tConnectionHandle, CConnection *> tMap;
  // If the handle is taken, nothing changes and `existing` is the connection that has it.
  void AddConnection(CConnection *&existing, CConnection *connection);  // 0x76d4e0
  CConnection *GetConnection(tConnectionHandle handle);  // 0x76d640
  CConnection *GetConnection(const std::string &session);  // 0x76d688
  // The connection with the same session that this one replaces.
  CConnection *GetPrevious(CConnection *connection);  // 0x76d7b8
  void RemoveConnection(CConnection *connection);   // 0x76d904

  tMap connections;                                 // +0x0
};
