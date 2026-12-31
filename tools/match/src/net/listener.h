// An open port of the newer connection code, and the list of them. All names are ours.
#pragma once
#include <vector>
#include "connection.h"

class CListener {
public:
  bool IsReliable() const;                          // 0x7d1940
  CConnection::eProtocol GetProtocol() const;       // 0x7d1948
  const SNetworkHost &GetHost() const;              // 0x7d1950

  int unknown0;                                     // +0x0
  tConnectionHandle handle;                         // +0x8
  Transport::Listener transport;                    // +0x10
  bool reliable;                                    // +0x20
  SNetworkHost host;                                // +0x28
  CConnection::eProtocol protocol;                  // +0x60
};

class CListenerList {
public:
  // If the handle is taken, the new listener takes its place and `replaced` is the old one.
  void Add(CListener *&replaced, CListener *listener);  // 0x7d1bb8
  CListener *Get(tConnectionHandle handle);         // 0x7d1d1c

  std::vector<CListener *> listeners;               // +0x0
};
