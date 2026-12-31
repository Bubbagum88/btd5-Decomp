// The ads of ironSource. C_IronSourceInterface and C_IronSourceNative are in the binary, member names are ours.
#pragma once
#include "ads.h"

class C_IronSourceInterface : public C_AdInterface {
public:
  C_IronSourceInterface(C_AdManager *m, const sCurrencyData &c);  // 0x7b1520
  virtual void vf3();                              // 0x7b18f0
  virtual void _FetchAds(const tRewardTypeKey &reward);  // 0x7b17dc
  virtual bool ShowNonRewarded();                  // 0x7b16cc
  virtual bool ShowRewarded(const tRewardTypeKey &reward);  // 0x7b16fc
  virtual bool ShowOfferwall();                    // 0x7b17a8
  virtual void ShowTestSuite();                    // 0x7b18f4
  virtual void Update(float dt);                   // 0x7b17d8
  void Init(std::string appID);                    // 0x7b15a4
  void Init(const sAdProviderData &p) { Init(p.appID); }

  float unknownac;                                 // seconds, 6 at the start and 30 after a fetch, nothing counts it down
  int unknownb0;
};
