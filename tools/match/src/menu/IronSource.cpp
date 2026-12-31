// The ads of ironSource through its Java part. The class names, the names of the native functions and of most methods are in
// the binary, member names are ours.
// MATCH 0x7b005c _GLOBAL__sub_I_IronSource.cpp
// MATCH 0x7b04bc _Z29nativeOnRewardedVideoAdOpenedP7_JNIEnvP8_jobject
// MATCH 0x7b04c0 _Z29nativeOnRewardedVideoAdClosedP7_JNIEnvP8_jobject
// MATCH 0x7b04d4 _Z40nativeOnRewardedVideoAvailabilityChangedP7_JNIEnvP8_jobjecth
// MATCH 0x7b04d8 _Z33nativeOnRewardedVideoAdShowFailedP7_JNIEnvP8_jobject
// MATCH 0x7b0504 _Z31nativeOnRewardedVideoAdRewardedP7_JNIEnvP8_jobjectP8_jstringi
// MATCH 0x7b061c _Z27nativeOnInterstitialAdReadyP7_JNIEnvP8_jobject
// MATCH 0x7b062c _Z32nativeOnInterstitialAdLoadFailedP7_JNIEnvP8_jobject
// MATCH 0x7b063c _Z28nativeOnInterstitialAdOpenedP7_JNIEnvP8_jobject
// MATCH 0x7b0640 _Z28nativeOnInterstitialAdClosedP7_JNIEnvP8_jobject
// MATCH 0x7b0654 _Z35nativeOnInterstitialAdShowSucceededP7_JNIEnvP8_jobject
// MATCH 0x7b0658 _Z32nativeOnInterstitialAdShowFailedP7_JNIEnvP8_jobject
// MATCH 0x7b0684 _ZN18C_IronSourceNative4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE14sAdPrivacyData
// MATCH 0x7b0a48 _ZN18C_IronSourceNative14ShowRewardedAdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b0b90 _ZN18C_IronSourceNative18LookForRewardedAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b0d98 _ZN18C_IronSourceNative17ShowNonRewardedAdEv
// MATCH 0x7b0e98 _ZN18C_IronSourceNative21LookForNonRewardedAdsEv
// MATCH 0x7b0fc8 _ZN18C_IronSourceNative13ShowOfferwallEv
// MATCH 0x7b10d0 _ZN18C_IronSourceNative16LookForOfferwallEv
// MATCH 0x7b1270 _ZN18C_IronSourceNative13InitAdQualityENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b1520 _ZN21C_IronSourceInterfaceC2EP11C_AdManagerRK13sCurrencyData
// MATCH 0x7b15a4 _ZN21C_IronSourceInterface4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b16cc _ZN21C_IronSourceInterface15ShowNonRewardedEv
// MATCH 0x7b16fc _ZN21C_IronSourceInterface12ShowRewardedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b17a8 _ZN21C_IronSourceInterface13ShowOfferwallEv
// MATCH 0x7b17d8 _ZN21C_IronSourceInterface6UpdateEf
// MATCH 0x7b17dc _ZN21C_IronSourceInterface9_FetchAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b18f0 _ZN21C_IronSourceInterface3vf3Ev
// MATCH 0x7b18f4 _ZN21C_IronSourceInterface13ShowTestSuiteEv
// MATCH 0x7b1934 _ZN21C_IronSourceInterfaceD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include "../hud/assert_reporter.h"
#include "iron_source.h"
#include "java_class.h"

