// The event manager: classes that want an event derive from CObserver<event>. Class names, and
// Subscribe's signature, are in the binary; other names are ours.
#pragma once
#include "vec2.h"
#include <typeinfo>

// The path as the compiler saw it: a file next to the framework says "./Events/Observer.h".
#ifndef OBSERVER_FILE
#define OBSERVER_FILE "$BUILD/Framework/NewFramework/Events/Observer.h"
#endif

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
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0x799164
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0x7995fc
  void Send(IEvent *event);                                           // 0x799920
  void Post(IEvent *event);                                           // 0x799ca4, sent by the next Update
};

void LogProblem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920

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
class CBaseTowerEvent : public IEvent {
public:
  CBaseTowerEvent(CBaseTower *t) : tower(t) {}
  CBaseTower *tower;           // +0x8
};
class CTowerRemovedEvent : public CBaseTowerEvent {
public:
  CTowerRemovedEvent(CBaseTower *t) : CBaseTowerEvent(t) {}
};
class CTowerSoldEvent : public CBaseTowerEvent {
public:
  CTowerSoldEvent(CBaseTower *t) : CBaseTowerEvent(t) {}
};
class CTowerSpawnedEvent : public CBaseTowerEvent {
public:
  CTowerSpawnedEvent(CBaseTower *t) : CBaseTowerEvent(t) {}
};
// A tower got an ability or lost it.
class CTowerAddedManualWeaponEvent : public CBaseTowerEvent {
public:
  class CWeapon *weapon;       // +0x10
};
class CTowerRemovedManualWeaponEvent : public CBaseTowerEvent {
public:
  CWeapon *weapon;             // +0x10
};
class CTowerPurchaseAgentEvent : public IEvent {
public:
  CTowerPurchaseAgentEvent(unsigned long a) : unknown8(0), agent(a), arrived(false) {}
  void *unknown8;              // +0x8
  unsigned long agent;         // +0x10
  bool arrived;                // +0x18, the screens' name for it is a guess
};
class CTowerLeveledUpEvent : public IEvent {
public:
  int level;                   // +0x8
  unsigned long type;          // +0x10
  unsigned long unknown18;
};
class CTowerMovedEvent : public CBaseTowerEvent {
public:
  CTowerMovedEvent(CBaseTower *t, bool c, float x) : CBaseTowerEvent(t), carried(c), fromX(x) {}
  bool carried;                // +0x10, by a Chinook
  float fromX;                 // +0x14
};
class CRoundEndedEvent : public IEvent {
public:
  int round;                   // +0x8
};
class CRoundSetEvent : public IEvent {
public:
  int round;                   // +0x8
};
class CRoundStartedEvent : public IEvent {
public:
  int round;                   // +0x8
};
class CBloonSparkEvent : public CBaseBloonEvent {
public:
  CBloonSparkEvent(CBloon *b, Vec2 p, float a) : CBaseBloonEvent(b), at(p), angle(a) {}
  Vec2 at;                     // +0x10
  float angle;                 // +0x18, degrees
};
class CLostGameEvent : public IEvent {};
class CTowerPlacementDone : public CBaseTowerEvent {
public:
  CTowerPlacementDone(CBaseTower *t, bool p, bool a) : CBaseTowerEvent(t), placed(p), again(a) {}
  bool placed;                 // +0x10, else given up or too expensive
  bool again;                  // +0x11, the player holds the next one already
};
class CPopupEvent : public IEvent {
public:
  CPopupEvent(int k) : kind(k) {}
  int kind;                    // +0x8
};
// The player bought a tower or an upgrade outside a battle or with their level.
class CTowerUnlockedEvent : public CPopupEvent {
public:
  CTowerUnlockedEvent(unsigned long t) : CPopupEvent(1), type(t), path(0), tier(0) {}
  unsigned long type;          // +0x10
  int path, tier;              // +0x18, both 0 for the tower itself, names are a guess
};
class CTipPopupEvent : public CPopupEvent {
public:
  CTipPopupEvent(unsigned t) : CPopupEvent(11), tip(t) {}
  unsigned tip;                // +0xc, a bit
};
class CFastForwardUpdated : public IEvent {
public:
  bool on;                     // +0x8
};
class CDisconnectGameEvent : public IEvent {};
// What the other player of a battle did. src/screen/ has the numbers.
enum eNetworkEventType { NETWORK_EVENT_1 = 1, NETWORK_EVENT_14 = 14 };
struct SNetworkEventData;
template <eNetworkEventType T> class CGameNetworkEvent : public IEvent {
public:
  int type;                    // +0x8
  SNetworkEventData *data;     // +0x10
};
