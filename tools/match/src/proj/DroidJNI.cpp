// BTD5
// MATCH 0x78198c _Z18CheckJavaExceptionv
// MATCH 0x781a48 _Z9GetJNIEnvv
// MATCH 0x781a7c _Z12DetachThreadv
// MATCH 0x781a90 _Z11GetActivityv
// MATCH 0x781afc _Z13GetJavaMethodP7_jclassPKcS2_
// MATCH 0x783adc _ZN10CJavaClassC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x783adc _ZN10CJavaClassC1ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x783c10 _ZN10CJavaClassC2EP8_jobject
// MATCH 0x783c10 _ZN10CJavaClassC1EP8_jobject
// MATCH 0x783cc4 _ZN10CJavaClassD2Ev
// NEAR  0x783d94 _ZN10CJavaClass4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEz
// MATCH 0x7840e8 _ZN14ScopedLocalRefIP8_jobjectED2Ev
// The part of Platform/Droid/DroidJNI.cpp that the rest of the game uses. The start of the app is left out.
#include "assert_reporter.h"
#include "java_class.h"

JavaVM *javaVM;
jobject activity;

#define REPORT(line, ...) \
  NKAssertReporter::Instance().Report("Platform/Droid/DroidJNI.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

bool CheckJavaException() {
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(116, "No JNI Environment");
    return false;
  }
  if (env->ExceptionOccurred()) {
    env->ExceptionDescribe();
    env->ExceptionClear();
    return false;
  }
  return true;
}

JNIEnv *GetJNIEnv() {
  if (!javaVM) return 0;
  JNIEnv *env = 0;
  javaVM->AttachCurrentThread(&env, 0);
  return env;
}

void DetachThread() { javaVM->DetachCurrentThread(); }

jobject GetActivity() { return activity; }

jmethodID GetJavaMethod(jclass type, const char *name, const char *signature) {
  JNIEnv *env = 0;
  javaVM->AttachCurrentThread(&env, 0);
  return env->GetMethodID(type, name, signature);
}

CJavaClass::CJavaClass(const std::string &name) : type(0), object(0) {
  if (JNIEnv *env = GetJNIEnv()) {
    jclass local = env->FindClass(name.c_str());
    type = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);
    CheckJavaException();
  }
}

CJavaClass::CJavaClass(jobject instance) : type(0), object(0) {
  if (instance) {
    if (JNIEnv *env = GetJNIEnv()) {
      object = env->NewGlobalRef(instance);
      jclass local = env->GetObjectClass(instance);
      type = (jclass)env->NewGlobalRef(local);
      env->DeleteLocalRef(local);
    }
  }
}

inline const bool CJavaClass::Release() {
  if (object) {
    if (JNIEnv *env = GetJNIEnv()) {
      env->DeleteGlobalRef(object);
      object = 0;
    } else {
      REPORT(1004, "No JNI Environment");
    }
  }
  if (type) {
    if (JNIEnv *env = GetJNIEnv()) env->DeleteGlobalRef(type);
    type = 0;
  }
  return true;
}

CJavaClass::~CJavaClass() { Release(); }

const bool CJavaClass::Init(const std::string signature, ...) {
  if (object) {
    REPORT(939, "JavaClass is already instantiated");
    return false;
  }
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(946, "No JNI Environment");
    return false;
  }
  if (!type) {
    REPORT(952, "No class associated");
    return false;
  }
  jmethodID constructor = env->GetMethodID(type, "<init>", signature.c_str());
  if (constructor) {
    va_list arguments;
    va_start(arguments, signature);
    ScopedLocalRef<jobject> instance(env->NewObjectV(type, constructor, arguments));
    va_end(arguments);
    if (!CheckJavaException()) {
      REPORT(970, "Failed to construct object");
      object = 0;
      return false;
    }
    object = env->NewGlobalRef(instance.object);
    return true;
  }
  CheckJavaException();
  REPORT(983, "Failed to get constructor method ID");
  return false;
}
