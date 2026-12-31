// Makes the app for the Android activity: picks the screen layout from the window's size, asks Android for the app's name and
// starts crash reporting. The file's name is not known.
// NEAR  0x745360 _Z9CreateAppP16SGraphicsContext
// Not exact: one exception landing pad is laid out differently.
// MATCH 0x7457f0 _ZN7_JNIEnv16CallObjectMethodEP8_jobjectP10_jmethodIDz
#include <jni.h>
#include <string>
#include "analytics.h"
#include "analytics_crashlytics.h"
#include "app.h"
#include "droid_render_layer.h"
#include "java_class.h"
#include "screen.h"

#define BINARY_TEXT(address) BINARY_TEXT_##address
#ifndef BINARY_TEXT_0x20fbfc
#define BINARY_TEXT_0x20fbfc ""  // the crash reporting service's key, left out
#endif

class CBloonsTD5Game : public CApp {
public:
  CBloonsTD5Game();  // 0x38407c
  virtual std::string GetName();
  void SetVersion(int number, std::string text) { version.Set(number); }

  char unknown188[688 - sizeof(CApp)];
};

struct SMargins {
  float left, right, top, bottom;
};

SMargins GetSideMargins(float width, float height);  // 0x782d88
JNIEnv *GetJNIEnv();                                 // 0x781a48
jclass GetActivityClass();                           // 0x781a9c
jobject GetActivity();                               // 0x781a90

CApp *CreateApp(SGraphicsContext *graphics) {
  CBloonsTD5Game *app = new CBloonsTD5Game;
  int shorter = graphics->width < graphics->height ? graphics->width : graphics->height;
  if (shorter > 480)
    CScreen::Instance()->unknown3c = 1;
  else {
    int longer = graphics->width > graphics->height ? graphics->width : graphics->height;
    CScreen::Instance()->unknown3c = shorter == 480 && longer > 640;
  }
  switch (CScreen::Instance()->unknown3c) {
    case 0:
    case 1:
      CScreen::Instance()->unknown40 = 0;
      break;
    case 2:
    case 3:
      CScreen::Instance()->unknown40 = 1;
      break;
  }
  SMargins margins = GetSideMargins(graphics->width, graphics->height);
  *reinterpret_cast<SMargins *>(&CScreen::Instance()->safeLeft) = margins;
  CScreen::Instance()->unknown14 = 37.0f / 18;
  CScreen::Instance()->unknown18 = 1.5f;

  JNIEnv *env = GetJNIEnv();
  jclass type = GetActivityClass();
  jobject activity = GetActivity();
  CJavaClass java(activity);
  jmethodID method = env->GetMethodID(type, "getBundleName", "()Ljava/lang/String;");
  jstring text = (jstring)env->CallObjectMethod(activity, method);
  std::string name = env->GetStringUTFChars(text, 0);
  if (env->ExceptionOccurred()) {
    env->ExceptionDescribe();
    env->ExceptionClear();
  }
  app->InitFiles();
  app->unknown138 = name;
  const std::string platform = "gplay";
  app->unknown150 = platform;

  SVersion version(40800);
  app->SetVersion(version.build, version.text);
  // The service takes the version under another name, with the same layout.
  DGAnalytics::Get()->AddService(new DGAnalytics_Crashlytics, BINARY_TEXT(0x20fbfc),
                                 reinterpret_cast<const SAnalyticsConfig &>(version), true);
  return app;
}
