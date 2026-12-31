// The ironSource advertisements. C_IronSourceInterface, C_IronSourceNative and their logged functions are in the
// binary, the other names are ours.
#pragma once
#include <string>
#include "ads.h"

class C_IronSourceInterface : public C_AdInterface {
public:
  C_IronSourceInterface(C_AdManager *manager, const sCurrencyData &currency);  // 0x7b1520
  virtual ~C_IronSourceInterface() {}
  virtual void Unknown18();
  virtual void ShowTestSuite();
  virtual void _FetchAds(const tRewardTypeKey &key);
  virtual bool ShowInterstitial();
  virtual bool ShowRewarded(const tRewardTypeKey &key);
  virtual bool ShowOfferwall();
  virtual void Update(float dt);

  void Init(std::string appKey);                                        // 0x7b15a4

  std::string GetPlacement(const tRewardTypeKey &key) {
    std::string placement = defaultPlacement;
    std::map<std::string, std::string>::iterator i = placements.find(key);
    if (i != placements.end()) placement = i->second;
    return placement;
  }

private:
  struct SWait {
    float seconds;
    int unknown4;
  };
  SWait next;                     // +0xac, never read
};
