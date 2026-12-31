// What the game does one step after another while it starts. Class names are in the binary, member names are ours.
#pragma once
#include <deque>
#include <boost/shared_ptr.hpp>
#include "attribution.h"

struct ITask {
  virtual ~ITask() {}
  virtual void Start() {}
  virtual bool IsDone() { return true; }
};

// Runs its tasks one after another.
class CompoundTask : public ITask {
public:
  virtual void Start();                                                // 0x3a1690
  virtual bool IsDone();                                               // 0x3a16c8
  std::deque<boost::shared_ptr<ITask> > tasks;                           // +0x8
};

namespace NKLinearTasks {
struct CNKRetrievedUDIDEvent : IEvent {};
}

struct CTaskApp {
  char pad0[0xc0];
  CEventManager *events;                                               // +0xc0
};
struct CGameSystemPointers {
  void *unknown0;
  CTaskApp app;                                                        // +0x8
};

namespace vital_tasks {
class LiNKAttributionTask : public ITask {
public:
  explicit LiNKAttributionTask(CGameSystemPointers *systems) : app(&systems->app) {}
  virtual void Start();                                                // 0x3a32e8
  virtual bool IsDone() { return true; }                               // 0x3a33fc
  CTaskApp *app;                                                       // +0x8
};
class AppleAttributionTask : public ITask {
public:
  explicit AppleAttributionTask(CGameSystemPointers *systems) : app(&systems->app) {}
  virtual void Start() {}                                              // 0x3a34c8
  virtual bool IsDone() { return true; }                               // 0x3a34cc
  CTaskApp *app;                                                       // +0x8
};
class RetrieveUDIDTask : public ITask, public CObserver<NKUniqueDeviceId::CNKUniqueDeviceIdEvent> {
public:
  virtual void Start();                                                // 0x3a2f88
  virtual bool IsDone() { return done; }                               // 0x3a2fe8
  virtual void On(NKUniqueDeviceId::CNKUniqueDeviceIdEvent *event);    // 0x3a2ff0
  explicit RetrieveUDIDTask(CGameSystemPointers *systems) : done(false), app(&systems->app) {}
  bool done;                                                           // +0x18
  CTaskApp *app;                                                       // +0x20
};
}

boost::shared_ptr<CompoundTask> GetMenuTask(CGameSystemPointers *systems);  // 0x3a1810, name is a guess
