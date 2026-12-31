// The analytics service that sends the events to the publisher's own server. DGAnalytics_Redshift,
// CProcessAnalyticsQueueEvent and the signatures of HttpComplete and HttpFailed are in the binary, the other names are ours.
#pragma once
#include <deque>
#include <set>
#include <boost/thread/mutex.hpp>
#include <json_spirit_value.h>
#include "analytics.h"
#include "events.h"
#include "http.h"

namespace json_spirit {
std::string write(const Value &value, int options = 0, int precision = 0);
}

class CProcessAnalyticsQueueEvent : public IEvent {};

class DGAnalytics_Redshift : public IHttpCallback, public IAnalytics, public CObserver<CProcessAnalyticsQueueEvent> {
public:
  DGAnalytics_Redshift(IHttpRequestManager *http, CEventManager *events, bool unknown178, bool enabled, bool addSession);  // 0x772d40
  virtual ~DGAnalytics_Redshift();                                                                                         // 0x773098
  virtual void HttpComplete(const SHttpRequest &request);                                                                  // 0x773fe4
  virtual void HttpFailed(const SHttpRequest &request);                                                                    // 0x774604
  virtual void Start(const std::string &key, const SAnalyticsConfig &config);                                              // 0x7746c8
  virtual void Log(const std::string &text);                                                                               // 0x7746f0
  virtual void Event(std::string user, const CTrackingEvent &event, int priority);                                         // 0x7746f8
  virtual void On(CProcessAnalyticsQueueEvent *event, bool *stop);                                                         // 0x775b08

  void SetServer(const std::string &url, const std::string &game, const std::string &skuAddVal);  // 0x77327c
  void SetGame(const std::string &game, int priority);                                            // 0x773330

private:
  void SetURL(std::string address) {
    url = address;
    request.url = url;
  }
  enum eUser { KNOWN = 0, UNKNOWN2 = 2, NO_USER = 3 };
  struct SQueued {
    SQueued() : user(UNKNOWN2) {}
    std::string name;
    json_spirit::Object values;  // +0x18
    std::string id;              // +0x30
    eUser user;                  // +0x48
    int priority;
    std::string fullName;        // +0x50
  };
  void Queue(const SQueued &item);  // 0x773354
  void SendQueue();                 // 0x773468

  SHttpRequest request;             // +0x40
  IHttpRequestManager *http;        // +0x168
  CEventManager *events;            // +0x170
  bool unknown178;
  bool paused;
  bool enabled;
  bool addSession;
  std::string url;                  // +0x180
  std::string games[3];             // +0x198
  int session;                      // +0x1e0, the second it started
  unsigned version;                 // +0x1e4
  std::deque<SQueued> queue;        // +0x1e8
  boost::mutex queueMutex;          // +0x218
  std::set<std::string> disabled;   // +0x240, events the server doesn't want
  boost::mutex disabledMutex;       // +0x258
};
