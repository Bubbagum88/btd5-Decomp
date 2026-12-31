// BTD5
// MATCH 0x36c170 _ZNSt6__ndk127__tree_balance_after_insertIPNS_16__tree_node_baseIPvEEEEvT_S5_
// MATCH 0x85acd0 _ZN13CTimerTrackerC2Ev
// MATCH 0x85ad10 _ZN13CTimerTrackerD2Ev
// MATCH 0x85adac _ZN13CTimerTrackerD0Ev
// MATCH 0x85ae38 _ZN13CTimerTracker3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK6CTimer
// MATCH 0x85af7c _ZN13CTimerTracker3AddERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_RK6CTimer
// MATCH 0x85b1bc _ZN13CTimerTracker8AddTimerEP6CTimer
// MATCH 0x85ab70 _GLOBAL__sub_I_TimerTracker.cpp
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <map>
#include <vector>

struct CTimer {
  void *vtable;
  double started;
  double elapsed;  // 0x10
};

// Time spent in one part of a frame, with its own parts. Member names are ours.
struct STimedPart {
  typedef std::map<std::string, STimedPart *> Parts;
  STimedPart() : time(0) {}
  double time;                                // 0x00
  Parts parts;  // 0x08
};

typedef STimedPart::Parts Parts;

struct STimedFrame {
  Parts parts;  // 0x00
  double time;                                // 0x18
};

class CTimerTracker {
public:
  CTimerTracker();
  virtual ~CTimerTracker();
  virtual void Add(const std::string &name, const CTimer &timer);
  virtual void Add(const std::string &name, const std::string &part, const CTimer &timer);
  void AddTimer(CTimer *timer);

  std::vector<STimedFrame> frames;            // 0x08
  std::vector<CTimer *> timers;               // 0x20
  Parts parts;  // 0x38
  float unknown50;
  int unknown54;
  float unknown58;
};

CTimerTracker::CTimerTracker() {
  unknown58 = 0.1f;
  unknown50 = 0.1f;
}

CTimerTracker::~CTimerTracker() {}

void CTimerTracker::Add(const std::string &name, const CTimer &timer) {
  Parts::iterator i = parts.find(name);
  if (i == parts.end()) {
    parts.insert(std::pair<std::string, STimedPart *>(name, new STimedPart()));
    i = parts.find(name);
  }
  i->second->time += timer.elapsed;
}

void CTimerTracker::Add(const std::string &name, const std::string &part, const CTimer &timer) {
  Parts::iterator i = parts.find(name);
  if (i == parts.end()) return;
  parts.insert(std::pair<std::string, STimedPart *>(name, new STimedPart()));
  i = parts.find(name);
  Parts::iterator j = i->second->parts.find(part);
  if (j == i->second->parts.end()) {
    i->second->parts.insert(std::pair<std::string, STimedPart *>(part, new STimedPart()));
    j = i->second->parts.find(part);
  }
  j->second->time += timer.elapsed;
}

void CTimerTracker::AddTimer(CTimer *timer) { timers.push_back(timer); }
