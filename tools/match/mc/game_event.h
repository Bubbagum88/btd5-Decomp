// Event bus (0xbaf478 = post, takes ownership) and the systems block behind most
// managers. Class names of the events come from their typeinfo, the rest is ours.
#pragma once
#include "mc_min.h"

class GameEvent {
public:
  virtual ~GameEvent() {}
};

class EventBus {
public:
  void Post(GameEvent *e);  // 0xbaf478
};

class CCityManager;
struct CityModifiers;
struct Profile;

struct GameSystems {
  char pad0[0xc8];
  EventBus *bus;            // +0xc8
  char padd0[0x48];
  CCityManager *cityManager;    // +0x118
  char pad120[0x78];
  CityModifiers *modifiers;     // +0x198
  char pad1a0[8];
  Profile *profile;             // +0x1a8
};

class CCityCashUpdated : public GameEvent {
public:
  CCityCashUpdated(bool full = false) : bankFull(full), b(false) {}
  virtual ~CCityCashUpdated() {}
  bool bankFull, b;
};
class CBloontoniumUpdated : public GameEvent {
public:
  CBloontoniumUpdated(float v, float c) : value(v), capacity(c) {}
  virtual ~CBloontoniumUpdated() {}
  float value, capacity;
};
class CBloonstonesUpdated : public GameEvent {
public:
  virtual ~CBloonstonesUpdated() {}
};
class CMoneyUpdatedEvent : public GameEvent {
public:
  CMoneyUpdatedEvent(double m) : money(m) {}
  virtual ~CMoneyUpdatedEvent() {}
  double money;
};
class CFreezeHUDBarsEvent : public GameEvent {
public:
  CFreezeHUDBarsEvent(bool f) : freeze(f) {}
  virtual ~CFreezeHUDBarsEvent() {}
  bool freeze;
};
class CRoundSetEvent : public GameEvent {
public:
  CRoundSetEvent(int r) : round(r), b(0) {}
  virtual ~CRoundSetEvent() {}
  int round, b;
};
struct Building;
class CUpdateBuildingGraphic : public GameEvent {
public:
  CUpdateBuildingGraphic(Building *b) : building(b) {}
  virtual ~CUpdateBuildingGraphic() {}
  Building *building;
};

// The game's clock object; the pointer comes from the GOT.
struct GameClock {
  char pad0[0x28];
  unsigned long nowMs;
  unsigned long Seconds() const { return nowMs / 1000; }
};
extern GameClock g_clock __attribute__((visibility("default")));
