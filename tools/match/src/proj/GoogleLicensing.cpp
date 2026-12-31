// BTD5
// MATCH 0x7a4e98 __cxx_global_array_dtor
// MATCH 0x7a4fbc _GLOBAL__sub_I_GoogleLicensing.cpp
// MATCH 0x7a50f8 _Z12ox94jnabaredP7_JNIEnvP8_jobjectii
// MATCH 0x7a518c _ZN16CGoogleLicensing4InitEv
// MATCH 0x7a5458 _ZN16CGoogleLicensingD2Ev
// MATCH 0x7a54a0 _ZN16CGoogleLicensingD0Ev
// MATCH 0x7a56d4 _ZNK16CGoogleLicensing9GetReasonEv
// MATCH 0x7a56dc _ZNK16CGoogleLicensing6IsDoneEv
// MATCH 0x7a56ec _ZNK16CGoogleLicensing12IsUnlicensedEv
// MATCH 0x7a5140 _Z15CreateLicensingv
// MATCH 0x7a54f0 _ZN16CGoogleLicensing17StartLicenseCheckERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// Asks Google Play if the game was bought.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "java_class.h"
#include "assert_reporter.h"

bool _NKAssert(bool ok, const char *message, const char *file, const char *function, int line);

class ILicensing {
public:
  enum eState { NOT_LICENSED = 0, UNKNOWN = 1, LICENSED = 2, CHECKING = 3 };

  virtual ~ILicensing() {}
  virtual int GetReason() const = 0;
  virtual bool IsDone() const = 0;
  virtual bool IsUnlicensed() const = 0;
  virtual void StartLicenseCheck(const std::string &key) = 0;
};

class CGoogleLicensing : public ILicensing {
public:
  CGoogleLicensing();
  ~CGoogleLicensing();
  int GetReason() const;
  bool IsDone() const;
  bool IsUnlicensed() const;
  void StartLicenseCheck(const std::string &key);
  void Init();
  void SetResult(eState to, int why) {
    state = to;
    reason = why;
  }

private:
  eState state;  // +0x8
  int reason;    // +0xc
};

CGoogleLicensing *gLicensingInstance = NULL;
CJavaClass *checker = NULL;

// The name is the binary's (scrambled).
void ox94jnabared(JNIEnv *env, jobject object, jint result, jint reason) {
  switch (result) {
    case -1:
      if (gLicensingInstance) gLicensingInstance->SetResult(ILicensing::NOT_LICENSED, reason);
      break;
    case 1:
      if (gLicensingInstance) gLicensingInstance->SetResult(ILicensing::LICENSED, reason);
      break;
    default:
      if (gLicensingInstance) gLicensingInstance->SetResult(ILicensing::UNKNOWN, reason);
      break;
  }
}

ILicensing *CreateLicensing() { return new CGoogleLicensing; }

CGoogleLicensing::CGoogleLicensing() : state(NOT_LICENSED) { Init(); }

void CGoogleLicensing::Init() {
  if (gLicensingInstance != NULL) {
    _NKAssert(false, "gLicensingInstance not NULL", "Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x62);
  }
  gLicensingInstance = this;
  if (checker) return;
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x6c, "No JNI Environment");
    return;
  }
  JNINativeMethod method = {"nativeLicenseResult", "(II)V", (void *)ox94jnabared};
  CJavaClass type("com/ninjakiwi/LicenseChecker");
  if (env->RegisterNatives(type.GetClass(), &method, 1) != 0) {
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x79,
                                        "Failed to link native methods with java methods");
    if (checker) {
      delete checker;
      checker = NULL;
    }
    return;
  }
  checker = new CJavaClass("com/ninjakiwi/GoogleLicenseChecker");
  if (!checker->Init("()V")) {
    if (checker) {
      delete checker;
      checker = NULL;
    }
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x82, "Failed to init license checker");
  }
}

CGoogleLicensing::~CGoogleLicensing() {
  gLicensingInstance = NULL;
  if (checker) {
    delete checker;
    checker = NULL;
  }
}

void CGoogleLicensing::StartLicenseCheck(const std::string &key) {
  if (state == CHECKING) return;
  if (!checker) {
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x49, "No license checker created");
    return;
  }
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x50, "No JNI Environment");
    return;
  }
  eState before = state;
  state = CHECKING;
  jstring text = env->NewStringUTF(key.c_str());
  if (!checker->Call("check", "(Ljava/lang/String;)V", (void *)NULL, text)) {
    state = before;
    NKAssertReporter::Instance().Report("Platform/Droid/GoogleLicensing.cpp", __PRETTY_FUNCTION__, 0x5b, "Failed to initiate license check");
  }
}

int CGoogleLicensing::GetReason() const { return reason; }
bool CGoogleLicensing::IsDone() const { return state != CHECKING; }
bool CGoogleLicensing::IsUnlicensed() const { return state == NOT_LICENSED; }
