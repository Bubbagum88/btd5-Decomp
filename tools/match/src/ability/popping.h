// Menu objects that pop in and out. Class names are in the binary, member names are ours.
#pragma once
#include <vector>
#include "../transition/transitions.h"
#include "bloon.h"
#include "positionable.h"

enum PopState { POP_HIDDEN, POP_SHOWING, POP_SHOWN, POP_HIDING };

class CPoppingObject : public CBasePositionableObject {
public:
  CPoppingObject(CGameSystemPointers *s, PopState state, TRANSITION_TYPE in, TRANSITION_TYPE out, float seconds);
  virtual ~CPoppingObject();
  virtual void Update(const float &dt);
  virtual void Show();                                                              // slot 48
  virtual void AddStep(float from, float to, float seconds, TRANSITION_TYPE curve);
  virtual void Hide();
  virtual void SetState(PopState s);

  CGameSystemPointers *systems;                // +0xc8
  CTransitions *transitions;                   // +0xd0
  TRANS_ID transition;                         // +0xd8
  PopState state;                              // +0xdc
  float seconds;                               // +0xe0
  float delay;                                 // +0xe4
  bool enabled;                                // +0xe8
  TRANSITION_TYPE in, out;                     // +0xec
  void (*apply)(CPoppingObject *, float);      // +0xf8, what the value from 0 to 1 does: the size by default
};

// Several of them, one after the other.
class CExplodedPoppingObject : public CPoppingObject {
public:
  enum Order { ORDER_RANDOM, ORDER_DISTANCE, ORDER_LIST };
  CExplodedPoppingObject(CGameSystemPointers *s, Order order, PopState state, TRANSITION_TYPE in, TRANSITION_TYPE out,
                         float spread, float seconds);
  virtual ~CExplodedPoppingObject();
  virtual void Update(const float &dt);
  virtual void Show();
  virtual void Hide();
  virtual void SetState(PopState s);
  virtual void Show(float delay);              // slot 52
  virtual void Hide(float delay);
  void Add(CPoppingObject *p);                 // 0x4e70cc
  void SetCentre(const Vec3 &c) { centre = Vec2(c.x, c.y); }
  void Wrap(CBasePositionableObject *p);       // 0x4e71f4

  Order order;                                 // +0x100
  float spread;                                // +0x104, seconds
  Vec2 centre;                                 // +0x108
  std::vector<CPoppingObject *> objects;       // +0x110
};
