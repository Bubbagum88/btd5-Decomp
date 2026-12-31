// BTD5
// MATCH 0x77c2c0 __cxx_global_array_dtor
// MATCH 0x77c5e0 _ZN7_JNIEnv14CallLongMethodEP8_jobjectP10_jmethodIDz
// MATCH 0x77c700 _ZN7_JNIEnv13CallIntMethodEP8_jobjectP10_jmethodIDz
// MATCH 0x77c3e4 _GLOBAL__sub_I_DroidSystemInfo.cpp
// MATCH 0x77c5a0 _Z7GetTimev
// MATCH 0x77c64c _Z7OpenURLRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x77c76c _Z15CopyToClipboardRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x77c820 _Z16HasClipboardTextv
// MATCH 0x77c8a0 _Z8CanPastev
// MATCH 0x77c8a8 _Z18PasteFromClipboardv
// MATCH 0x77c9d4 _Z8CanSharev
// MATCH 0x77c9dc _Z9ShareTextRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_
// MATCH 0x77cadc _Z11StopSharingv
// MATCH 0x77cae0 _Z14GetDeviceModelv
// MATCH 0x77cc7c _Z11GetBootTimev
// MATCH 0x77ccf8 _Z16GetSystemVersionv
// MATCH 0x77cea0 _Z14ShowMessageBoxRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_
// MATCH 0x77cf80 _Z11GetUniqueIDv
// MATCH 0x77d170 _Z15GetLanguageCodev
// MATCH 0x77d2e4 _Z19SetScreenCanTimeoutb
// MATCH 0x77d368 _Z11GetPlatformv
// MATCH 0x77d370 _Z13SetThreadNamePKc
// MATCH 0x77d388 _Z14GetUnknownTextv
// MATCH 0x77d390 _Z16GetUnknownNumberv
// MATCH 0x77d398 _Z9GetCount1RKNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEE
// MATCH 0x77d3b4 _Z9GetCount2RKNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEE
// MATCH 0x77d3d0 _Z9GetCount3RKNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEEE
#include <pthread.h>
#include <sys/system_properties.h>
#include <time.h>
#include <algorithm>
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "java_class.h"
#include "system_info.h"

// Asked for once.
class CSystemInfo {
private:
  static std::string unknown0, model, unknown2, version;
  static int64_t bootTime;
  friend std::string GetDeviceModel();
  friend int64_t GetBootTime();
  friend std::string GetSystemVersion();
};
std::string CSystemInfo::unknown0 = "";
std::string CSystemInfo::model = "";
std::string CSystemInfo::unknown2 = "";
std::string CSystemInfo::version = "";
int64_t CSystemInfo::bootTime = 0;

// The game's file has more variables here: 40 bytes in words and a string, used by functions that nothing calls and that the
// linker dropped. This and Dropped() below only stand in for them, so that the addresses of the others are right.
static int64_t dropped0;
int64_t Dropped() { return ++dropped0; }

static inline std::string GetProperty(std::string name) {
  char value[PROP_VALUE_MAX];
  if (__system_property_get(name.c_str(), value) > 0) return value;
  return "";
}

double GetTime() {
  timespec now;
  clock_gettime(CLOCK_MONOTONIC_RAW, &now);
  return now.tv_sec + now.tv_nsec / 1000000000.0;
}

bool OpenURL(const std::string &url) {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return false;
  jmethodID method = env->GetMethodID(env->GetObjectClass(activity), "openURL", "(Ljava/lang/String;)I");
  return env->CallIntMethod(activity, method, env->NewStringUTF(url.c_str())) == 0;
}

void CopyToClipboard(const std::string &text) {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return;
  jmethodID method = env->GetMethodID(env->GetObjectClass(activity), "copyToClipboard", "(Ljava/lang/String;)V");
  env->CallVoidMethod(activity, method, env->NewStringUTF(text.c_str()));
}

bool HasClipboardText() {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return false;
  return env->CallIntMethod(activity, env->GetMethodID(env->GetObjectClass(activity), "hasClipboardTextEntry", "()I")) == 0;
}

bool CanPaste() { return true; }

std::string PasteFromClipboard() {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  jmethodID method = GetJavaMethod(env->GetObjectClass(activity), "pasteFromClipboard", "()Ljava/lang/String;");
  jstring text = (jstring)env->CallObjectMethod(activity, method);
  const char *characters = env->GetStringUTFChars(text, 0);
  std::string result = characters;
  env->ReleaseStringUTFChars(text, characters);
  return result;
}

bool CanShare() { return true; }

void ShareText(const std::string &title, const std::string &text) {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return;
  jmethodID method = env->GetMethodID(env->GetObjectClass(activity), "startSendIntent",
                                      "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
  env->CallVoidMethod(activity, method, env->NewStringUTF(title.c_str()), env->NewStringUTF(text.c_str()), env->NewStringUTF("Share via..."));
}

void StopSharing() {}

std::string GetDeviceModel() {
  if (CSystemInfo::model.length() == 0) CSystemInfo::model = GetProperty("ro.product.model");
  return CSystemInfo::model;
}

int64_t GetBootTime() {
  if (CSystemInfo::bootTime) return CSystemInfo::bootTime;
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  int64_t time = env->CallLongMethod(activity, GetJavaMethod(env->GetObjectClass(activity), "getDeviceBootTime", "()J"));
  CSystemInfo::bootTime = std::max(time, (int64_t)0);
  return CSystemInfo::bootTime;
}

std::string GetSystemVersion() {
  if (CSystemInfo::version.length() == 0) CSystemInfo::version = GetProperty("ro.build.version.release");
  return CSystemInfo::version;
}

void ShowMessageBox(const std::string &title, const std::string &text) {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return;
  jmethodID method = env->GetMethodID(env->GetObjectClass(activity), "showMessageBox", "(Ljava/lang/String;Ljava/lang/String;)V");
  env->CallVoidMethod(activity, method, env->NewStringUTF(title.c_str()), env->NewStringUTF(text.c_str()));
}

std::string GetUniqueID() {
  static std::string id;
  if (id.length() == 0) {
    CJavaClass java(GetActivity());
    std::string result;
    if (java.Call("getUniqueID", "()Ljava/lang/String;", &result)) id = result;
  }
  return id;
}

std::string Dropped(int64_t a) {
  static std::string text;
  static int64_t dropped1, dropped2, dropped3, dropped4;
  dropped4 = dropped3;
  dropped3 = dropped2;
  dropped2 = dropped1;
  dropped1 = dropped0;
  dropped0 = a;
  if (dropped4 == a) text += (char)a;
  return text;
}

std::string GetLanguageCode() {
  CJavaClass java(GetActivity());
  std::string result;
  if (java.Call("getLanguageCode", "()Ljava/lang/String;", &result)) return result;
  return "";
}

void SetScreenCanTimeout(bool can) {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  if (!env || !activity) return;
  env->CallVoidMethod(activity, env->GetMethodID(env->GetObjectClass(activity), "setScreenCanTimeout", "(Z)V"), can);
}

int GetPlatform() { return 0x30; }
void SetThreadName(const char *name) { pthread_setname_np(pthread_self(), name); }
std::string GetUnknownText() { return ""; }
int GetUnknownNumber() { return -1; }
int GetCount1(const std::vector<std::string> &v) { return v.size(); }
int GetCount2(const std::vector<std::string> &v) { return v.size(); }
int GetCount3(const std::vector<std::string> &v) { return v.size(); }
