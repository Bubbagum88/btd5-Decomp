// What CApp calls of the newer co-op code's connection manager. The whole class is in ../net/connection_manager.h,
// whose includes declare the bloon types a second time next to this folder's copies (events.h, vec2.h, http.h),
// so only its size and the calls made from here are repeated.
#pragma once
#include <memory>

class CDebugStream;
class CEventManager;

class CConnectionManager : public std::enable_shared_from_this<CConnectionManager> {
 public:
  CConnectionManager(CEventManager *events, CDebugStream *stream);  // 0x764ff0
  ~CConnectionManager();                                           // 0x76572c
  void SetReceiveOnNetworkThread(bool receive);                    // 0x765d30
  void FlushReceiving();                                           // 0x766ec8
  void Lock();                                                     // 0x76701c
  void Unlock();                                                   // 0x7670ec
  void StartNetworkThread();                                       // 0x767124
  void StopNetworkThread();                                        // 0x7675a0

 private:
  long long mState[104];  // the rest of its 848 bytes
};
static_assert(sizeof(CConnectionManager) == 848, "size in ../net/connection_manager.h");
