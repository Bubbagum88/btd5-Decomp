// The event manager's side of the game screen: events, observers and the co-op messages. Class
// names are in the binary; names of members and of the handler `On` are ours.
#pragma once
#include <string>
#include <typeinfo>
#include <vector>

struct Vec2 {
  Vec2() {}
  Vec2(float a, float b) : x(a), y(b) {}
  template <class T, class U> Vec2(const T &a, const U &b) : x(a), y(b) {}
  Vec2(const Vec2 &o) = default;
  Vec2 &operator=(const Vec2 &o) {
    x = o.x;
    y = o.y;
    return *this;
  }
  Vec2 operator*(float k) const { return Vec2(x * k, y * k); }
  Vec2 operator/(const float &k) const { return Vec2(x / k, y / k); }
  Vec2 operator+(const Vec2 &o) const { return Vec2(x + o.x, y + o.y); }
  Vec2 operator+(float k) const { return Vec2(x + k, y + k); }
  float x, y;
};
typedef Vec2 CVec2;  // the name in the game's own messages

struct Vec3 {
  Vec3() {}
  Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
  Vec2 xy() const { return Vec2(x, y); }
  float x, y, z;
};

class IEvent {
public:
  virtual ~IEvent() {}
  virtual bool CanWait() { return false; }
};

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
  void Dispatch(IEvent *event);                                       // 0x799920
  void Update();                                                      // 0x799d8c, name is a guess
};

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
  CEventManager *manager;  // +0x8
};

class CBloon;
class CBaseTower;

class CBaseBloonEvent : public IEvent {
public:
  CBloon *bloon;  // +0x8
};
class CBloonPoppedEvent : public CBaseBloonEvent {
public:
  CBloon *next;  // +0x10
  bool whole;    // +0x18
};
class CBloonEscapedEvent : public CBaseBloonEvent {
public:
  bool leaked;  // +0x10
};
class CBloonDamagedEvent : public CBaseBloonEvent {
public:
  bool unshielded;  // +0x10
  float damage;     // +0x14
};
class CBloonStunProjectileEvent : public CBaseBloonEvent {
public:
  Vec2 from, to;  // +0x10
};
class CTowerSpawnedEvent : public IEvent {
public:
  CBaseTower *tower;
};
class CTowerMovedEvent : public IEvent {
public:
  CBaseTower *tower;
  bool done;  // +0x10
};
class CRoundSetEvent : public IEvent {
public:
  CRoundSetEvent(int r) : round(r), unknownc(0) {}
  int round;
  int unknownc;
};
class CRoundStartedEvent : public IEvent {
public:
  int round;
};
// Base of the round events.
class CRoundEvent : public IEvent {
public:
  CRoundEvent(int r, float l) : round(r), length(l) {}
  int round;
  float length;  // +0xc, of the round in seconds
};
class CRankUpEvent : public IEvent {
public:
  CRankUpEvent(int r) : rank(r) {}
  int rank;
};
class CRoundEndedEvent : public CRoundEvent {
public:
  CRoundEndedEvent(int r, float l) : CRoundEvent(r, l) {}
};
class CGiveMoneyEvent : public IEvent {
public:
  unsigned money;     // +0x8
  CBaseTower *tower;  // +0x10
  bool unknown18;     // +0x18
};
class SCollectedCashEvent : public IEvent {
public:
  SCollectedCashEvent(unsigned m, CBaseTower *t, bool u) : money(m), tower(t), unknown18(u) {}
  unsigned money;     // +0x8
  CBaseTower *tower;  // +0x10
  bool unknown18;     // +0x18
};
class CGiveLivesEvent : public IEvent {
public:
  int lives;
};
class CGiveMonkeyMoneyEvent : public IEvent {
public:
  int money;
};
class CGiveAgentEvent : public IEvent {
public:
  Vec2 at;
};
class CMoneyUpdatedEvent : public IEvent {};
// Something the screen has to show. The queue is a heap on `kind`: the lowest number comes first.
class CPopupEvent : public IEvent {
public:
  CPopupEvent(const int &k) : kind(k) {}
  int kind;  // +0x8
};
class CTowerUnlockedEvent : public CPopupEvent {
public:
  CTowerUnlockedEvent(unsigned long t, int p, int l) : CPopupEvent(1), type(t), path(p), level(l) {}
  unsigned long type;  // +0x10
  int path, level;     // +0x18
};
class CTowerLeveledUpEvent : public CPopupEvent {
public:
  CTowerLeveledUpEvent(unsigned long t, int o, int n) : CPopupEvent(2), type(t), from(o), to(n) {}
  unsigned long type;  // +0x10
  int from, to;        // +0x18
};
class CTipPopupEvent : public CPopupEvent {
public:
  CTipPopupEvent(int t) : CPopupEvent(11), tip(t) {}
  int tip;  // +0xc
};
class CHintEvent : public CPopupEvent {
public:
  CHintEvent(int r) : CPopupEvent(10), round(r) {}
  int round;  // +0xc
};
class CLostGameEvent : public CPopupEvent {
public:
  CLostGameEvent(int w) : CPopupEvent(7), why(w) {}
  int why;  // +0xc
};
class CWonGameEvent : public CPopupEvent {
public:
  CWonGameEvent(int m, unsigned long t, unsigned long mm, unsigned x, int c, bool e, bool e2)
      : CPopupEvent(6), medal(m), tokens(t), monkeyMoney(mm), xp(x), collectibles(c), extraMedal(e), extraMedal2(e2) {}
  int medal;                         // +0xc
  unsigned long tokens, monkeyMoney;  // +0x10
  unsigned xp;                       // +0x20
  int collectibles;                  // +0x24
  bool extraMedal, extraMedal2;      // +0x28
};
class CTrackCompletedEvent : public IEvent {
public:
  CTrackCompletedEvent(int m, int d, int u) : mode(m), difficulty(d), unknown10(u) {}
  int mode, difficulty, unknown10;   // +0x8
};
class CTowerPurchaseAgentEvent : public IEvent {
public:
  CTowerPurchaseAgentEvent(unsigned long a) : unknown8(0), agent(a), arrived(true) {}
  void *unknown8;       // +0x8
  unsigned long agent;  // +0x10
  bool arrived;         // +0x18
};
class CDisconnectGameEvent : public CPopupEvent {
public:
  CDisconnectGameEvent(const std::string &r) : CPopupEvent(4), reason(r) {}
  std::string reason;  // +0x10
};
class CFastForwardUpdated : public IEvent {
public:
  CFastForwardUpdated(bool f) : fast(f) {}
  bool fast;  // +0x8
};