#define REPORT(line, ...) \
  NKAssertReporter::Instance().Report("AdServer/Android/IronSource/IronSource.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

// Only what this file uses, the whole class is in src/online/.
class NKManager {
public:
  NKManager();                                     // 0x7f6700
  static NKManager *Get() {
    if (instance == NULL) instance = new NKManager();
    return instance;
  }
  int GetAppID();                                  // 0x7f6a28
  std::string GetPlayer() const { return player; }

  char pad0[0x78];
  std::string player;                              // +0x78, a guess
  __attribute__((visibility("default"))) static NKManager *instance;
};
std::string GetAdUserID(int appID, const std::string &player);  // 0x8a123c, a hash of both

class C_IronSourceNative {
public:
  C_IronSourceNative() : java(0), rewarded(0), nonRewarded(0), offerwall(0) {}
  void Init(std::string appID, sAdPrivacyData privacy);  // 0x7b0684
  void ShowRewardedAd(const std::string &placement);     // 0x7b0a48
  void LookForRewardedAds(const std::string &placement);  // 0x7b0b90
  void ShowNonRewardedAd();                        // 0x7b0d98
  void LookForNonRewardedAds();                    // 0x7b0e98
  void ShowOfferwall();                            // 0x7b0fc8
  void LookForOfferwall();                         // 0x7b10d0
  void InitAdQuality(std::string appID);           // 0x7b1270
  void Release() {
    if (java) {
      delete java;
      java = 0;
    }
  }
  void OfferwallAvailable(bool available) {
    if (!offerwall) {
      REPORT(385, "IS Offerwall interface is null");
      return;
    }
    if (available)
      offerwall->OnLoaded();
    else
      offerwall->OnNotLoaded();
  }
  void Rewarded(std::string placement, int amount) { rewarded->OnRewarded(amount); }

  CJavaClass *java;
  C_AdInterface *rewarded, *nonRewarded, *offerwall;  // +0x8
};

static C_IronSourceNative *native;                 // 0xbe80b0

void nativeOnRewardedVideoAdOpened(JNIEnv *env, jobject self) {}
void nativeOnRewardedVideoAdClosed(JNIEnv *env, jobject self) { native->rewarded->OnEnded(false); }
void nativeOnRewardedVideoAvailabilityChanged(JNIEnv *env, jobject self, jboolean available) {}
void nativeOnRewardedVideoAdShowFailed(JNIEnv *env, jobject self) {
  C_IronSourceNative *n = native;
  n->rewarded->OnNotLoaded();
  n->rewarded->OnShowFailed();
  n->rewarded->OnEnded(true);
}
void nativeOnRewardedVideoAdRewarded(JNIEnv *env, jobject self, jstring placement, jint amount) {
  const char *text = env->GetStringUTFChars(placement, 0);
  native->Rewarded(text, amount);
  env->ReleaseStringUTFChars(placement, text);
}
void nativeOnInterstitialAdReady(JNIEnv *env, jobject self) { native->nonRewarded->OnLoaded(); }
void nativeOnInterstitialAdLoadFailed(JNIEnv *env, jobject self) { native->nonRewarded->OnNotLoaded(); }
void nativeOnInterstitialAdOpened(JNIEnv *env, jobject self) {}
void nativeOnInterstitialAdClosed(JNIEnv *env, jobject self) { native->nonRewarded->OnEnded(false); }
void nativeOnInterstitialAdShowSucceeded(JNIEnv *env, jobject self) {}
void nativeOnInterstitialAdShowFailed(JNIEnv *env, jobject self) {
  C_IronSourceNative *n = native;
  n->nonRewarded->OnNotLoaded();
  n->nonRewarded->OnShowFailed();
  n->nonRewarded->OnEnded(true);
}

void C_IronSourceNative::Init(std::string appID, sAdPrivacyData privacy) {
  java = new CJavaClass("com/ninjakiwi/IronSourceInterface");
  if (!java) {
    REPORT(117, "JNI Class is null");
    return;
  }
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(124, "No JNI environment");
    Release();
    return;
  }
  JNINativeMethod methods[] = {
      {"nativeOnRewardedVideoAdOpened", "()V", (void *)nativeOnRewardedVideoAdOpened},
      {"nativeOnRewardedVideoAdClosed", "()V", (void *)nativeOnRewardedVideoAdClosed},
      {"nativeOnRewardedVideoAvailabilityChanged", "(Z)V", (void *)nativeOnRewardedVideoAvailabilityChanged},
      {"nativeOnRewardedVideoAdShowFailed", "()V", (void *)nativeOnRewardedVideoAdShowFailed},
      {"nativeOnRewardedVideoAdRewarded", "(Ljava/lang/String;I)V", (void *)nativeOnRewardedVideoAdRewarded},
      {"nativeOnInterstitialAdReady", "()V", (void *)nativeOnInterstitialAdReady},
      {"nativeOnInterstitialAdLoadFailed", "()V", (void *)nativeOnInterstitialAdLoadFailed},
      {"nativeOnInterstitialAdOpened", "()V", (void *)nativeOnInterstitialAdOpened},
      {"nativeOnInterstitialAdClosed", "()V", (void *)nativeOnInterstitialAdClosed},
      {"nativeOnInterstitialAdShowSucceeded", "()V", (void *)nativeOnInterstitialAdShowSucceeded},
      {"nativeOnInterstitialAdShowFailed", "()V", (void *)nativeOnInterstitialAdShowFailed},
  };
  if (env->RegisterNatives(java->GetClass(), methods, sizeof(methods) / sizeof(methods[0])) != 0) {
    REPORT(150, "IronSource Failed to link native methods with java methods");
    Release();
    return;
  }
  jstring app = env->NewStringUTF(appID.c_str());
  std::string user = "";
  {
    NKManager *manager = NKManager::Get();
    std::string player = manager->player;
    user = GetAdUserID(manager->GetAppID(), player);
  }
  jstring id = env->NewStringUTF(user.c_str());
  if (!java->CallStatic("init", "(Ljava/lang/String;Ljava/lang/String;IZZ)V", (void *)0, app, id, privacy.audience, privacy.coppa,
                        privacy.unknown9)) {
    REPORT(177, "Failed to initialise IronSource");
  }
}

void C_IronSourceNative::ShowRewardedAd(const std::string &placement) {
  if (rewarded->GetState() != ADSTATE_ADREADY) return;
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(203, "No JNI environment");
    return;
  }
  jstring text = env->NewStringUTF(placement.c_str());
  java->CallStatic("showRewardedVideo", "(Ljava/lang/String;)V", (void *)0, text);
  rewarded->OnStarted();
}

