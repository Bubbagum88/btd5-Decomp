// What the game reports to its analytics services (0x76fcf8-0x7773bc). DGAnalytics, SetSessionID, IAnalytics and
// SetUserConsent are names from the binary; the others are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "events.h"
#include "string_helper.h"

struct SPrice {
  double value;
  SPrice() : value(0) {}
  SPrice(double value, const char *currency) : value(value), currency(currency) {}
  std::string currency;
};

class CTrackingEvent {
public:
  CTrackingEvent(std::string name);                     // 0x7711e0
  ~CTrackingEvent();                                    // 0x7712a8
  CTrackingEvent &Add(const std::string &key, const std::string &value);    // 0x38ec48
  template <class T> CTrackingEvent &Add(const std::string &key, T value);  // 0x38eda0 for int
  // First a name, then its value.
  CTrackingEvent &operator<<(const std::string &text);  // 0x38e1b8
  CTrackingEvent &operator<<(int value);                // 0x427884, a value written as "%d"

  std::string GetName() const { return name; }
  SPrice GetPrice() const { return price; }

  bool named;                                 // false after a name
  std::string key;                            // +0x8
  std::string name;                           // +0x20
  bool failed;                                // +0x38
  SPrice price;                               // +0x40
  std::map<std::string, std::string> values;  // +0x60
};

template <class T> CTrackingEvent &CTrackingEvent::Add(const std::string &key, T value) {
  values.insert(std::make_pair(key, StringHelper::Format("%d", value)));
  return *this;
}

struct SAnalyticsConfig {
  int unknown0;
  int build;
  std::string version;  // +0x8
};

// One analytics service.
class IAnalytics {
public:
  IAnalytics() {}
  virtual ~IAnalytics() {}
  virtual void Start(const std::string &key, const SAnalyticsConfig &config) { this->key = key; }
  virtual void Log(const std::string &text) {}
  virtual void SetUserID(const std::string &id) {}
  virtual void Unknown28() {}
  virtual void Unknown30() {}
  virtual void Unknown38() {}
  virtual void Unknown40() {}
  virtual void SetUserConsent(bool consent) {
    LogProblem(0, "Setting consent unhandled by this interface", "./Analytics/DGAnalytics.h", __PRETTY_FUNCTION__, 57);
  }
  virtual void Purchase(const std::string &name, const std::map<std::string, std::string> &values, SPrice price, int level) {}
  virtual void Unknown58(const std::string &a, const std::string &b) {}
  virtual void Unknown60(const std::string &a, const std::string &b) {}
  virtual void Event(std::string user, const CTrackingEvent &event, int priority) {}
  virtual void SetValue(const std::string &name, const std::string &value) {}
  virtual void Unknown78() {}
  virtual void Unknown80() {}
  virtual bool Accepts(unsigned services) { return services >> 1 & 1; }
  virtual void SetDoNotTrack(int value) { doNotTrack = value; }

  std::string GetKey() const { return key; }

  bool started;     // +0x8
  int doNotTrack;
  std::string key;  // +0x10
};

// Which of the eight event levels are sent.
class CAnalyticsLevels {
public:
  struct SLevel {
    int level;
    bool enabled;
    int percent;
    int priority;
    SLevel(int l, bool e, int p, int q) : level(l), enabled(e), percent(p), priority(q) {}
  };
  CAnalyticsLevels();                 // 0x771594
  const SLevel &Get(unsigned level);  // 0x77170c

private:
  std::vector<SLevel> levels;
};

class DGAnalytics {
public:
  static DGAnalytics *Get();                                                                                       // 0x770200
  void AddService(IAnalytics *service, const std::string &key, const SAnalyticsConfig &config, bool start);        // 0x770294
  IAnalytics *Find(const std::string &key);                                                                        // 0x770508
  IAnalytics *FindService(std::string key) { return Find(key); }
  void Log(const std::string &format, ...);                                                                        // 0x770650
  void Unknown7707e0();                                                                                            // 0x7707e0
  void Unknown770824();                                                                                            // 0x770824
  void Close();                                                                                                    // 0x770868
  void Purchase(std::string name, const std::map<std::string, std::string> &values, SPrice price, int level, int services);  // 0x7708cc
  void Unknown7709dc(const std::string &a, const std::string &b);                                                  // 0x7709dc
  void Unknown770a50(const std::string &a, const std::string &b);                                                  // 0x770a50
  void SetValue(const std::string &name, const std::string &value);                                                // 0x770ac4
  void Send(const CTrackingEvent &event, bool purchase, int level, int services);                                  // 0x770b28
  std::string GetUser();                                                                                           // 0x770cd8
  std::string GetUnlinkedUser();                                                                                   // 0x770e68
  void SetSessionID(int32_t id);                                                                                   // 0x770ef8

private:
  void PurchaseOf(const CTrackingEvent &event, int level, int mask) {
    Purchase(event.GetName(), event.values, event.GetPrice(), level, mask);
  }
  void SendAll(const CTrackingEvent &event, int priority, int mask) {
    for (std::vector<IAnalytics *>::iterator end = services.end(), i = services.begin(); i != end; ++i) {
      if ((*i)->started && (*i)->Accepts(mask)) (*i)->Event(GetUser(), event, priority);
    }
  }

  struct SWaiting {
    std::string key;
    SAnalyticsConfig config;
    IAnalytics *service;
    SWaiting(const std::string &k, const SAnalyticsConfig &c, IAnalytics *s) : key(k), config(c), service(s) {}
  };

  DGAnalytics() : enabled(true), everything(false), session(0) {}

  bool enabled;
  bool everything;                    // send all levels
  int32_t session;                    // +0x4
  std::vector<IAnalytics *> services;  // +0x8
  std::vector<SWaiting> waiting;      // +0x20
  CAnalyticsLevels levels;            // +0x38
};
