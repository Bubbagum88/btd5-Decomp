// The towers of a battle. Method names are ours.
#pragma once
#include <vector>
#include "vec2.h"

class CBaseTower;
class CTowerManager {
public:
  void GetByCost(std::vector<CBaseTower *> &out) const;                               // 0x76f34c, most valuable first
  void GetInRange(Vec2 at, float radius, std::vector<CBaseTower *> &out) const;       // 0x76f278
};