void C_IronSourceNative::LookForRewardedAds(const std::string &placement) {
  if (!rewarded) {
    REPORT(218, "C_IronSourceNative::LookForRewardedAds m_pRewardedInterface is null");
    return;
  }
  if (!(rewarded->GetState() == ADSTATE_INIT || rewarded->GetState() == ADSTATE_NOFILL)) return;
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(227, "No JNI environment");
    return;
  }
  if (!java) {
    REPORT(233, "JNI Class is null");
    return;
  }
  jstring text = env->NewStringUTF(placement.c_str());
  bool available = false;
  java->CallStatic("isRewardedVideoAvailable", "(Ljava/lang/String;)Z", &available, text);
  if (available)
    rewarded->OnLoaded();
  else
    rewarded->OnNotLoaded();
}

void C_IronSourceNative::ShowNonRewardedAd() {
  if (nonRewarded->GetState() != ADSTATE_ADREADY) return;
  if (!java) {
    REPORT(286, "JNI Class is null");
    return;
  }
  java->CallStatic("showInterstitial", "()V", (void *)0);
  nonRewarded->OnStarted();
}

void C_IronSourceNative::LookForNonRewardedAds() {
  if (!nonRewarded) {
    REPORT(298, "C_IronSourceNative::LookForNonRewardedAds, m_pNonRewardedInterface is null");
    return;
  }
  if (!(nonRewarded->GetState() == ADSTATE_INIT || nonRewarded->GetState() == ADSTATE_NOFILL)) return;
  nonRewarded->OnLoading();
  if (!java) {
    REPORT(308, "JNI Class is null");
    return;
  }
  java->CallStatic("loadInterstitial", "()V", (void *)0);
}

void C_IronSourceNative::ShowOfferwall() {
  if (!offerwall) {
    REPORT(350, "IS Offerwall interface is null");
    return;
  }
  if (offerwall->GetState() != ADSTATE_ADREADY) return;
  java->CallStatic("showOfferwall", "()V", (void *)0);
  offerwall->OnStarted();
}

void C_IronSourceNative::LookForOfferwall() {
  if (!offerwall) {
    REPORT(364, "IS Offerwall interface is null");
    return;
  }
  if (!(offerwall->GetState() == ADSTATE_INIT || offerwall->GetState() == ADSTATE_NOFILL)) return;
  if (!java) {
    REPORT(372, "JNI Class is null");
    return;
  }
  bool available = false;
  java->CallStatic("isOfferwallAvailable", "()Z", &available);
  OfferwallAvailable(available);
}

void C_IronSourceNative::InitAdQuality(std::string appID) {
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    REPORT(443, "No JNI environment");
    return;
  }
  if (!java) {
    REPORT(449, "JNI Class is null");
    return;
  }
  std::string user = "";
  {
    NKManager *manager = NKManager::Get();
    std::string player = manager->player;
    user = GetAdUserID(manager->GetAppID(), player);
  }
  jstring id = env->NewStringUTF(user.c_str());
  jstring app = env->NewStringUTF(appID.c_str());
  java->CallStatic("initAdQuality", "(Ljava/lang/String;Ljava/lang/String;Z)V", (void *)0, app, id, false);
}

C_IronSourceInterface::C_IronSourceInterface(C_AdManager *m, const sCurrencyData &c)
    : C_AdInterface(m, "IronSource", c), unknownac(0), unknownb0(0) {}

void C_IronSourceInterface::Init(std::string appID) {
  if (!native) {
    native = new C_IronSourceNative();
    native->Init(appID, manager->GetPrivacy());
  }
  if (native) {
    switch (format) {
      case kRewarded: native->rewarded = this; break;
      case kNonRewarded: native->nonRewarded = this; break;
      case kOfferwall: native->offerwall = this; break;
    }
    native->InitAdQuality(appID);
  }
  OnInitialised();
  unknownac = 6;
}

bool C_IronSourceInterface::ShowNonRewarded() {
  if (state != ADSTATE_ADREADY) return false;
  if (native) native->ShowNonRewardedAd();
  return true;
}

bool C_IronSourceInterface::ShowRewarded(const tRewardTypeKey &reward) {
  if (state != ADSTATE_ADREADY) return false;
  std::string placement = GetPlacement(reward);
  if (native) native->ShowRewardedAd(placement);
  return true;
}

bool C_IronSourceInterface::ShowOfferwall() {
  if (state != ADSTATE_ADREADY) return false;
  if (native) native->ShowOfferwall();
  return true;
}

void C_IronSourceInterface::Update(float dt) {}

void C_IronSourceInterface::_FetchAds(const tRewardTypeKey &reward) {
  if (!native) {
    REPORT(582, "C_IronSourceInterface::_FetchAds native interface null");
    return;
  }
  if (!(state == ADSTATE_INIT || state == ADSTATE_NOFILL)) return;
  switch (format) {
    case kRewarded: {
      std::string placement = GetPlacement(reward);
      native->LookForRewardedAds(placement);
      break;
    }
    case kNonRewarded: native->LookForNonRewardedAds(); break;
    case kOfferwall: native->LookForOfferwall(); break;
  }
  unknownac = 30;
}

void C_IronSourceInterface::vf3() {}

void C_IronSourceInterface::ShowTestSuite() {
  if (!native) REPORT(627, "Native interface null");
}
