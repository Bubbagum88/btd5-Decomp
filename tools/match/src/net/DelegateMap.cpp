// Which part of the game listens to which connection.
// MATCH 0x77928c _GLOBAL__sub_I_DelegateMap.cpp
// MATCH 0x7793c8 _ZN12CDelegateMap11SetDelegateERbP19IConnectionDelegatem
// MATCH 0x77948c _ZN12CDelegateMap11SetDelegateEP19IConnectionDelegateP9CListener
// MATCH 0x779548 _ZN12CDelegateMap6RemoveEm
// MATCH 0x779648 _ZN12CDelegateMap6RemoveEP9CListener
// MATCH 0x779770 _ZN12CDelegateMap11GetDelegateEm
// MATCH 0x7797e0 _ZN12CDelegateMap11GetDelegateEP9CListener
// MATCH 0x779878 _ZN12CDelegateMap14GetConnectionsERNSt6__ndk16vectorImNS0_9allocatorImEEEEP19IConnectionDelegate
// MATCH 0x7799b8 _ZN12CDelegateMap12GetListenersERNSt6__ndk16vectorIP9CListenerNS0_9allocatorIS3_EEEEP19IConnectionDelegate
// MATCH 0x779af8 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKmP19IConnectionDelegateEEEEmS9_NS_4hashImEENS4_8equal_toImEEEEEixERS7_
// MATCH 0x779c2c _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKmP19IConnectionDelegateEEEEmS9_NS_4hashImEENS4_8equal_toImEEEEE18reserve_for_insertEm
// MATCH 0x779e00 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKmP19IConnectionDelegateEEEEmS9_NS_4hashImEENS4_8equal_toImEEEEE11rehash_implEm
// MATCH 0x779f30 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKP9CListenerP19IConnectionDelegateEEEES8_SB_NS_4hashIS8_EENS4_8equal_toIS8_EEEEEixERS9_
// MATCH 0x77a094 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKP9CListenerP19IConnectionDelegateEEEES8_SB_NS_4hashIS8_EENS4_8equal_toIS8_EEEEE18reserve_for_insertEm
// MATCH 0x77a254 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKP9CListenerP19IConnectionDelegateEEEES8_SB_NS_4hashIS8_EENS4_8equal_toIS8_EEEEE11rehash_implEm
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "delegate_map.h"

void CDelegateMap::SetDelegate(bool &replaced, IConnectionDelegate *delegate, tConnectionHandle handle) {
  replaced = false;
  boost::unordered_map<tConnectionHandle, IConnectionDelegate *>::iterator it = connections.find(handle);
  if (it != connections.end()) {
    it->second->TransferConnection(delegate, handle);
    replaced = true;
    it->second = delegate;
    return;
  }
  connections[handle] = delegate;
}
void CDelegateMap::SetDelegate(IConnectionDelegate *delegate, CListener *listener) {
  boost::unordered_map<CListener *, IConnectionDelegate *>::iterator it = listeners.find(listener);
  if (it != listeners.end()) {
    it->second = delegate;
    return;
  }
  listeners[listener] = delegate;
}
void CDelegateMap::Remove(tConnectionHandle handle) {
  boost::unordered_map<tConnectionHandle, IConnectionDelegate *>::iterator it = connections.find(handle);
  if (it != connections.end()) connections.erase(it);
}
void CDelegateMap::Remove(CListener *listener) {
  boost::unordered_map<CListener *, IConnectionDelegate *>::iterator it = listeners.find(listener);
  if (it != listeners.end()) listeners.erase(it);
}
IConnectionDelegate *CDelegateMap::GetDelegate(tConnectionHandle handle) {
  boost::unordered_map<tConnectionHandle, IConnectionDelegate *>::iterator it = connections.find(handle);
  if (it == connections.end()) return NULL;
  return it->second;
}
IConnectionDelegate *CDelegateMap::GetDelegate(CListener *listener) {
  boost::unordered_map<CListener *, IConnectionDelegate *>::iterator it = listeners.find(listener);
  if (it == listeners.end()) return NULL;
  return it->second;
}
void CDelegateMap::GetConnections(std::vector<tConnectionHandle> &handles, IConnectionDelegate *delegate) {
  for (boost::unordered_map<tConnectionHandle, IConnectionDelegate *>::iterator it = connections.begin(); it != connections.end(); ++it) {
    if (it->second == delegate) handles.push_back(it->first);
  }
}
void CDelegateMap::GetListeners(std::vector<CListener *> &found, IConnectionDelegate *delegate) {
  for (boost::unordered_map<CListener *, IConnectionDelegate *>::iterator it = listeners.begin(); it != listeners.end(); ++it) {
    if (it->second == delegate) found.push_back(it->first);
  }
}
