// Which part of the game listens to which connection. All names are ours.
#pragma once
#include <vector>
#include <boost/unordered_map.hpp>
#include "connection_delegate.h"

class CListener;

class CDelegateMap {
public:
  // `replaced` tells whether another delegate had the connection. Its messages go to the new one.
  void SetDelegate(bool &replaced, IConnectionDelegate *delegate, tConnectionHandle handle);  // 0x7793c8
  void SetDelegate(IConnectionDelegate *delegate, CListener *listener);  // 0x77948c
  void Remove(tConnectionHandle handle);            // 0x779548
  void Remove(CListener *listener);                 // 0x779648
  IConnectionDelegate *GetDelegate(tConnectionHandle handle);  // 0x779770
  IConnectionDelegate *GetDelegate(CListener *listener);  // 0x7797e0
  void GetConnections(std::vector<tConnectionHandle> &handles, IConnectionDelegate *delegate);  // 0x779878
  void GetListeners(std::vector<CListener *> &found, IConnectionDelegate *delegate);  // 0x7799b8

  boost::unordered_map<tConnectionHandle, IConnectionDelegate *> connections;  // +0x0
  boost::unordered_map<CListener *, IConnectionDelegate *> listeners;  // +0x30
};
