// What the event manager needs to know about events and their observers. Class names are in the binary.
#pragma once
#include <typeinfo>

class IEvent {
public:
  virtual ~IEvent() {}
  virtual bool CanWait() { return false; }  // stays in the queue until someone has got it
};

class IObserver {
public:
  virtual ~IObserver() {}
  virtual void Receive(IEvent *event, bool &stop) = 0;
  virtual void ManagerGone() = 0;
};

class CEventManager;
#ifndef MC_EVENT_MANAGER  // event_manager.h has the members
class CEventManager {
public:
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0xbaec6c
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0xbaf03c
  void Send(IEvent *event);                                           // 0xbaf478, takes ownership
  void Post(IEvent *event);                                           // 0xbaf75c, sent by the next update
};
#endif
class CBaseRoundEvent : public IEvent {
public:
  CBaseRoundEvent(int r, const float &d) : round(r), duration(d) {}
  virtual ~CBaseRoundEvent() {}
  int round;                                       // +0x8
  float duration;                                  // +0xc
};
