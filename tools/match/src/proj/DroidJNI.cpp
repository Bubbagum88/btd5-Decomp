// BTD5
// MATCH 0x78198c _Z18CheckJavaExceptionv
// MATCH 0x781a48 _Z9GetJNIEnvv
// MATCH 0x781a7c _Z12DetachThreadv
// MATCH 0x781a90 _Z11GetActivityv
// MATCH 0x781a9c _Z16GetActivityClassv
// MATCH 0x781aa8 _Z23MainActivity_nativeLoadP7_JNIEnvP8_jobjectS2_S2_
// MATCH 0x781af0 _Z15GetAssetManagerv
// MATCH 0x781afc _Z13GetJavaMethodP7_jclassPKcS2_
// MATCH 0x783adc _ZN10CJavaClassC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x783c10 _ZN10CJavaClassC2EP8_jobject
// MATCH 0x783cc4 _ZN10CJavaClassD2Ev
// NEAR  0x783d94 _ZN10CJavaClass4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEz
// (two instructions are swapped on the path where construction fails)
// MATCH 0x783994 JNI_OnLoad
// MATCH 0x783a74 JNI_OnUnload
// The bridge to the Java side: the environment, the activity, CJavaClass and the registration of MainActivity's native
// methods. The file is Platform/Droid/DroidJNI.cpp by its assert texts.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <android/asset_manager_jni.h>
#include <cstdarg>
#include "app.h"
#include "assert_reporter.h"
#include "java_class.h"

#define JNI_FILE "Platform/Droid/DroidJNI.cpp"

jboolean MainActivity_useImmersiveMode(JNIEnv *, jobject, jfloat, jfloat);  // 0x782e00
void MainActivity_nativeBackPressed(JNIEnv *, jobject);  // 0x782d6c
void MainActivity_nativeLoad(JNIEnv *, jobject, jobject, jobject);  // 0x781aa8
void MainActivity_nativeLowMemory(JNIEnv *, jobject, jint);  // 0x782d50
void MainActivity_nativeOrientationChanged(JNIEnv *, jobject, jint);  // 0x7825e0
void MainActivity_nativePause(JNIEnv *, jobject);  // 0x782cc4
void MainActivity_nativeResume(JNIEnv *, jobject);  // 0x782d08
void MainActivity_nativeResize(JNIEnv *, jobject, jint, jint);  // 0x7825b8
void MainActivity_nativeSurfaceCreated(JNIEnv *, jobject, jobject, jint, jint);  // 0x78241c
void MainActivity_nativeSurfaceDestroyed(JNIEnv *, jobject);  // 0x7824fc
void MainActivity_nativeTick(JNIEnv *, jobject);  // 0x7825e4
void MainActivity_nativeTouchEnded(JNIEnv *, jobject, jfloat, jfloat, jint);  // 0x7830c8
void MainActivity_nativeTouchCancelled(JNIEnv *, jobject, jfloat, jfloat, jint);  // 0x7831c4
void MainActivity_nativeTouchHeld(JNIEnv *, jobject, jfloat, jfloat, jint, jboolean);  // 0x782f6c
void MainActivity_nativeTouchStarted(JNIEnv *, jobject, jfloat, jfloat, jint);  // 0x782e74
void MainActivity_nativeUnload(JNIEnv *, jobject);  // 0x781c5c
void MainActivity_nativeGainedAudioFocus(JNIEnv *, jobject);  // 0x7832c0
void MainActivity_nativeLostAudioFocus(JNIEnv *, jobject, jboolean);  // 0x7832dc
jstring MainActivity_nativeGetPublicKey(JNIEnv *, jobject);  // 0x783300
void MainActivity_nativeOnActivityResult(JNIEnv *, jobject, jint, jint, jobject);  // 0x783324
void MainActivity_nativeNotificationReceived(JNIEnv *, jobject, jboolean);  // 0x78339c
void MainActivity_nativeDeepLinkURI(JNIEnv *, jobject, jstring);  // 0x7834cc
void MainActivity_nativeInputKeyDown(JNIEnv *, jobject, jint, jint);  // 0x7836c0
void MainActivity_nativeInputKeyUp(JNIEnv *, jobject, jint, jint);  // 0x7837f8

AAssetManager *gAssetManager;
JavaVM *gJavaVM;
jobject gActivity;
jclass gActivityClass;

bool CheckJavaException() {
  if (JNIEnv *env = GetJNIEnv()) {
    if (env->ExceptionOccurred()) {
      env->ExceptionDescribe();
      env->ExceptionClear();
      return false;
    }
    return true;
  }
  NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x74, "No JNI Environment");
  return false;
}

JNIEnv *GetJNIEnv() {
  if (gJavaVM) {
    JNIEnv *env = 0;
    gJavaVM->AttachCurrentThread(&env, 0);
    return env;
  }
  return 0;
}

void DetachThread() { gJavaVM->DetachCurrentThread(); }

jobject GetActivity() { return gActivity; }

jclass GetActivityClass() { return gActivityClass; }

void MainActivity_nativeLoad(JNIEnv *env, jobject thiz, jobject activity, jobject assets) {
  gAssetManager = AAssetManager_fromJava(env, assets);
  gActivity = env->NewGlobalRef(activity);
}

