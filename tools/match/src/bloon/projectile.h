// What the bloon side needs of a projectile. The whole class is in src/proj/task.h.
#pragma once
#include "positionable.h"

class CBloon;
class CProjectile : public CBasePositionableObject {
public:
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void vf52();
  virtual void vf53();
  virtual void vf54();
  virtual void vf55();
  virtual void vf56();
  virtual void vf57();
  virtual void vf58();
  virtual void vf59();
  virtual void Hit(CBloon *bloon);     // slot 60
  bool CanTargetCamo() const;          // 0x5869c8
  float GetRadius() const { return radius; }
  Vec2 GetLast() const { return last; }

  char padc8[0x10];
  bool done;                           // +0xd8
  char padd9[0xe7];
  unsigned hitId;                      // +0x1c0
  char pad1c4[0x64];
  int pierce;                          // +0x228, -1 = no limit
  int hitMode;                         // +0x22c
  int passes;                          // +0x230, statuses of bloons that it does not touch
  char pad234[0x10];
  float radius;                        // +0x244
  char pad248[0x1c];
  Vec2 last;                           // +0x264, position
  char pad26c[0x14];
  CBloon *target;                      // +0x280
  bool fixedPierce;                    // +0x288
  bool onlyTarget;                     // +0x289, passes the others
};
enum { kHitsMOABsOnce = 1, kHitsOnArrival = 4 };
