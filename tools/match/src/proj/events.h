// The event manager: classes that want an event derive from CObserver<event>. Class names, and
// Subscribe's signature, are in the binary; other names are ours.
#pragma once
#include "vec2.h"
#include <typeinfo>

class IEvent {
public:
  virtual ~IEvent() {}
  virtual bool CanWait() { return false; }
};

class CEventManager;
class IObserver {
public:
  virtual ~IObserver() {}
  virtual void Receive(IEvent *event, bool *stop) = 0;
  virtual void ManagerGone() = 0;
};

class CEventManager {
public:
  CEventManager();                                                    // 0x7990a4
  void Update();                                                      // 0x799d8c
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0x799164
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0x7995fc
  void Post(IEvent *event);                                           // 0x799ca4, sent by the next Update
  void Send(IEvent *event);                                           // 0x799920

  char data[0xe0];                                                    // see bloon/event_manager.h
};

int LogProblem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920

#ifndef OBSERVER_FILE  // the path as each source saw it
#define OBSERVER_FILE "$BUILD/Framework/NewFramework/Events/Observer.h"
#endif

template <class T> class CObserver : public IObserver {
public:
  CObserver() : manager(0) {}
  virtual ~CObserver() { Observe(0); }
  virtual void Receive(IEvent *event, bool *stop) {
    if (typeid(*event) == typeid(T)) On(static_cast<T *>(event), stop);
  }
  virtual void ManagerGone() { manager = 0; }
  virtual void On(T *event, bool *stop) { On(event); }
  virtual void On(T *event) {}
  void Observe(CEventManager *m) {
    if (manager) {
      manager->Unsubscribe(this, typeid(T));
      manager = 0;
    }
    if (m) {
      m->Subscribe(this, typeid(T));
      manager = m;
    }
  }
  void Unsubscribe(CEventManager *m) {
    if (!m) return;
    if (manager && manager != m)
      LogProblem(0, "Trying to unsubscribe from a different manager to our subscribed one",
                 OBSERVER_FILE, __PRETTY_FUNCTION__, 67);
    m->Unsubscribe(this, typeid(T));
    manager = 0;
  }

  CEventManager *manager;     // +0x8
};

class CBloon;
class CBaseTower;
class CBaseBloonEvent : public IEvent {
public:
  CBaseBloonEvent(CBloon *b) : bloon(b) {}
  CBloon *bloon;
};
class CBloonPoppedEvent : public CBaseBloonEvent {
public:
  CBloon *next;               // +0x10, first of what came out
};
class CBloonEscapedEvent : public CBaseBloonEvent {
public:
  bool leaked;                // +0x10
};
class CBloonUpgradedEvent : public CBaseBloonEvent {
public:
  CBloon *next;               // +0x10, what it became
};
class CTowerRemovedEvent : public IEvent {
public:
  CBaseTower *tower;
};
class CTowerMovedEvent : public IEvent {
public:
  CTowerMovedEvent(CBaseTower *t, bool c, float x) : tower(t), carried(c), fromX(x) {}
  CBaseTower *tower;
  bool carried;                // +0x10, by a Chinook
  float fromX;                 // +0x14
};
class CRoundEndedEvent : public IEvent {
public:
  int round;                   // +0x8
};
class CBloonSparkEvent : public CBaseBloonEvent {
public:
  CBloonSparkEvent(CBloon *b, Vec2 p, float a) : CBaseBloonEvent(b), at(p), angle(a) {}
  Vec2 at;                     // +0x10
  float angle;                 // +0x18, degrees
};