// Co-op messages. They are written and read in Game/Events/NetworkEvents.cpp; the wire format is
// in btd5/docs/coop-protocol.md.
enum eNetworkEventType {};

class CNetworkStream;
struct SNetworkEventData {
  SNetworkEventData(int t) : type(t) {}
  virtual ~SNetworkEventData() {}
  virtual void Read(CNetworkStream *in);
  virtual void vf3();
  virtual void Write(CNetworkStream *out) const;
  int type;  // +0x8
};
#define MESSAGE(Name, Type)                 \
  virtual void Read(CNetworkStream *in);    \
  virtual void Write(CNetworkStream *out) const;
struct SOpponentSyncRetrieved : public SNetworkEventData {
  SOpponentSyncRetrieved(int l) : SNetworkEventData(9), lives(l) {}
  MESSAGE(SOpponentSyncRetrieved, 9)
  int lives;  // +0xc
};
struct SRequestStartRound : public SNetworkEventData {
  SRequestStartRound(int r) : SNetworkEventData(13), round(r) {}
  MESSAGE(SRequestStartRound, 13)
  int round;  // +0xc
};
struct SHostStartingARound : public SNetworkEventData {
  SHostStartingARound() : SNetworkEventData(14) {}
  MESSAGE(SHostStartingARound, 14)
  unsigned roundSeed;  // +0xc
  unsigned towerSeed;  // +0x10
  double time;         // +0x18
};
struct SRequestFastForward : public SNetworkEventData {
  SRequestFastForward(bool f) : SNetworkEventData(15), fast(f) {}
  MESSAGE(SRequestFastForward, 15)
  bool fast;  // +0xc
};
struct SFastForward : public SNetworkEventData {
  SFastForward(bool f, bool b) : SNetworkEventData(16), fast(f), keep(b) {}
  MESSAGE(SFastForward, 16)
  bool fast;  // +0xc
  bool keep;  // +0xd
};
struct SOpponentRoundComplete : public SNetworkEventData {
  SOpponentRoundComplete(int r) : SNetworkEventData(17), round(r) {}
  MESSAGE(SOpponentRoundComplete, 17)
  unsigned round;  // +0xc
};
struct SOpponentBuiltATower : public SNetworkEventData {
  SOpponentBuiltATower() : SNetworkEventData(18) {}
  MESSAGE(SOpponentBuiltATower, 18)
  int tower;               // +0xc
  unsigned long type;      // +0x10
  Vec2 at;                 // +0x18, from the middle of the map
  unsigned seed;           // +0x20
  double time;             // +0x28
  std::vector<int> parts;  // +0x30
};
struct SOpponentConfirmBuiltATower : public SNetworkEventData {
  SOpponentConfirmBuiltATower() : SNetworkEventData(19) {}
  SOpponentConfirmBuiltATower(int t, double when, bool v) : SNetworkEventData(19), tower(t), time(when), valid(v) {}
  MESSAGE(SOpponentConfirmBuiltATower, 19)
  int tower;    // +0xc
  double time;  // +0x10, when it starts to work
  bool valid;   // +0x18
};
struct SOpponentSoldATower : public SNetworkEventData {
  SOpponentSoldATower(int t) : SNetworkEventData(20), tower(t) {}
  MESSAGE(SOpponentSoldATower, 20)
  int tower;  // +0xc
};
struct SOpponentUpgradedATower : public SNetworkEventData {
  SOpponentUpgradedATower(int t, short a, short b, unsigned s) : SNetworkEventData(21), tower(t), left(a), right(b), seed(s) {}
  MESSAGE(SOpponentUpgradedATower, 21)
  int tower;          // +0xc
  short left, right;  // +0x10
  unsigned seed;      // +0x14
};
struct SOpponentTowerTargetModeChanged : public SNetworkEventData {
  SOpponentTowerTargetModeChanged() : SNetworkEventData(27) {}
  MESSAGE(SOpponentTowerTargetModeChanged, 27)
  int tower, mode;  // +0xc
};
struct SOpponentFlightPathChanged : public SNetworkEventData {
  SOpponentFlightPathChanged() : SNetworkEventData(28) {}
  MESSAGE(SOpponentFlightPathChanged, 28)
  int tower, path;  // +0xc
};
struct SOpponentUsedAbility : public SNetworkEventData {
  SOpponentUsedAbility() : SNetworkEventData(29) {}
  MESSAGE(SOpponentUsedAbility, 29)
  int tower;      // +0xc
  unsigned slot;  // +0x10
  bool aircraft;  // +0x14
};
struct SOpponentTargetPositionChanged : public SNetworkEventData {
  SOpponentTargetPositionChanged() : SNetworkEventData(30) {}
  MESSAGE(SOpponentTargetPositionChanged, 30)
  int tower;  // +0xc
  Vec2 to;    // +0x10, from the tower
};
struct SOpponentMovementPositionChanged : public SNetworkEventData {
  SOpponentMovementPositionChanged() : SNetworkEventData(31) {}
  MESSAGE(SOpponentMovementPositionChanged, 31)
  int tower;  // +0xc
  Vec2 to;    // +0x10, from the pad
};
struct SOpponentPatrolPositionChanged : public SNetworkEventData {
  SOpponentPatrolPositionChanged() : SNetworkEventData(32) {}
  MESSAGE(SOpponentPatrolPositionChanged, 32)
  int tower;      // +0xc
  Vec2 from, to;  // +0x10, from the pad
};
struct SOpponentRedeploy : public SNetworkEventData {
  SOpponentRedeploy() : SNetworkEventData(33) {}
  MESSAGE(SOpponentRedeploy, 33)
  int tower;    // +0xc
  int carried;  // +0x10
  Vec2 to;      // +0x14, from the pad
};
struct SOpponentOverclock : public SNetworkEventData {
  SOpponentOverclock() : SNetworkEventData(34) {}
  MESSAGE(SOpponentOverclock, 34)
  int tower;  // +0xc
  Vec2 to;    // +0x10
};
struct SOpponentCollectedCollectable : public SNetworkEventData {
  SOpponentCollectedCollectable() : SNetworkEventData(35) {}
  MESSAGE(SOpponentCollectedCollectable, 35)
  int tower;      // +0xc
  Vec2 at;        // +0x10, from the tower
  bool aircraft;  // +0x18
};
struct SAllyGaveMoney : public SNetworkEventData {
  SAllyGaveMoney() : SNetworkEventData(38) {}
  MESSAGE(SAllyGaveMoney, 38)
  double money;  // +0x10
};
struct SAllySentMoneyUpdate : public SNetworkEventData {
  SAllySentMoneyUpdate(double m) : SNetworkEventData(39), money(m) {}
  MESSAGE(SAllySentMoneyUpdate, 39)
  double money;  // +0x10
};
struct SAllyFreeplayDecision : public SNetworkEventData {
  SAllyFreeplayDecision() : SNetworkEventData(40) {}
  MESSAGE(SAllyFreeplayDecision, 40)
  int decision;  // +0xc
};
struct STowerPoint {
  int tower;
  Vec2 to;
};
struct SGameNetTick : public SNetworkEventData {
  SGameNetTick() : SNetworkEventData(42) {}
  MESSAGE(SGameNetTick, 42)
  double money;                       // +0x10
  std::vector<STowerPoint> towers;    // +0x18
  std::vector<STowerPoint> aircraft;  // +0x30
};

template <eNetworkEventType T> class CGameNetworkEvent : public IEvent {
public:
  CGameNetworkEvent(SNetworkEventData *d) : type(T), data(d) { data->type = T; }
  int type;                 // +0x8
  SNetworkEventData *data;  // +0x10
};

class CConnection;
void SendNetworkEvent(const SNetworkEventData &data, CConnection *to);  // 0x3b2e48
