// MATCH 0x888134 _ZNK23CBasePositionableObject16GetWorldPositionEv
#include "positionable.h"

// Parents' positions add up, without their angle and scale.
CVec2 CBasePositionableObject::GetWorldPosition() const {
  if (parent) return parent->GetWorldPosition() + GetPosition();
  return GetPosition();
}
