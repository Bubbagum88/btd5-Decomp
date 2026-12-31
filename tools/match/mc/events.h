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
  virtual void Receive(IEvent *event, bool &stop) {
    if (typeid(*event) == typeid(T)) HandleEvent(static_cast<T *>(event), stop);
  }
  virtual void ManagerGone() { manager = 0; }
  virtual void HandleEvent(T *event, bool &stop) = 0;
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
  CTipPopupEvent(int t) : CPopupEvent(9), tip(t) {}
  int tip;                    // +0xc
};
struct ContestedMilestone;
class CCTMilestoneRewardPopupEvent : public CPopupEvent {
public:
  CCTMilestoneRewardPopupEvent(const ContestedMilestone *m, const ContestedMilestone *n) : CPopupEvent(7), milestone(m), next(n) {}
  const ContestedMilestone *milestone;  // +0x10
  const ContestedMilestone *next;       // null after the last one
};
class CLostGameEvent : public CPopupEvent {
public:
  CLostGameEvent(int w, int h, int l, int r) : CPopupEvent(6), why(w), health(h), livesLost(l), round(r) {}
  int why;                    // +0xc: 0 no lives left, 1 no tower left, 2 and 3 the other player is gone, 4
  int health, livesLost, round;
};
// Two numbers of a tower, not traced.
struct TowerLevels {
  TowerLevels(int a, int b) : first(a), second(b) {}
  int first, second;
};
class CTowerUnlockedEvent : public CPopupEvent {
public:
  CTowerUnlockedEvent(unsigned long t, TowerLevels l) : CPopupEvent(0), tower(t), unknown18(l.first), unknown1c(l.second) {}
  unsigned long tower;        // +0x10
  TowerLevels GetLevels() const { return TowerLevels(unknown18, unknown1c); }
  int unknown18, unknown1c;
};
class CTowerLeveledUpEvent : public CPopupEvent {
public:
  CTowerLeveledUpEvent(unsigned long t, TowerLevels l) : CPopupEvent(1), tower(t), unknown18(l.first), unknown1c(l.second) {}
  unsigned long tower;        // +0x10
  TowerLevels GetLevels() const { return TowerLevels(unknown18, unknown1c); }
  int unknown18, unknown1c;
};
class CWonGameEvent : public CPopupEvent {
public:
  int health, livesLost, round;  // +0xc, guessed from CLostGameEvent
};
class CGameTutorialPopupOpenEvent : public CPopupEvent {
public:
  unsigned long tutorial;     // +0x10
  struct Flags { unsigned char a, b; };
  Flags GetFlags() const { return flags; }
  Flags flags;                // +0x18
};
class CDisconnectGameEvent : public CPopupEvent {
public:
  std::string text;           // +0x10
};
class CTowerPurchaseAgentEvent : public IEvent {};
class CMoneyUpdatedEvent;
class CAutoRoundStartUpdatedEvent : public IEvent {
public:
  bool on;                    // +0x8
};
class CAchievementCompleteEvent : public IEvent {
public:
  void *unknown8;
  std::string id;             // +0x10
};
class CBlockAutoStartRound : public IEvent {};
class CCloseGameScreensEvent : public IEvent {};
class CAbilityFiredEvent : public IEvent {};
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
  CGiveMoneyEvent(unsigned m) : money(m) {}
  unsigned money;                  // +0x8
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
