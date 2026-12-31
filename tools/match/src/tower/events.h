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
  void Subscribe(IObserver *observer, const std::type_info &type);    // 0x799164
  void Unsubscribe(IObserver *observer, const std::type_info &type);  // 0x7995fc
  void Send(IEvent *event);                                           // 0x799920
};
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
  bool placed;     // +0x10
  Vec2 at;         // +0x14, x -9999 = none
};
class CTowerSoldEvent : public IEvent {
public:
  CBaseTower *tower;
};
// A boss shoots at a tower to stun it.
class CBloonStunProjectileEvent : public CBaseBloonEvent {
public:
  CBloonStunProjectileEvent(CBloon *b, Vec2 f, Vec2 t) : CBaseBloonEvent(b), from(f), to(t) {}
  Vec2 from, to;              // +0x10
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
  CBloonSparkEvent(CBloon *b, Vec2 p, float a) : CBaseBloonEvent(b), at(p), angle(a) {}
  Vec2 at;                    // +0x10
  float angle;                // +0x18
};
class CGiveMoneyEvent : public IEvent {
public:
  CGiveMoneyEvent(unsigned m, unsigned long t, bool u = false) : money(m), tower(t), unknown18(u) {}
  unsigned money;             // +0x8
  unsigned long tower;        // +0x10, type of the tower that made it, 0 = none
  bool unknown18;
};
class CGiveMonkeyMoneyEvent : public IEvent {
public:
  CGiveMonkeyMoneyEvent(unsigned n) : money(n) {}
  unsigned money;             // +0x8
};
class CGiveAgentEvent : public IEvent {
public:
  CGiveAgentEvent(Vec2 p) : at(p) {}
  Vec2 at;                    // +0x8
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
class SFiredSpecialAbilityEvent : public IEvent {
public:
  SFiredSpecialAbilityEvent(unsigned long t) : type(t) {}
  unsigned long type;         // +0x8, WeaponType
};
class CRoundStartedEvent : public IEvent {};
class CTowerUnlockedEvent : public CPopupEvent {
public:
  CTowerUnlockedEvent(unsigned long t, int p, int l) : CPopupEvent(1), tower(t), path(p), level(l) {}
  unsigned long tower;        // +0x10
  int path, level;            // +0x18
};
class CTowerLeveledUpEvent : public CPopupEvent {
public:
  CTowerLeveledUpEvent(unsigned long t, int p, int l) : CPopupEvent(2), tower(t), path(p), level(l) {}
  unsigned long tower;        // +0x10
  int path, level;            // +0x18
};
