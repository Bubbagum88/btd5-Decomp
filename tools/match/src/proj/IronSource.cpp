// BTD5
// MATCH 0x7b0b90 _ZN18C_IronSourceNative18LookForRewardedAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b17dc _ZN21C_IronSourceInterface9_FetchAdsERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b1270 _ZN18C_IronSourceNative13InitAdQualityENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7aff38 __cxx_global_array_dtor
// MATCH 0x7b0684 _ZN18C_IronSourceNative4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE14sAdPrivacyData
// MATCH 0x7b0e98 _ZN18C_IronSourceNative21LookForNonRewardedAdsEv
// MATCH 0x7b10d0 _ZN18C_IronSourceNative16LookForOfferwallEv
// MATCH 0x7b1520 _ZN21C_IronSourceInterfaceC2EP11C_AdManagerRK13sCurrencyData
// MATCH 0x7b005c _GLOBAL__sub_I_IronSource.cpp
// MATCH 0x749a20 _ZN13C_AdInterface7IsReadyEv
// MATCH 0x749a2c _ZN13C_AdInterface7OnPauseEv
// MATCH 0x749a30 _ZN13C_AdInterface8OnResumeEv
// MATCH 0x749a44 _ZN13C_AdInterface9Unknown58Ev
// MATCH 0x7b16cc _ZN21C_IronSourceInterface16ShowInterstitialEv
// MATCH 0x7b17a8 _ZN21C_IronSourceInterface13ShowOfferwallEv
// MATCH 0x7b17d8 _ZN21C_IronSourceInterface6UpdateEf
// MATCH 0x7b18f0 _ZN21C_IronSourceInterface9Unknown18Ev
// MATCH 0x7b18f4 _ZN21C_IronSourceInterface13ShowTestSuiteEv
// MATCH 0x7b1934 _ZN21C_IronSourceInterfaceD0Ev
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
// MATCH 0x7b0a48 _ZN18C_IronSourceNative14ShowRewardedAdERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b0d98 _ZN18C_IronSourceNative17ShowNonRewardedAdEv
// MATCH 0x7b0fc8 _ZN18C_IronSourceNative13ShowOfferwallEv
// MATCH 0x7b16fc _ZN21C_IronSourceInterface12ShowRewardedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7b15a4 _ZN21C_IronSourceInterface4InitENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// The ironSource advertisements: the game's side and the calls into its Java library.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <jni.h>
#include "assert_reporter.h"
#include "iron_source.h"
#include "java_class.h"
#include "session.h"

#define IRON_SOURCE_FILE "AdServer/Android/IronSource/IronSource.cpp"
#define PROBLEM(line, text) NKAssertReporter::Instance().Report(IRON_SOURCE_FILE, __PRETTY_FUNCTION__, line, text)

std::string GetAnonymousID(int app, const std::string &device);  // 0x8a123c, name is a guess

class C_IronSourceNative {
public:
  C_IronSourceNative() : java(0), rewarded(0), nonRewarded(0), offerwall(0) {}
  void Init(std::string appKey, sAdPrivacyData privacy);
  void InitAdQuality(std::string appKey);
  void ShowRewardedAd(const std::string &placement);
  void LookForRewardedAds(const std::string &placement);
  void ShowNonRewardedAd();
  void LookForNonRewardedAds();
  void ShowOfferwall();
  void LookForOfferwall();
  void OfferwallAvailable(bool available) {
    if (offerwall == 0) {
      PROBLEM(0x181, "IS Offerwall interface is null");
      return;
    }
    if (available)
      offerwall->OnLoaded();
    else
      offerwall->OnFailed();
  }
  void OnRewarded(std::string placement, int amount) { rewarded->OnReward(amount); }
  void Failed(C_AdInterface *ad) {}
  void SetInterface(C_AdInterface *ad) {
    switch (ad->format) {
    case AD_REWARDED: rewarded = ad; break;
    case AD_INTERSTITIAL: nonRewarded = ad; break;
    case AD_OFFERWALL: offerwall = ad; break;
    }
  }

  CJavaClass *java;
  C_AdInterface *rewarded;       // +0x8
  C_AdInterface *nonRewarded;    // +0x10
  C_AdInterface *offerwall;      // +0x18
};

static C_IronSourceNative *native;

