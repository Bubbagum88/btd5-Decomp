// BTD5
// MATCH 0x7b4af4 __cxx_global_array_dtor
// MATCH 0x7b4c18 _GLOBAL__sub_I_JavaClassCallStatic.cpp
// MATCH 0x7b4d54 _ZN10CJavaClass10CallStaticERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Pvz
// MATCH 0x7b4f28 _ZN10CJavaClass10CallStaticERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Pbz
// MATCH 0x7b5120 _ZN10CJavaClass10CallStaticERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_Plz
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "java_class.h"

// One function per return type. The original has them from a macro: every text of one function has the same line.
#define REPORT(line, ...)                                                                                       \
  NKAssertReporter::Instance().Report("Platform/Droid/JNI/JavaClass_CallStatic_impl.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

#define CALL(line, T, CALL_IT, STORE)                                                                           \
  const bool CJavaClass::CallStatic(const std::string &name, const std::string &signature, T *result, ...) {          \
    if (!type) {                                                                                                \
      REPORT(line, "No java class reference");                                                                  \
      return false;                                                                                             \
    }                                                                                                           \
    JNIEnv *env = GetJNIEnv();                                                                                  \
    if (!env) {                                                                                                 \
      REPORT(line, "No JNI Environment");                                                                       \
      return false;                                                                                             \
    }                                                                                                           \
    jmethodID method = env->GetStaticMethodID(type, name.c_str(), signature.c_str());                                 \
    if (!method) {                                                                                              \
      CheckJavaException();                                                                                     \
      REPORT(line, "Failed to get static method signature for %s%s", name.c_str(), signature.c_str());                 \
      return false;                                                                                             \
    }                                                                                                           \
    va_list arguments;                                                                                          \
    va_start(arguments, result);                                                                                \
    CALL_IT(type, method, arguments);                                                                         \
    va_end(arguments);                                                                                          \
    bool ok = CheckJavaException();                                                                             \
    if (!ok) {                                                                                                  \
      REPORT(line, "method threw an exception: %s%s", name.c_str(), signature.c_str());                         \
    } STORE                                                                                                     \
    return ok;                                                                                                  \
  }

#define CALL_VOID(...) env->CallStaticVoidMethodV(__VA_ARGS__)
CALL(93, void, CALL_VOID, )

#define CALL_BOOLEAN(...) jboolean value = env->CallStaticBooleanMethodV(__VA_ARGS__)
CALL(94, bool, CALL_BOOLEAN, else if (result) { *result = value; })

#define CALL_LONG(...) jlong value = env->CallStaticLongMethodV(__VA_ARGS__)
CALL(98, jlong, CALL_LONG, else if (result) { *result = value; })
