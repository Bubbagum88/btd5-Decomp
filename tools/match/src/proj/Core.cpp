// BTD5
// MATCH 0x76e964 __cxx_global_array_dtor
// MATCH 0x361b8c _ZN5boost16exception_detail20copy_boost_exceptionEPNS_9exceptionEPKS1_
// MATCH 0x36205c _ZN5boost16exception_detail10clone_baseD2Ev
// MATCH 0x362060 _ZN5boost16exception_detail10clone_baseD0Ev
// MATCH 0x3a3cac _ZNK5boost6system12system_error4whatEv
// MATCH 0x3a73c0 _ZN5boost6system12system_errorD0Ev
// MATCH 0x3a7544 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a75a8 _ZN5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED2Ev
// MATCH 0x3a7710 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a777c _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE5cloneEv
// MATCH 0x3a77c8 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE7rethrowEv
// MATCH 0x3a7814 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a787c _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a78ec _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE5cloneEv
// MATCH 0x3a7940 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEE7rethrowEv
// MATCH 0x3a7994 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED1Ev
// MATCH 0x3a7a00 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_21thread_resource_errorEEEED0Ev
// MATCH 0x3a7a74 _ZN5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED0Ev
// MATCH 0x3a7ae0 _ZThn56_N5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED1Ev
// MATCH 0x3a7b48 _ZThn56_N5boost16exception_detail19error_info_injectorINS_21thread_resource_errorEED0Ev
// MATCH 0x3a7bb8 _ZN5boost21thread_resource_errorD0Ev
// MATCH 0x3a7fe4 _ZN5boost11unique_lockINS_5mutexEE4lockEv
// MATCH 0x3a8244 _ZN5boost6system12system_errorD2Ev
// MATCH 0x3a8278 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a82dc _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED2Ev
// MATCH 0x3a8444 _ZN5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a84b0 _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a84fc _ZNK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a8548 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a85b0 _ZThn56_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a8620 _ZTv0_n24_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE5cloneEv
// MATCH 0x3a8674 _ZTv0_n32_NK5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEE7rethrowEv
// MATCH 0x3a86c8 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED1Ev
// MATCH 0x3a8734 _ZTv0_n40_N5boost16exception_detail10clone_implINS0_19error_info_injectorINS_10lock_errorEEEED0Ev
// MATCH 0x3a87a8 _ZN5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a8814 _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED1Ev
// MATCH 0x3a887c _ZThn56_N5boost16exception_detail19error_info_injectorINS_10lock_errorEED0Ev
// MATCH 0x3a88ec _ZN5boost10lock_errorD0Ev
// MATCH 0x3d45c0 _ZN5boost5mutexD2Ev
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
