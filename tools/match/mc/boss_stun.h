// What a boss throws at the towers. The class name is in the binary.
#pragma once
#include "bloon.h"

class CBossStunProjectile : public CBasePositionableObject {
public:
  CBossStunProjectile(BattleSystems *s, CVec2 from, CVec2 to);  // 0x7bddc0
  virtual ~CBossStunProjectile();
  bool IsDone() const;                             // 0x7be9e0
  char padc8[0x80];
};
