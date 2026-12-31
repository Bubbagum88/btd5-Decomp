// CTowerStatModifier: changes to the numbers of a tower, from buffs, labs and specialty buildings. Class names are in the binary,
// members follow the JSON files (btd5/docs/mechanics/modifiers.md). The "Match BTD5 tower" thread matches its methods.
#pragma once
#include <utility>
#include <vector>
#include "targeting_filter.h"

class CSpriteInfo;
class CBaseTower;

typedef std::pair<float, float> StatChange;    // scale, then what is added
// Where a subtask sits in a weapon: the index in each level of its tasks.
struct SubtaskPath {
  SubtaskPath() : weapon(0) {}
  unsigned weapon;
  std::vector<unsigned> indices;       // +0x8
};
typedef std::pair<int, SubtaskPath> SubtaskChange;  // weapon slot, subtask
typedef std::pair<int, bool> SlotChange;            // weapon slot, active

class CTowerStatModifier {
public:
  CTowerStatModifier();                // 0x4bb528
  virtual ~CTowerStatModifier();       // 0x4bb5b0, many more follow it
  void SetEnabledSubtask(const SubtaskChange &subtask, bool enabled);  // 0x4bb774
  StatChange cost;                     // +0x8
  StatChange targetRange;
  StatChange fireDelay;                // +0x18
  StatChange cooldown;
  StatChange cashPerPop;               // +0x28
  StatChange abilityCooldown;
  StatChange projectileLifetime;       // +0x38
  StatChange projectileCutOff;
  StatChange statusDuration;           // +0x48
  StatChange statusSpeedScale;
  StatChange poppingPower;             // +0x58
  StatChange doublePierceChance;       // scale is 0 at the start
  StatChange damage;                   // +0x68
  StatChange motionCurveLoops;
  StatChange fireCount;                // +0x78
  StatChange weaponTargetingArc;
  StatChange aircraftSpeed;            // +0x88
  StatChange projectileSpeed;
  int targetMode;                      // +0x98, 0 = no change
  std::pair<bool, bool> camo;          // +0x9c, set or not, value
  std::pair<bool, bool> popAll;
  StatChange width, height;            // +0xa0, of the footprint
  CSpriteInfo *display;                // +0xb0
  CSpriteInfo *baseDisplay;
  std::vector<SlotChange> activeWeapons;        // +0xc0
  std::vector<SubtaskChange> enabledSubtasks;   // +0xd8
  std::vector<SubtaskChange> disabledSubtasks;  // +0xf0
  CBaseTower *tower;                   // +0x108, set when it is added to one
};