void nativeOnRewardedVideoAdOpened(JNIEnv *env, jobject self) {}
void nativeOnRewardedVideoAdClosed(JNIEnv *env, jobject self) { native->rewarded->OnEnded(false); }
void nativeOnRewardedVideoAvailabilityChanged(JNIEnv *env, jobject self, jboolean available) {}
void nativeOnRewardedVideoAdShowFailed(JNIEnv *env, jobject self) {
  C_IronSourceNative *n = native;
  n->rewarded->OnFailed();
  n->rewarded->OnClicked();
  n->rewarded->OnEnded(true);
}
void nativeOnRewardedVideoAdRewarded(JNIEnv *env, jobject self, jstring placement, jint amount) {
  const char *text = env->GetStringUTFChars(placement, 0);
  native->OnRewarded(text, amount);
  env->ReleaseStringUTFChars(placement, text);
}
void nativeOnInterstitialAdReady(JNIEnv *env, jobject self) { native->nonRewarded->OnLoaded(); }
void nativeOnInterstitialAdLoadFailed(JNIEnv *env, jobject self) { native->nonRewarded->OnFailed(); }
void nativeOnInterstitialAdOpened(JNIEnv *env, jobject self) {}
void nativeOnInterstitialAdClosed(JNIEnv *env, jobject self) { native->nonRewarded->OnEnded(false); }
void nativeOnInterstitialAdShowSucceeded(JNIEnv *env, jobject self) {}
void nativeOnInterstitialAdShowFailed(JNIEnv *env, jobject self) {
  C_IronSourceNative *n = native;
  n->nonRewarded->OnFailed();
  n->nonRewarded->OnClicked();
  n->nonRewarded->OnEnded(true);
}

void C_IronSourceNative::Init(std::string appKey, sAdPrivacyData privacy) {
  java = new CJavaClass("com/ninjakiwi/IronSourceInterface");
  if (java == 0) {
    PROBLEM(0x75, "JNI Class is null");
    return;
  }
  JNIEnv *env = GetJNIEnv();
  if (env == 0) {
    PROBLEM(0x7c, "No JNI environment");
    if (java) {
    delete java;
    java = 0;
 }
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
    PROBLEM(0x96, "IronSource Failed to link native methods with java methods");
    if (java) {
    delete java;
    java = 0;
 }
    return;
  }
  jstring key = env->NewStringUTF(appKey.c_str());
  std::string id = "";
  {
    CUserManager *users = CUserManager::Get();
    std::string device = users->GetDeviceID();
    id = GetAnonymousID(users->GetAppID(), device);
  }
  jstring user = env->NewStringUTF(id.c_str());
  if (!java->CallStatic("init", "(Ljava/lang/String;Ljava/lang/String;IZZ)V", (void *)0, key, user, privacy.audience, privacy.coppa,
                        privacy.isTest))
    PROBLEM(0xb1, "Failed to initialise IronSource");
}

void C_IronSourceNative::ShowRewardedAd(const std::string &placement) {
  if (rewarded->state != C_AdInterface::ADREADY) return;
  JNIEnv *env = GetJNIEnv();
  if (env == 0) {
    PROBLEM(0xcb, "No JNI environment");
    return;
  }
  jstring name = env->NewStringUTF(placement.c_str());
  java->CallStatic("showRewardedVideo", "(Ljava/lang/String;)V", (void *)0, name);
  rewarded->OnShown();
}

void C_IronSourceNative::LookForRewardedAds(const std::string &placement) {
  if (rewarded == 0) {
    PROBLEM(0xda, "C_IronSourceNative::LookForRewardedAds m_pRewardedInterface is null");
    return;
  }
  if (rewarded->state != C_AdInterface::INIT && rewarded->state != C_AdInterface::NOFILL) return;
  JNIEnv *env = GetJNIEnv();
  if (env == 0) {
    PROBLEM(0xe3, "No JNI environment");
    return;
  }
  if (java == 0) {
    PROBLEM(0xe9, "JNI Class is null");
    return;
  }
  jstring name = env->NewStringUTF(placement.c_str());
  bool available = false;
  java->CallStatic("isRewardedVideoAvailable", "(Ljava/lang/String;)Z", &available, name);
  if (available)
    rewarded->OnLoaded();
  else
    rewarded->OnFailed();
}

