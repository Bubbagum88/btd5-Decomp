// How projectiles, or the source of several shots, move. Class names are in the binary, member names are ours.
#pragma once
#include "weapon_task.h"

enum {
  kForwardMovement = 1, kRotateAroundTowerMovement = 2, kGoToTargetMovement = 4, kTargetMovement = 8,
  kMotionCurveMovement = 0x10, kReturnToSenderMovement = 0x20, kMoveToTouchMovement = 0x40,
  kBeeMovement = 0x80, kBeeSwarmMovement = 0x100
};

class CWeaponTaskMovement {
public:
  CWeaponTaskMovement(const int &type);            // 0xa4acd0
  virtual ~CWeaponTaskMovement();                  // 0xa4acec
  virtual CWeaponTaskMovement *Clone() const = 0;
  virtual void OnHit(CBloon *bloon);
  virtual void LoseTarget();
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);

  CWeaponTask *task;          // +0x8
  int type;                   // +0x10
};

// Straight on.
class CForwardMovement : public CWeaponTaskMovement {
public:
  CForwardMovement();                              // 0xa47644
  virtual ~CForwardMovement();
  virtual CWeaponTaskMovement *Clone() const;
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);

  float speed;                // +0x14
  float acceleration;         // +0x18, factor for each update
  float cutOff;               // +0x1c, 0 or less = none
  float travelled;            // +0x20
  CVec2 direction;             // +0x24
  bool ownDirection;          // +0x2c
  bool bounces;               // +0x2d, off the edges of the track
  bool ends;                  // +0x2e, at the cut-off
};

// To the place where the target was, then to the next bloon in range.
class CGoToTargetMovement : public CWeaponTaskMovement {
public:
  CGoToTargetMovement();                           // 0xa479c4
  virtual ~CGoToTargetMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void OnHit(CBloon *bloon);
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);

  float GetSpeed() const { return speed; }
  void SetSpeed(float s) { speed = s; }
  float GetRange() const { return range; }
  void SetRange(float r) { range = r; }
  bool GetEndsAlone() const { return endsAlone; }
  void SetEndsAlone(bool e) { endsAlone = e; }

  float speed;                // +0x14
  float range;                // +0x18, to the next bloon
  CVec2 goal;                  // +0x1c
  bool endsAlone;             // +0x24, when there is no next bloon
  CBloonTargetingFilter filter;  // +0x28
  CBloonManager *bloons;      // +0x60
};

// Along Bezier curves.
class CMotionCurveMovement : public CWeaponTaskMovement {
public:
  CMotionCurveMovement();                          // 0xa48220
  virtual ~CMotionCurveMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);
  void Add(const CBezierCurve &curve);             // 0xa483f8
  void Clear();                                    // 0xa48548

  std::vector<CBezierCurve> curves;  // +0x18
  unsigned current;           // +0x30
  unsigned loops;             // +0x34, done
  float angle;                // +0x38, radians
  CVec2 from;                  // +0x3c
  float speed;                // +0x44
  float distance;             // +0x48, on the current curve
  float mostDelay;            // +0x4c
  float delay;                // +0x50
  float time;                 // +0x54
  bool ends;                  // +0x58
  bool rotates;               // +0x59, curves to the direction of fire
  bool scales;                // +0x5a, curves by its length
  bool finished;              // +0x5b
};

class CGameHudScreen;

// To the point the player touches.
class CMoveToTouchMovement : public CWeaponTaskMovement {
public:
  CMoveToTouchMovement();                          // 0xa48bf4
  virtual ~CMoveToTouchMovement();
  virtual CWeaponTaskMovement *Clone() const;
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);

  float speed;                // +0x14
  CVec2 goal;                  // +0x18
  CGameHudScreen *hud;        // +0x20
};

class CRotateAroundTowerMovement : public CWeaponTaskMovement {
public:
  CRotateAroundTowerMovement();                    // 0xa498e0
  virtual ~CRotateAroundTowerMovement();
  virtual CWeaponTaskMovement *Clone() const;
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);

  float angle;                // +0x14, degrees
  float radius;               // +0x18
  float speed;                // +0x1c, degrees a second
  float startAngle;           // +0x20
  bool ends;                  // +0x24, after one turn
};

