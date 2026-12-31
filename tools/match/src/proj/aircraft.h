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
class CAircraft : public CBaseTower {
};
