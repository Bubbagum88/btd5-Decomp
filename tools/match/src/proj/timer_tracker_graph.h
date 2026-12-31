// The times of a frame as a graph. CTimerTrackerGraph and ITimerTrackerListener are in the binary, the other names are ours.
#pragma once
#include "debug_shapes.h"
#include "timer_tracker.h"
#include <boost/shared_ptr.hpp>
#include <list>

class ITimerTrackerListener {
public:
  virtual ~ITimerTrackerListener() {}
  virtual void OnFrame(const STimedFrame &frame) = 0;
};

class CTimerTrackerGraph : public CBasePositionableObject, public ITimerTrackerListener {
public:
  struct SRow {
    CBasePositionableObject *parent;
    float width;                     // +0x8
    float highest;                   // +0xc
    std::list<CDebugLines *> lines;  // +0x10
    int unknown28[4];
    float slowest, last;             // +0x38
  };

  explicit CTimerTrackerGraph(const boost::shared_ptr<CTimerTracker> &t);  // 0x85b7c0
  virtual ~CTimerTrackerGraph();                                         // 0x85b898
  virtual void OnFrame(const STimedFrame &frame);                        // 0x85ba7c

private:
  SRow *GetRow(const std::string &name) {
    std::map<std::string, SRow *>::iterator found = rows.find(name);
    return found != rows.end() ? found->second : 0;
  }
  unsigned GetColour(const std::string &name);

  std::map<std::string, SRow *> rows;                                    // +0xd0
  std::map<std::string, unsigned> colours;                               // +0xe8
  int unknown100;
  boost::shared_ptr<CTimerTracker> tracker;                              // +0x108
};