// Follows a bloon: turns towards it.
class CTargetMovement : public CWeaponTaskMovement,
                        public CObserver<CBloonPoppedEvent>,
                        public CObserver<CBloonEscapedEvent>,
                        public CObserver<CBloonUpgradedEvent> {
public:
  CTargetMovement();                               // 0xa49b30
  virtual ~CTargetMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void OnHit(CBloon *bloon);
  virtual void LoseTarget();
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonUpgradedEvent *event, bool &stop);
  virtual CBloon **GetTarget();
  CBloon *FindTarget();                            // 0xa4a458

  CBloon *target;             // +0x48
  float range;                // +0x50
  float arc;                  // +0x54, degrees to each side
  float turnSpeed;            // +0x58, degrees a second
  float speed;                // +0x5c
  CVec2 direction;             // +0x60
  int mode;                   // +0x68, 1 first, 2 last, 4 close, 8 strong
  float travelled;            // +0x6c, below 0 = has not left the carrier's range yet
  float cutOff;               // +0x70
  bool endsAlone;             // +0x74, without a target
  bool findsOwnTarget;        // +0x75
  bool leavesCarrier;         // +0x76
  CVec2 from;                  // +0x78
  float rangeSquared;         // +0x80, of the carrier
};

// Pulls a bloon back to where it was fired.
class CReturnToSenderMovement : public CWeaponTaskMovement,
                                public CObserver<CBloonPoppedEvent>,
                                public CObserver<CBloonEscapedEvent>,
                                public CObserver<CBloonUpgradedEvent> {
public:
  CReturnToSenderMovement();                       // 0xa48f68
  virtual ~CReturnToSenderMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void OnHit(CBloon *bloon);
  virtual void LoseTarget();
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonUpgradedEvent *event, bool &stop);
  virtual CBloon **GetTarget();
  void Return();                                   // 0xa49500

  float speed;                // +0x48
  float returnSpeed;          // +0x4c
  CVec2 direction;             // +0x50
  CVec2 home;                  // +0x58
  bool returning;             // +0x60
  CBloon *target;             // +0x68
  bool turnsMOABs;            // +0x70
  bool endsNear;              // +0x71, at `homeRadius`
  bool startsAtTarget;        // +0x72
  float homeRadius;           // +0x74
  float hitRadius;            // +0x78
};

// Flies to its bloon, stays on it, comes back.
class CBeeMovement : public CWeaponTaskMovement,
                     public CObserver<CBloonPoppedEvent>,
                     public CObserver<CBloonEscapedEvent>,
                     public CObserver<CBloonUpgradedEvent> {
public:
  CBeeMovement();                                  // 0xa45c74
  virtual ~CBeeMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void OnHit(CBloon *bloon);
  virtual void LoseTarget();
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonUpgradedEvent *event, bool &stop);
  virtual CBloon **GetTarget();

  enum State { kFlying, kOnBloon, kReturning };
  float speed;                // +0x48
  float returnSpeed;          // +0x4c
  CVec2 direction;             // +0x50
  CVec2 home;                  // +0x58
  CBloon *target;             // +0x60
  bool started;               // +0x68
  int state;                  // +0x6c
};

// What a popped or upgraded bloon became. The original loads it twice where once is enough, for a
// reason not known; the volatile only reproduces that.
template <class Event> inline CBloon *NextOf(const Event *event) { return *(CBloon *const volatile *)&event->next; }

// Bees of a swarm look for their own bloons, one bee for each.
class CBeeSwarmMovement : public CWeaponTaskMovement,
                          public CObserver<CBloonPoppedEvent>,
                          public CObserver<CBloonEscapedEvent>,
                          public CObserver<CBloonUpgradedEvent> {
public:
  CBeeSwarmMovement();                             // 0xa466a0
  virtual ~CBeeSwarmMovement() {}
  virtual CWeaponTaskMovement *Clone() const;
  virtual void OnHit(CBloon *bloon);
  virtual void LoseTarget();
  virtual void Start(CWeaponTask *task, CBloon *bloon, CVec2 &at, CVec2 &direction);
  virtual void Update(const float &dt);
  virtual void HandleEvent(CBloonPoppedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonEscapedEvent *event, bool &stop);
  virtual void HandleEvent(CBloonUpgradedEvent *event, bool &stop);
  virtual CBloon **GetTarget();
  void FindTarget();                               // 0xa47200

  enum State { kWandering, kFlying, kOnBloon };
  float speed;                // +0x48
  CVec2 direction;             // +0x4c
  CBloon *target;             // +0x58
  float range;                // +0x60
  bool started;               // +0x64
  int state;                  // +0x68
  float life;                 // +0x6c, 7 to 10 seconds
  float age;                  // +0x70
  float turnsIn;              // +0x74, until it wanders off in another direction
};
