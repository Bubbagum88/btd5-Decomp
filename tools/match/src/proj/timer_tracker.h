// Times of the parts of a frame. CTimer, CTimerTracker, CTimerTrackerGraph and ITimerTrackerListener are in the binary, the
// other names are ours.
#pragma once
#include <map>
#include <string>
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
  float time;                                 // 0x18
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
