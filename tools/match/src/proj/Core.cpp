// BTD5
// MATCH 0x76ea88 _GLOBAL__sub_I_Core.cpp
// MATCH 0x76ec9c _ZN5CCore11SetThreadIDE9THREAD_ID
// MATCH 0x76ed34 _ZN5CCore12ForgetThreadEv
// MATCH 0x76ee1c _ZN5CCore8IsThreadE9THREAD_ID
//
// The threads of the game. CCore, SetThreadID and THREAD_ID are in the binary, the other names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <boost/thread/lock_guard.hpp>
#include <boost/thread/mutex.hpp>
#include <pthread.h>

bool LogProblem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920
#define CHECK(condition, text) ((condition) || LogProblem(0, text, "Platform/Shared/Core.cpp", __PRETTY_FUNCTION__, __LINE__))

enum THREAD_ID { NO_THREAD = -1, THREAD_COUNT = 6 };

struct SThreads {
  SThreads() {
    for (int i = 0; i < THREAD_COUNT; ++i) ids[i] = 0;
  }
  pthread_t &operator[](int i) { return ids[i]; }
  pthread_t ids[THREAD_COUNT];
};

static boost::mutex mutex;
static SThreads threads;

class CCore {
public:
  static void SetThreadID(THREAD_ID id);  // 0x76ec9c
  static void ForgetThread();             // 0x76ed34
  static bool IsThread(THREAD_ID id);     // 0x76ee1c

private:
  static THREAD_ID Find() {
    pthread_t self = pthread_self();
    for (int i = 0; i < THREAD_COUNT; ++i) {
      if (threads[i] == self) return (THREAD_ID)i;
    }
    return NO_THREAD;
  }
};

void CCore::SetThreadID(THREAD_ID id) {
#line 33
  if (CHECK(id >= 0 && id < THREAD_COUNT, "Trying to set invalid thread ID")) {
    boost::unique_lock<boost::mutex> lock(mutex);
    threads[id] = pthread_self();
  }
}

void CCore::ForgetThread() {
  boost::unique_lock<boost::mutex> lock(mutex);
  THREAD_ID id = Find();
  if (id != NO_THREAD) threads[id] = 0;
}

bool CCore::IsThread(THREAD_ID id) { return Find() == id; }
