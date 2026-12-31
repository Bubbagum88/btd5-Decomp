// What the event manager needs to know about events and their observers. Class names are in the binary.
#pragma once
#include <typeinfo>

class IEvent {
public:
  virtual ~IEvent() {}
  virtual bool CanWait() { return false; }  // stays in the queue until someone has got it
};

class CEventManager;
class IObserver {
public:
  virtual ~IObserver() {}
  virtual void Receive(IEvent *event, bool &stop) = 0;
  virtual void ManagerGone() = 0;
};

