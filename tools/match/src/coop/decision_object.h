// Shows what a player chose after a won co-op battle. The class names are in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <string>
#include "../hud/events.h"
#include "../hud/positionable.h"
#include "network_events.h"

class CFont;
class CGameSystemPointers;
enum EFreeplayDecision { UNDECIDED, WANTS_FREEPLAY, WANTS_TO_LEAVE };

class CFreeplayDecision : public IEvent {
public:
  CFreeplayDecision(bool y) : yes(y) {}
  int yes;                                         // +0x8
};
class CDecisionObject : public CBasePositionableObject {
public:
  CDecisionObject(CGameSystemPointers *systems, boost::shared_ptr<CFont> font, bool isOwn, const std::string &name);  // 0x4e1f90
  char padc8[0x108 - 0xc8];
  int decision;                                    // +0x108, EFreeplayDecision
  char pad10c[0xc];
};
static_assert(sizeof(CDecisionObject) == 0x118, "layout");
