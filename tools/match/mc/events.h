// The event manager: classes that want an event derive from CObserver<event>. Class names, and
// Subscribe's signature, are in the binary; other names are ours.
#pragma once
#include "mc_min.h"
#include "vec2.h"
#include <typeinfo>

#include "event_base.h"

#ifndef MC_EVENT_MANAGER  // event_manager.h has the members
class CEventManager {
public:
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0xbaec6c
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0xbaf03c
  void Send(IEvent *event);                                           // 0xbaf478
};
#endif

void LogProblem(int level, const char *text, const char *file, const char *function, int line);  // 0xb66724

template <class T> class CObserver : public IObserver {
public:
  CObserver() : manager(0) {}
  virtual ~CObserver() { Observe(0); }
  virtual void Receive(IEvent *event, bool *stop) {
    if (typeid(*event) == typeid(T)) On(static_cast<T *>(event), stop);
  }
  virtual void ManagerGone() { manager = 0; }
  virtual void On(T *event, bool *stop) = 0;
  virtual void vf5() {}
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
      LogProblem(0, "Trying to unsubscribe from a different manager to our subscribed one", "$BUILD/Observer.h", __PRETTY_FUNCTION__, 67);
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
  CBloonPoppedEvent(CBloon *b, CBloon *n, bool w) : CBaseBloonEvent(b), next(n), whole(w) {}
  CBloon *next;               // +0x10, first of what came out
  bool whole;                 // +0x18, nothing came out by rule
};
class CBloonEscapedEvent : public CBaseBloonEvent {
public:
  CBloonEscapedEvent(CBloon *b, bool l) : CBaseBloonEvent(b), leaked(l) {}
  bool leaked;                // +0x10, else taken away
};
class CBloonUpgradedEvent : public CBaseBloonEvent {
public:
  CBloonUpgradedEvent(CBloon *b, CBloon *n) : CBaseBloonEvent(b), next(n) {}
  CBloon *next;               // +0x10, what it became
};
class CBloonDamagedEvent : public CBaseBloonEvent {
public:
  CBloonDamagedEvent(CBloon *b, bool u, float d) : CBaseBloonEvent(b), unshielded(u), damage(d) {}
  bool unshielded;            // +0x10
  float damage;               // +0x14
};
class CBloonSpawnedEvent : public CBaseBloonEvent {
public:
  CBloonSpawnedEvent(CBloon *b) : CBaseBloonEvent(b) {}
};
class CTowerRemovedEvent : public IEvent {
public:
  CTowerRemovedEvent(CBaseTower *t) : tower(t) {}
  CBaseTower *tower;
};
class CTowerSpawnedEvent : public IEvent {
public:
  CTowerSpawnedEvent(CBaseTower *t) : tower(t) {}
  CBaseTower *tower;
};
class CTowerUpgradedEvent : public IEvent {
public:
  CTowerUpgradedEvent(CBaseTower *t) : tower(t) {}
  CBaseTower *tower;
};
class CTowerMovedEvent : public IEvent {
public:
  CTowerMovedEvent(CBaseTower *t) : tower(t) {}
  CBaseTower *tower;
};
class CTowerSoldEvent : public IEvent {
public:
  CBaseTower *tower;
};
// A boss shoots at a tower to stun it.
class CBloonStunProjectileEvent : public CBaseBloonEvent {
public:
  CBloonStunProjectileEvent(CBloon *b, CVec2 f, CVec2 t) : CBaseBloonEvent(b), from(f), to(t) {}
  CVec2 from, to;              // +0x10
};
class CBloonLeftStoreEvent : public CBaseBloonEvent {
public:
  CBloonLeftStoreEvent(CBloon *b) : CBaseBloonEvent(b) {}
};
// Shows a hint. What the numbers mean isn't traced.
class CPopupEvent : public IEvent {
public:
  CPopupEvent(int k) : kind(k) {}
  int kind;                   // +0x8
};
class CTipPopupEvent : public CPopupEvent {
public:
  CTipPopupEvent(int k, int t) : CPopupEvent(k), tip(t) {}
  int tip;                    // +0xc
};
struct ContestedMilestone;
class CCTMilestoneRewardPopupEvent : public CPopupEvent {
public:
  CCTMilestoneRewardPopupEvent(const ContestedMilestone *m, const ContestedMilestone *n) : CPopupEvent(7), milestone(m), next(n) {}
  const ContestedMilestone *milestone;  // +0x10
  const ContestedMilestone *next;       // null after the last one
};
class CLostGameEvent : public IEvent {
public:
  CLostGameEvent(int a, int b, int c, int d, int e) : unknown8(a), unknownc(b), unknown10(c), unknown14(d), unknown18(e) {}
  int unknown8, unknownc, unknown10, unknown14, unknown18;
};
class CRoundStartedEvent;     // game_event.h has the members
class CRoundEndedEvent : public IEvent {
public:
  int round;                   // +0x8
};
class CBloonSparkEvent : public CBaseBloonEvent {
public:
  CBloonSparkEvent(CBloon *b, CVec2 p, float a) : CBaseBloonEvent(b), at(p), angle(a) {}
  CVec2 at;                    // +0x10
  float angle;                // +0x18
};
class CGiveMoneyEvent : public IEvent {
public:
  CGiveMoneyEvent(int m) : money(m) {}
  int money;                  // +0x8
};
class CGiveLivesEvent : public IEvent {
public:
  CGiveLivesEvent(unsigned n) : lives(n) {}
  unsigned lives;             // +0x8
};
class CTowerAddedManualWeaponEvent : public IEvent {
public:
  CTowerAddedManualWeaponEvent(CBaseTower *t, class CWeapon *w) : tower(t), weapon(w) {}
  CBaseTower *tower;          // +0x8
  CWeapon *weapon;            // +0x10
};
class CTowerRemovedManualWeaponEvent : public IEvent {
public:
  CTowerRemovedManualWeaponEvent(CBaseTower *t, CWeapon *w) : tower(t), weapon(w) {}
  CBaseTower *tower;          // +0x8
  CWeapon *weapon;            // +0x10
};
