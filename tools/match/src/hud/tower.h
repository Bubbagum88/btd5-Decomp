// What the interface needs of towers. CBaseTower is in the binary, member names are ours.
#pragma once
#include "positionable.h"

class CBaseTower : public CBasePositionableObject {
public:
  char padc8[0x2ee - 0xc8];
  bool onPlinth;               // +0x2ee, of The Crucible, guessed from its use
};
