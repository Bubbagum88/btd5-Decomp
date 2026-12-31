// The number that Google gives the device for this developer's apps ("app set id").
// MATCH 0x8a1e44 _GLOBAL__sub_I_nk_udid.cpp
// MATCH 0x8a1f80 _ZN6detail19nk_unique_device_idEv
// MATCH 0x8a22bc _ZN13ResultOrErrorINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEED2Ev
// MATCH 0x8a22fc _ZN6detail11global_initEv
// MATCH 0x8a243c _Z19nk_unique_device_idv
// MATCH 0x8a2670 _ZN16NKUniqueDeviceId16retrieve_nk_udidEP13CEventManager
// MATCH 0x8a2740 _ZN13ResultOrErrorINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEE8AddErrorIJEEERS7_PKcDpT_
// MATCH 0x8a28c4 _ZN13ResultOrErrorINSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEE8AddErrorIJPKcEEERS7_SA_DpT_
// MATCH 0x8a2a44 _ZNSt6__ndk114__thread_proxyINS_5tupleIJNS_10unique_ptrINS_15__thread_structENS_14default_deleteIS3_EEEEZN16NKUniqueDeviceId16retrieve_nk_udidEP13CEventManagerE3$_0EEEEEPvSC_
// MATCH 0x8a2cc0 _ZNSt6__ndk110unique_ptrINS_5tupleIJNS0_INS_15__thread_structENS_14default_deleteIS2_EEEEZN16NKUniqueDeviceId16retrieve_nk_udidEP13CEventManagerE3$_0EEENS3_ISA_EEED2Ev
// MATCH 0x8a2d0c _ZNSt6__ndk110unique_ptrINS_15__thread_structENS_14default_deleteIS1_EEED2Ev
// MATCH 0x8a2d38 _ZN16NKUniqueDeviceId22CNKUniqueDeviceIdEventD2Ev
// MATCH 0x8a2d58 _ZN16NKUniqueDeviceId22CNKUniqueDeviceIdEventD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include <thread>
#include "attribution.h"
#include "../net/assert_reporter.h"
#include "../proj/java_class.h"

#define SOURCE "Networking/Services/attribution/nk_udid.cpp"
void DetachThread();  // 0x781a7c

static CJavaClass *attribution;

namespace detail {
ResultOrError<std::string> nk_unique_device_id() {
  ResultOrError<std::string> result;
  if (!GetJNIEnv()) {
    REPORT(0x57, "No JNI Environment");
    result.AddError("No JNI Environment");
    return result;
  }
  if (attribution) {
    CJavaClass *java = attribution;
    java->Call("requestAppSetID", "()V", (void *)NULL);
    bool hasInfo = false;
    do {
      java->Call("hasInfo", "()Z", &hasInfo);
    } while (!hasInfo);
    std::string id;
    if (java->Call("getAppSetId", "()Ljava/lang/String;", &id)) {
      result.value = id;
    } else {
      REPORT(0x69, "Call to get appSetId failed, even though it apparently had info");
      result.AddError("Call to get appSetId failed, even though it apparently had info");
    }
  } else {
    REPORT(0x73, "Invalid NKAttribution Java object");
    result.AddError("Invalid NKAttribution Java object");
  }
  return result;
}

void global_init() {
  if (!attribution) {
    attribution = new CJavaClass("com/ninjakiwi/NKAttribution");
    if (attribution && !attribution->Init("()V")) {
      REPORT(0xf1, "Failed to initialise NKAttribution Java object");
      attribution = NULL;
    }
  }
}
}

ResultOrError<std::string> nk_unique_device_id() {
  ResultOrError<std::string> result;
  ResultOrError<std::string> found = detail::nk_unique_device_id();
  if (found.HasError()) {
    REPORT(0x107, "Failed to get unique device id: %s", found.GetError().c_str());
    result.AddError("Failed to get unique device id: %s", found.GetError().c_str());
  } else {
    result.value = found.value;
    if (result.value.empty()) {
      REPORT(0x10f, "unique device id is blank");
      result.AddError("unique device id is blank");
    }
  }
  return result;
}

namespace NKUniqueDeviceId {
void retrieve_nk_udid(CEventManager *manager) {
  detail::global_init();
  std::thread worker([manager]() {
    ResultOrError<std::string> result = nk_unique_device_id();
    if (result.HasError()) REPORT(0x11d, "%s", result.GetError().c_str());
    CNKUniqueDeviceIdEvent *event = new CNKUniqueDeviceIdEvent();
    event->id = result.HasError() ? std::string() : result.value;
    event->isValid = !result.HasError();
    manager->Post(event);
    DetachThread();
  });
  worker.detach();
}
}