AAssetManager *GetAssetManager() { return gAssetManager; }

jmethodID GetJavaMethod(jclass type, const char *name, const char *signature) {
  return GetJNIEnv()->GetMethodID(type, name, signature);
}

CJavaClass::CJavaClass(const std::string &name) : type(0), object(0) {
  if (JNIEnv *env = GetJNIEnv()) {
    jclass local = env->FindClass(name.c_str());
    type = (jclass)env->NewGlobalRef(local);
    env->DeleteLocalRef(local);
    CheckJavaException();
  }
}

CJavaClass::CJavaClass(jobject other) : type(0), object(0) {
  if (other) {
    if (JNIEnv *env = GetJNIEnv()) {
      object = env->NewGlobalRef(other);
      jclass local = env->GetObjectClass(other);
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
      NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3ec, "No JNI Environment");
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
    NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3ab, "JavaClass is already instantiated");
    return false;
  }
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3b2, "No JNI Environment");
    return false;
  }
  if (!type) {
    NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3b8, "No class associated");
    return false;
  }
  jmethodID constructor = env->GetMethodID(type, "<init>", signature.c_str());
  if (!constructor) {
    CheckJavaException();
    NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3d7, "Failed to get constructor method ID");
    return false;
  }
  va_list args;
  va_start(args, signature);
  ScopedLocalRef<jobject> local(env->NewObjectV(type, constructor, args));
  va_end(args);
  if (!CheckJavaException()) {
    NKAssertReporter::Instance().Report(JNI_FILE, __PRETTY_FUNCTION__, 0x3ca, "Failed to construct object");
    object = 0;
    return false;
  }
  object = env->NewGlobalRef(local.object);
  return true;
}

jint JNI_OnLoad(JavaVM *vm, void *) {
  gJavaVM = vm;
  const JNINativeMethod methods[] = {
      {"useImmersiveMode", "(FF)Z", (void *)MainActivity_useImmersiveMode},
      {"nativeBackPressed", "()V", (void *)MainActivity_nativeBackPressed},
      {"nativeLoad", "(Lcom/ninjakiwi/MainActivity;Ljava/lang/Object;)V", (void *)MainActivity_nativeLoad},
      {"nativeLowMemory", "(I)V", (void *)MainActivity_nativeLowMemory},
      {"nativeOrientationChanged", "(I)V", (void *)MainActivity_nativeOrientationChanged},
      {"nativePause", "()V", (void *)MainActivity_nativePause},
      {"nativeResume", "()V", (void *)MainActivity_nativeResume},
      {"nativeResize", "(II)V", (void *)MainActivity_nativeResize},
      {"nativeSurfaceCreated", "(Landroid/view/Surface;II)V", (void *)MainActivity_nativeSurfaceCreated},
      {"nativeSurfaceDestroyed", "()V", (void *)MainActivity_nativeSurfaceDestroyed},
      {"nativeTick", "()V", (void *)MainActivity_nativeTick},
      {"nativeTouchEnded", "(FFI)V", (void *)MainActivity_nativeTouchEnded},
      {"nativeTouchCancelled", "(FFI)V", (void *)MainActivity_nativeTouchCancelled},
      {"nativeTouchHeld", "(FFIZ)V", (void *)MainActivity_nativeTouchHeld},
      {"nativeTouchStarted", "(FFI)V", (void *)MainActivity_nativeTouchStarted},
      {"nativeUnload", "()V", (void *)MainActivity_nativeUnload},
      {"nativeGainedAudioFocus", "()V", (void *)MainActivity_nativeGainedAudioFocus},
      {"nativeLostAudioFocus", "(Z)V", (void *)MainActivity_nativeLostAudioFocus},
      {"nativeGetPublicKey", "()Ljava/lang/String;", (void *)MainActivity_nativeGetPublicKey},
      {"nativeOnActivityResult", "(IILandroid/content/Intent;)V", (void *)MainActivity_nativeOnActivityResult},
      {"nativeNotificationReceived", "(Z)V", (void *)MainActivity_nativeNotificationReceived},
      {"nativeDeepLinkURI", "(Ljava/lang/String;)V", (void *)MainActivity_nativeDeepLinkURI},
      {"nativeInputKeyDown", "(II)V", (void *)MainActivity_nativeInputKeyDown},
      {"nativeInputKeyUp", "(II)V", (void *)MainActivity_nativeInputKeyUp},
  };
  JNIEnv *env = GetJNIEnv();
  jclass local = env->FindClass("com/ninjakiwi/MainActivity");
  gActivityClass = (jclass)env->NewGlobalRef(local);
  if (env->RegisterNatives(gActivityClass, methods, sizeof(methods) / sizeof(methods[0])))
    _NKAssert(false, "JNI_OnLoad() Register natives failed.", JNI_FILE, __PRETTY_FUNCTION__, 0x35a);
  return JNI_VERSION_1_6;
}

void JNI_OnUnload(JavaVM *, void *) {
  if (gActivity) {
    JNIEnv *env = GetJNIEnv();
    env->DeleteGlobalRef(gActivity);
    DetachThread();
    gActivity = 0;
  }
}