void C_IronSourceNative::ShowNonRewardedAd() {
  if (nonRewarded->state != C_AdInterface::ADREADY) return;
  if (java == 0) {
    PROBLEM(0x11e, "JNI Class is null");
    return;
  }
  java->CallStatic("showInterstitial", "()V", (void *)0);
  nonRewarded->OnShown();
}

void C_IronSourceNative::LookForNonRewardedAds() {
  if (nonRewarded == 0) {
    PROBLEM(0x12a, "C_IronSourceNative::LookForNonRewardedAds, m_pNonRewardedInterface is null");
    return;
  }
  if (nonRewarded->state != C_AdInterface::INIT && nonRewarded->state != C_AdInterface::NOFILL) return;
  nonRewarded->OnLoading();
  if (java == 0) {
    PROBLEM(0x134, "JNI Class is null");
    return;
  }
  java->CallStatic("loadInterstitial", "()V", (void *)0);
}

void C_IronSourceNative::ShowOfferwall() {
  if (offerwall == 0) {
    PROBLEM(0x15e, "IS Offerwall interface is null");
    return;
  }
  if (offerwall->state != C_AdInterface::ADREADY) return;
  java->CallStatic("showOfferwall", "()V", (void *)0);
  offerwall->OnShown();
}

void C_IronSourceNative::LookForOfferwall() {
  if (offerwall == 0) {
    PROBLEM(0x16c, "IS Offerwall interface is null");
    return;
  }
  if (offerwall->state != C_AdInterface::INIT && offerwall->state != C_AdInterface::NOFILL) return;
  if (java == 0) {
    PROBLEM(0x174, "JNI Class is null");
    return;
  }
  bool available = false;
  java->CallStatic("isOfferwallAvailable", "()Z", &available);
  OfferwallAvailable(available);
}

void C_IronSourceNative::InitAdQuality(std::string appKey) {
  JNIEnv *env = GetJNIEnv();
  if (env == 0) {
    PROBLEM(0x1bb, "No JNI environment");
    return;
  }
  if (java == 0) {
    PROBLEM(0x1c1, "JNI Class is null");
    return;
  }
  std::string id = "";
  {
    CUserManager *users = CUserManager::Get();
    std::string device = users->GetDeviceID();
    id = GetAnonymousID(users->GetAppID(), device);
  }
  jstring user = env->NewStringUTF(id.c_str());
  jstring key = env->NewStringUTF(appKey.c_str());
  java->CallStatic("initAdQuality", "(Ljava/lang/String;Ljava/lang/String;Z)V", (void *)0, key, user, false);
}

C_IronSourceInterface::C_IronSourceInterface(C_AdManager *manager, const sCurrencyData &currency)
    : C_AdInterface(manager, "IronSource", currency), next() {}

void C_IronSourceInterface::Init(std::string appKey) {
  if (native == 0) {
    native = new C_IronSourceNative;
    native->Init(appKey, manager->privacy);
  }
  if (native) {
    native->SetInterface(this);
    native->InitAdQuality(appKey);
  }
  OnReady();
  next.seconds = 6;
}

bool C_IronSourceInterface::ShowInterstitial() {
  if (state != ADREADY) return false;
  if (native) native->ShowNonRewardedAd();
  return true;
}

bool C_IronSourceInterface::ShowRewarded(const tRewardTypeKey &key) {
  if (state != ADREADY) return false;
  std::string placement = GetPlacement(key);
  if (native) native->ShowRewardedAd(placement);
  return true;
}

bool C_IronSourceInterface::ShowOfferwall() {
  if (state != ADREADY) return false;
  if (native) native->ShowOfferwall();
  return true;
}

void C_IronSourceInterface::Update(float dt) {}

void C_IronSourceInterface::_FetchAds(const tRewardTypeKey &key) {
  if (native == 0) {
    PROBLEM(0x246, "C_IronSourceInterface::_FetchAds native interface null");
    return;
  }
  if (state == INIT || state == NOFILL) {
    switch (format) {
    case AD_REWARDED: {
      std::string placement = GetPlacement(key);
      native->LookForRewardedAds(placement);
      break;
    }
    case AD_INTERSTITIAL: native->LookForNonRewardedAds(); break;
    case AD_OFFERWALL: native->LookForOfferwall(); break;
    }
    next.seconds = 30;
  }
}

void C_IronSourceInterface::Unknown18() {}

void C_IronSourceInterface::ShowTestSuite() {
  if (native == 0) PROBLEM(0x273, "Native interface null");
}
