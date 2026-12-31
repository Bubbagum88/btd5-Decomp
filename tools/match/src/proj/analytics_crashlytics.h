// The analytics service that hands everything to Firebase Crashlytics (class name from the binary).
#pragma once
#include "analytics.h"

class DGAnalytics_Crashlytics : public IAnalytics {
public:
  DGAnalytics_Crashlytics();                                                      // 0x771a64
  virtual ~DGAnalytics_Crashlytics();                                             // 0x771a80
  virtual void Start(const std::string &key, const SAnalyticsConfig &config);     // 0x771ad0
  virtual void Log(const std::string &text);                                      // 0x771d28
  virtual void SetUserID(const std::string &id);                                  // 0x771f50
  virtual void SetValue(const std::string &name, const std::string &value);       // 0x772178
};
