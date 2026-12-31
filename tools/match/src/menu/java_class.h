// Calls into the Java side of the app. CJavaClass and the signatures of Init, Call, CallStatic and Release are in the
// binary, as is CheckJavaException, the other names are ours.
// The same file as in src/proj/.
#pragma once
#include <jni.h>
#include <string>

JNIEnv *GetJNIEnv();
jobject GetActivity();                                                                               // 0x781a90
jmethodID GetJavaMethod(jclass type, const char *name, const char *signature);                       // 0x781afc
bool CheckJavaException();

// A local reference that is given back at the end of the scope.
template <class T> struct ScopedLocalRef {
  explicit ScopedLocalRef(T object) : object(object) {}
  ~ScopedLocalRef() {
    if (object) {
      if (JNIEnv *env = GetJNIEnv()) env->DeleteLocalRef(object);
    }
  }
  T object;
};

class CJavaClass {
public:
  explicit CJavaClass(const std::string &name);
  explicit CJavaClass(jobject object);
  ~CJavaClass();

  const bool Init(const std::string signature, ...);
  const bool Release();

  const bool Call(const std::string &name, const std::string &signature, void *result, ...);
  const bool Call(const std::string &name, const std::string &signature, bool *result, ...);
  const bool Call(const std::string &name, const std::string &signature, int *result, ...);
  const bool Call(const std::string &name, const std::string &signature, double *result, ...);
  const bool Call(const std::string &name, const std::string &signature, std::string *result, ...);

  const bool CallStatic(const std::string &name, const std::string &signature, void *result, ...);
  const bool CallStatic(const std::string &name, const std::string &signature, bool *result, ...);
  const bool CallStatic(const std::string &name, const std::string &signature, jlong *result, ...);

  jclass GetClass() const { return type; }

private:
  jclass type;     // +0x0, a global reference like the next one
  jobject object;  // +0x8
};
