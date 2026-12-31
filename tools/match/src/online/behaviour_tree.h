// Behaviour trees: work done step by step, over several frames. Class names from the binary, method and member names ours.
#pragma once
#include <string>
#include <vector>
#include "nk_module.h"

namespace BehaviourTree {
enum eStatus { kIdle, kRunning, kSuccess, kFailure };
enum eLoop { kOnce, kLoopOnSuccess, kLoopOnFailure, kLoop };

// What the steps of a tree share.
class IBlackboard {
public:
  virtual ~IBlackboard() {}
};

class Action {
public:
  Action() : status(kIdle), lastStatus(kIdle) {}
  virtual void Begin(IBlackboard *blackboard) = 0;
  virtual void Reset(IBlackboard *blackboard) {
    lastStatus = status != kIdle ? status : lastStatus;
    status = kIdle;
  }
  virtual void Update(IBlackboard *blackboard, const float &time) {}
  virtual ~Action() {}
  virtual Action *Clone() const = 0;
  virtual std::string GetText() const { return ""; }

  eStatus status;      // +0x8
  eStatus lastStatus;  // +0xc
};

class Leaf : public Action {};

struct ABool {
  ABool(bool v) : value(v) {}
  operator bool() const { return value; }
  bool value;
};

template <class T> class Conditional : public Leaf {
public:
  static Conditional *Create(const T &condition) { return new Conditional(condition); }
  Conditional(const T &c) : condition(c) {}
  virtual void Begin(IBlackboard *blackboard) { status = condition ? kSuccess : kFailure; }
  virtual Action *Clone() const { return new Conditional(*this); }

  T condition;  // +0x10
};

// Several steps.
class Composite : public Action {
public:
  Composite(const eLoop &l);  // 0x7ea22c
  Composite(const Composite &other);  // 0x7ea264
  virtual void Begin(IBlackboard *blackboard);  // 0x7ea480
  virtual void Reset(IBlackboard *blackboard);  // 0x7ea548
  virtual void Update(IBlackboard *blackboard, const float &time);  // 0x7ea59c
  virtual ~Composite() {
    if (children) {
      for (std::vector<Action *>::iterator it = children->begin(); it != children->end(); ++it) delete *it;
      children->clear();
      delete children;
    }
  }
  virtual std::string GetText() const;  // 0x7ea3fc
  virtual void Evaluate(IBlackboard *blackboard) = 0;  // +0x38, the status after a step

  inline Composite *AddChild(Action *child) {
    if (children) children->push_back(child);
    return this;
  }

  std::vector<Action *> *children;  // +0x10
  unsigned current;                 // +0x18
  eLoop loop;                       // +0x1c
};

// All steps, until one fails.
class Sequence : public Composite {
public:
  static Sequence *Create(const eLoop &loop = kOnce) { return new Sequence(loop); }
  Sequence(const eLoop &loop) : Composite(loop) {}
  virtual Action *Clone() const { return new Sequence(*this); }
  virtual void Evaluate(IBlackboard *blackboard);  // 0x7ea668
};

// The steps until one works.
class Selector : public Composite {
public:
  static Selector *Create(const eLoop &loop = kOnce) { return new Selector(loop); }
  Selector(const eLoop &loop) : Composite(loop) {}
  virtual Action *Clone() const { return new Selector(*this); }
  virtual void Evaluate(IBlackboard *blackboard);  // 0x7ea738
};

// One step with something added.
class Decorator : public Action {
public:
  Decorator(Action *c) : child(c) {}
  Decorator(const Decorator &other) : child(other.child ? other.child->Clone() : NULL) {}
  virtual void Begin(IBlackboard *blackboard);  // 0x7ea09c
  virtual void Reset(IBlackboard *blackboard);  // 0x7ea0f0
  virtual void Update(IBlackboard *blackboard, const float &time);  // 0x7ea124
  virtual ~Decorator() { delete child; }
  virtual Action *Clone() const { return new Decorator(*this); }
  virtual void Evaluate(IBlackboard *blackboard) { status = child->status; }

  Action *child;  // +0x10
};

// Any end of the step becomes this status.
class ForceState : public Decorator {
public:
  static ForceState *Create(Action *child, eStatus state) { return new ForceState(child, state); }
  ForceState(Action *child, eStatus s) : Decorator(child), state(s) {}
  virtual Action *Clone() const { return new ForceState(*this); }
  virtual std::string GetText() const;  // 0x7ea190
  virtual void Evaluate(IBlackboard *blackboard);  // 0x7ea170

  eStatus state;  // +0x18
};
}  // namespace BehaviourTree

struct SNKErrorBlackboard : BehaviourTree::IBlackboard {
  NKError error;  // +0x8
};
