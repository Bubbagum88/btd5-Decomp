// What the sign-in page's Java side calls. File name chosen.
// MATCH 0x81453c _GLOBAL__sub_I_LinkLoginAndroid.cpp
// MATCH 0x814ac8 _Z17JNICB_ManualCloseP7_JNIEnvP8_jobject
// MATCH 0x814ad4 _Z17JNICB_LoginFailedP7_JNIEnvP8_jobject
// MATCH 0x814ae0 _Z13JNICB_DidHideP7_JNIEnvP8_jobject
// MATCH 0x814aec _Z18JNICB_UrlRequestedP7_JNIEnvP8_jobjectP8_jstring
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <jni.h>
#include "link_login.h"

CLinkLogin *gLinkLogin = NULL;

// 0x814ac8
JNIEXPORT void JNICALL JNICB_ManualClose(JNIEnv *env, jobject object) { gLinkLogin->NotifyClosed(); }
// 0x814ad4
JNIEXPORT void JNICALL JNICB_LoginFailed(JNIEnv *env, jobject object) { gLinkLogin->NotifyFailed(); }
// 0x814ae0
JNIEXPORT void JNICALL JNICB_DidHide(JNIEnv *env, jobject object) { gLinkLogin->NotifyHidden(); }

// 0x814aec
JNIEXPORT jboolean JNICALL JNICB_UrlRequested(JNIEnv *env, jobject object, jstring text) {
  jsize length = env->GetStringUTFLength(text);
  const char *characters = env->GetStringUTFChars(text, NULL);
  std::string url;
  if (length) url = characters;
  env->ReleaseStringUTFChars(text, characters);
  return gLinkLogin->OnUrlRequested(url);
}
