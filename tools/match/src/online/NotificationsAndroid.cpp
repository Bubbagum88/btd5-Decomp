// Android's side of the notifications (Platform/Droid/Notifications/Notifications.cpp).
// MATCH 0x81eb44 _GLOBAL__sub_I_NotificationsAndroid.cpp
// MATCH 0x81eca4 _Z24CreateNotificationModulev
// MATCH 0x81ecc8 _ZN27CNotificationPlatformModuleD2Ev
// MATCH 0x81eccc _ZN22C_NotificationsAndroidD0Ev
// MATCH 0x81ecd0 _Z45Notifications_PushNotesRegistrationSuccessfulP7_JNIEnvP8_jobjectP8_jstring
// MATCH 0x81edd8 _ZN22C_NotificationsAndroid4InitEv
// MATCH 0x81eff8 _ZN22C_NotificationsAndroid8ScheduleERK13SNotification
// MATCH 0x81f0bc _ZN22C_NotificationsAndroid9CancelAllEv
// MATCH 0x81f114 _ZN22C_NotificationsAndroid15RegisterForPushEv
// MATCH 0x81f148 _ZN22C_NotificationsAndroid9Unknown28Ev
// MATCH 0x81f14c _ZN22C_NotificationsAndroid15SetGroupSummaryEiRKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x81f1cc _ZN22C_NotificationsAndroid9Unknown40Ev
// MATCH 0x81f1d4 _ZN22C_NotificationsAndroid9Unknown48Ev
// MATCH 0x7935cc _ZN7_JNIEnv9NewObjectEP7_jclassP10_jmethodIDz
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../proj/java_class.h"
#include "../net/assert_reporter.h"
#include "notification_manager.h"

#define SOURCE "Platform/Droid/Notifications/Notifications.cpp"

static jobject notifications;  // 0xbfee30

class C_NotificationsAndroid : public CNotificationPlatformModule {
public:
  C_NotificationsAndroid() : ready(false) {}
  virtual bool Init();                                                   // 0x81edd8
  virtual bool Schedule(const SNotification &notification);              // 0x81eff8
  virtual bool CancelAll();                                              // 0x81f0bc
  virtual void Unknown28();                                              // 0x81f148
  virtual void RegisterForPush();                                        // 0x81f114
  virtual void SetGroupSummary(int group, const std::string &text);      // 0x81f14c
  virtual bool Unknown40();                                              // 0x81f1cc
  virtual bool Unknown48();                                              // 0x81f1d4

private:
  bool ready;                                                            // +0x8
  void *unknown10;
  jmethodID schedule, cancel, init, setGroupSummary, registerForPush, getToken;  // +0x18
};

// 0x81eca4
CNotificationPlatformModule *CreateNotificationModule() { return new C_NotificationsAndroid; }

// 0x81ecd0
JNIEXPORT void JNICALL Notifications_PushNotesRegistrationSuccessful(JNIEnv *env, jobject object, jstring text) {
  const char *characters = env->GetStringUTFChars(text, NULL);
  std::string token = characters;
  env->ReleaseStringUTFChars(text, characters);
  CNotificationManager::Get()->RegisterToken(token);
}

// 0x81edd8
bool C_NotificationsAndroid::Init() {
  JNIEnv *env = GetJNIEnv();
  if (!env) return false;
  jclass type = env->FindClass("com/ninjakiwi/Notifications");
  if (type) {
    notifications = env->NewObject(type, env->GetMethodID(type, "<init>", "()V"));
    if (!notifications) return false;
    notifications = env->NewGlobalRef(notifications);
    schedule = GetJavaMethod(type, "ScheduleNotifications", "(JLjava/lang/String;Ljava/lang/String;I)V");
    cancel = GetJavaMethod(type, "CancelNotifications", "()V");
    init = env->GetMethodID(type, "Init", "()V");
    setGroupSummary = env->GetMethodID(type, "setGroupSummaryText", "(ILjava/lang/String;)V");
    registerForPush = GetJavaMethod(type, "RegisterForPushNotifications", "()V");
    getToken = GetJavaMethod(type, "GetFirebaseToken", "()Ljava/lang/String;");
    JNINativeMethod methods[] = {
        {"Notifications_PushNotesRegistrationSuccessful", "(Ljava/lang/String;)V", (void *)Notifications_PushNotesRegistrationSuccessful}};
    if (env->RegisterNatives(type, methods, 1) != 0) return false;
    env->CallVoidMethod(notifications, init);
    ready = true;
  } else if (env->ExceptionOccurred()) {
    NKAssertReporter::Instance()->Report(SOURCE, __PRETTY_FUNCTION__, 0x6c,
                                         "Java failed to find the Notifications class. Dumping all exceptions in the JVM.");
    env->ExceptionClear();
  }
  return ready;
}

// 0x81eff8
bool C_NotificationsAndroid::Schedule(const SNotification &notification) {
  if (!ready) return false;
  JNIEnv *env = GetJNIEnv();
  if (env) {
    jstring title = env->NewStringUTF(notification.title.c_str());
    jstring body = env->NewStringUTF(notification.body.c_str());
    int id = notification.id;
    jlong time = notification.time;
    env->CallVoidMethod(notifications, schedule, time, title, body, id);
    return true;
  }
  return false;
}

// 0x81f0bc
bool C_NotificationsAndroid::CancelAll() {
  if (!ready) return false;
  JNIEnv *env = GetJNIEnv();
  if (env) {
    env->CallVoidMethod(notifications, cancel);
    return true;
  }
  return false;
}

// 0x81f114
void C_NotificationsAndroid::RegisterForPush() {
  if (!ready) return;
  JNIEnv *env = GetJNIEnv();
  if (env) env->CallVoidMethod(notifications, registerForPush);
}

// 0x81f148
void C_NotificationsAndroid::Unknown28() {}

// 0x81f14c
void C_NotificationsAndroid::SetGroupSummary(int group, const std::string &text) {
  if (!ready) return;
  JNIEnv *env = GetJNIEnv();
  if (env) {
    jstring summary = env->NewStringUTF(text.c_str());
    env->CallVoidMethod(notifications, setGroupSummary, group, summary);
  }
}

// 0x81f1cc
bool C_NotificationsAndroid::Unknown40() { return true; }
// 0x81f1d4
bool C_NotificationsAndroid::Unknown48() { return true; }
