// BTD5
// MATCH 0x7b5310 __cxx_global_array_dtor
// MATCH 0x7b5434 _GLOBAL__sub_I_JavaClassCall.cpp
// MATCH 0x7b5570 _ZN10CJavaClass4CallERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Pvz
// MATCH 0x7b576c _ZN10CJavaClass4CallERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Pbz
// MATCH 0x7b598c _ZN10CJavaClass4CallERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Piz
// MATCH 0x7b5ba4 _ZN10CJavaClass4CallERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Pdz
// MATCH 0x7b5dc4 _ZN10CJavaClass4CallERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_PS6_z
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "java_class.h"

// One function per return type. The original has them from a macro: every text of one function has the same line.
#define REPORT(line, ...)                                                                                       \
  NKAssertReporter::Instance().Report("Platform/Droid/JNI/JavaClass_Call_impl.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

#define CALL(line, T, CALL_IT, STORE)                                                                           \
  const bool CJavaClass::Call(const std::string &name, const std::string &signature, T *result, ...) {          \
    if (!type) {                                                                                                \
      REPORT(line, "No java class reference");                                                                  \
      return false;                                                                                             \
    }                                                                                                           \
    if (!object) {                                                                                              \
      REPORT(line, "No java class instance reference");                                                         \
      return false;                                                                                             \
    }                                                                                                           \
    JNIEnv *env = GetJNIEnv();                                                                                  \
    if (!env) {                                                                                                 \
      REPORT(line, "No JNI Environment");                                                                       \
      return false;                                                                                             \
    }                                                                                                           \
    jmethodID method = env->GetMethodID(type, name.c_str(), signature.c_str());                                 \
    if (!method) {                                                                                              \
      CheckJavaException();                                                                                     \
      REPORT(line, "Failed to get method signature for %s%s", name.c_str(), signature.c_str());                 \
      return false;                                                                                             \
    }                                                                                                           \
    va_list arguments;                                                                                          \
    va_start(arguments, result);                                                                                \
    CALL_IT(object, method, arguments);                                                                         \
    va_end(arguments);                                                                                          \
    bool ok = CheckJavaException();                                                                             \
    if (!ok) {                                                                                                  \
      REPORT(line, "method threw an exception: %s%s", name.c_str(), signature.c_str());                         \
    } STORE                                                                                                     \
    return ok;                                                                                                  \
  }

#define CALL_VOID(...) env->CallVoidMethodV(__VA_ARGS__)
CALL(105, void, CALL_VOID, )

#define CALL_BOOLEAN(...) jboolean value = env->CallBooleanMethodV(__VA_ARGS__)
CALL(106, bool, CALL_BOOLEAN, else if (result) { *result = value; })

#define CALL_INT(...) jint value = env->CallIntMethodV(__VA_ARGS__)
CALL(109, int, CALL_INT, else if (result) { *result = value; })

#define CALL_DOUBLE(...) jdouble value = env->CallDoubleMethodV(__VA_ARGS__)
CALL(112, double, CALL_DOUBLE, else if (result) { *result = value; })

const bool CJavaClass::Call(const std::string &name, const std::string &signature, std::string *result, ...) {
  if (!type) {
    REPORT(120, "No java class reference. methodName: %s", name.c_str());
    return false;
  }
  if (!object) {
    REPORT(126, "No java class instance reference. methodName: %s", name.c_str());
    return false;
  }
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(133, "No JNI Environment. methodName: %s", name.c_str());
    return false;
  }
  jmethodID method = env->GetMethodID(type, name.c_str(), signature.c_str());
  if (!method) {
    CheckJavaException();
    REPORT(141, "Failed to get method signature for %s%s", name.c_str(), signature.c_str());
    return false;
  }
  va_list arguments;
  va_start(arguments, result);
  jobject value = env->CallObjectMethodV(object, method, arguments);
  va_end(arguments);
  bool ok = CheckJavaException();
  if (!ok) {
    REPORT(151, "method threw an exception: %s%s", name.c_str(), signature.c_str());
  } else {
    if (result) *result = std::string(env->GetStringUTFChars((jstring)value, 0));  // never released
    env->DeleteLocalRef(value);
  }
  return ok;
}
