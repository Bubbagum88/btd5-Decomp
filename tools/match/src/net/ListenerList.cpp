// The open ports of the newer connection code.
// NEAR  0x7d1bb8 _ZN13CListenerList3AddERP9CListenerS1_ (352 bytes, 356 in the game: it reads begin() again before it grows)
// MATCH 0x7d1d1c _ZN13CListenerList3GetEm
#include "listener.h"

void CListenerList::Add(CListener *&replaced, CListener *listener) {
  tConnectionHandle handle = listener->handle;
  replaced = NULL;
  for (std::vector<CListener *>::iterator it = listeners.begin(); it != listeners.end(); ++it) {
    if ((*it)->handle == handle) {
      replaced = *it;
      *it = listener;
      return;
    }
  }
  listeners.push_back(listener);
}
CListener *CListenerList::Get(tConnectionHandle handle) {
  for (std::vector<CListener *>::iterator it = listeners.begin(); it != listeners.end(); ++it) {
    if ((*it)->handle == handle) return *it;
  }
  return NULL;
}
