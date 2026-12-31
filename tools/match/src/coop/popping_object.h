// An object that pops in and out, for the menus. src/ability/PoppingObject.cpp has it all.
#pragma once
#include "../hud/positionable.h"
#include "../transition/transitions.h"

class CGameSystemPointers;
enum PopState { POP_HIDDEN, POP_SHOWING, POP_SHOWN, POP_HIDING };
class CPoppingObject : public CBasePositionableObject {
public:
  CPoppingObject(CGameSystemPointers *s, PopState state, TRANSITION_TYPE in, TRANSITION_TYPE out, float seconds);  // 0x50c360
  virtual ~CPoppingObject();
  virtual void Update(const float &dt);
  virtual void Show();                             // 0x50c4f8
  virtual void AddStep(float from, float to, float seconds, TRANSITION_TYPE curve);
  virtual void Hide();                             // 0x50c5e4
  virtual void SetState(PopState s);
  char padc8[0x100 - 0xc8];
};
