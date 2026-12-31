// Planes and helicopters. CAircraft and SPursuitInfo are in the binary, the names of their members are ours.
#pragma once
#include "bezier_curve.h"
#include "task.h"

class CAircraft;
struct SPursuitInfo : public CObserver<CBloonEscapedEvent>,
                      public CObserver<CBloonPoppedEvent>,
                      public CObserver<CBloonUpgradedEvent> {
  SPursuitInfo();                                    // 0x4b5894
  void Start(CEventManager *events, CAircraft *a);   // 0x4b58b8
  void Stop(CEventManager *events);                  // 0x4b5988
  virtual void On(CBloonEscapedEvent *event, bool *stop);
  virtual void On(CBloonPoppedEvent *event, bool *stop);
  virtual void On(CBloonUpgradedEvent *event, bool *stop);
  CBloon *target;                     // +0x30
  CAircraft *aircraft;                // +0x38
};
class CPath;
class CSparseGraph;
struct SGraphNode;
class CDebugOutlineCircle : public CBasePositionableObject {
public:
  CDebugOutlineCircle(const Vec2 &at, const float &radius, const unsigned &colour);  // 0x778754
  void Build();                                      // 0x7787dc
  char padc8[0x18];
};
class CAircraft : public CBaseTower {
public:
  // How it flies. The last two are the Chinook's.
  enum { kPath = 1, kPatrol = 2, kStays = 4, kFollows = 8, kCarries = 0x10, kHunts = 0x20 };
  CAircraft();                        // 0x4b2900
  virtual ~CAircraft();
  virtual void Update(const float &dt);
  virtual void OnRemoved();
  virtual int GetPops() const;
  virtual void AddPops(int n, CBloon *bloon);
  virtual void SendAim(AimList &out);
  void SetBase(CBaseTower *t);        // 0x4b2d0c
  void TakeOff();                     // 0x4b2d4c
  CBloon *FindPrey() const;           // 0x4b2e7c
  void MakeCurves();                  // 0x4b2f34, to the prey and back
  void Fly(float dt);                 // 0x4b3268
  void Draw();                   // 0x4b3b4c
  float GetPathLength() const;        // 0x4b3ba0
  void FlyAlong(const SGraphNode &line);  // 0x4b3bb4
  void FlyAround(Vec2 at);            // 0x4b3cb8
  void SetPath(int kind, bool restart);   // 0x4b3d94
  void SetMode(int m);                // 0x4b3e60
  void FlyOnPath(float dt);           // 0x4b3f38
  void FlyToPath(float dt);           // 0x4b4140
  void KeepApart(float dt);           // 0x4b464c
  void Turn(float dt);                // 0x4b47ac
  void SetHome(Vec2 at);              // 0x4b4ba8
  Vec2 GetHome() const { return home; }
  float GetAlong() const { return along; }
  void MoveInside(Vec2 to);

  int mode;                           // +0x2f8
  int modeBefore;                     // +0x2fc
  bool unknown300;
  CSparseGraph *graph;                // +0x308, of its own path
  CPath *path;                        // +0x310
  int kind;                           // +0x318, of the path
  bool onPath;                        // +0x31c
  float along;                        // +0x320, distance
  Vec2 direction;                     // +0x324
  Vec2 centre;                        // +0x32c, of the path
  bool leaves;                        // +0x334, at the end of the path
  Vec2 home;                          // +0x338
  int carriedId;                      // +0x340
  Vec2 carriedTo;                     // +0x344
  bool carrying;                      // +0x34c
  bool waiting;                       // +0x34d
  float wait;                         // +0x350, seconds
  CMapMaskModifier *reserved;         // +0x358, where the carried tower goes
  bool carriedFlag;                   // +0x360, unknown137 of the carried tower
  int unknown364;                     // never set in this file
  Vec2 patrolA, patrolB;              // +0x368
  int patrolTo;                       // +0x378
  SPursuitInfo pursuit;               // +0x380
  CDebugOutlineCircle *top;           // +0x3c0, drawn before the tower
  CDebugOutlineCircle *bottom;        // +0x3c8
  CBaseTower *base;                   // +0x3d0
  float pathScale;                    // +0x3d8
  float speed;                        // +0x3dc
  bool homing;                        // +0x3e0, flies to bloons
  unsigned leg;                       // +0x3e4, of the curves
  std::vector<CBezierCurve> curves;   // +0x3e8
  CBloon *prey;                       // +0x400
  std::vector<int> allowedModes;      // +0x408, AvailableFlightModes
  bool homeChanged;                   // +0x420, not sent yet
};
