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
  Conditional(const T &c) : condition(c) {}
  virtual void Begin(IBlackboard *blackboard) { status = condition ? kSuccess : kFailure; }
  virtual Action *Clone() const { return new Conditional(*this); }

  T condition;  // +0x10
};

// Several steps.
class Composite : public Action {
public:
  Composite(const eLoop &l) : loop(l) { children = new std::vector<Action *>(); }
  Composite(const Composite &other) : loop(other.loop) {
    children = new std::vector<Action *>();
    for (std::vector<Action *>::iterator it = other.children->begin(); it != other.children->end(); ++it) AddChild(*it ? (*it)->Clone() : NULL);
  }
  virtual void Begin(IBlackboard *blackboard) {
    current = 0;
    if (children == NULL || children->size() == 0) {
      status = kFailure;
      return;
    }
    Action *child = (*children)[current];
    if (child) {
      child->Begin(blackboard);
      Evaluate(blackboard);
    } else {
      status = kFailure;
    }
    if ((status == kSuccess && (loop == kLoopOnSuccess || loop == kLoop)) || (status == kFailure && (loop == kLoopOnFailure || loop == kLoop)))
      status = kRunning;
  }
  virtual void Reset(IBlackboard *blackboard) {
    if (children && current < children->size() && (*children)[current]) (*children)[current]->Reset(blackboard);
    current = 0;
    Action::Reset(blackboard);
  }
  virtual void Update(IBlackboard *blackboard, const float &time) {
    if (status != kRunning) return;
    Action *child = (*children)[current];
    if (child->status == kRunning) child->Update(blackboard, time);
    Evaluate(blackboard);
    if ((status == kSuccess && (loop == kLoopOnSuccess || loop == kLoop)) || (status == kFailure && (loop == kLoopOnFailure || loop == kLoop))) {
      Reset(blackboard);
      Begin(blackboard);
    }
  }
  virtual ~Composite() {
    if (children) {
      for (std::vector<Action *>::iterator it = children->begin(); it != children->end(); ++it) delete *it;
      children->clear();
      delete children;
    }
  }
  virtual std::string GetText() const {
    if (loop == kLoopOnSuccess) return "Loop on success";
    if (loop == kLoopOnFailure) return "Loop on failure";
    if (loop == kLoop) return "Looping";
    return "";
  }
  virtual void Evaluate(IBlackboard *blackboard) = 0;  // +0x38, the status after a step

  void AddChild(Action *child) {
    if (children) children->push_back(child);
  }

  std::vector<Action *> *children;  // +0x10
  unsigned current;                 // +0x18
  eLoop loop;                       // +0x1c
};

// All steps, until one fails.
class Sequence : public Composite {
public:
  Sequence(const eLoop &loop = kOnce) : Composite(loop) {}
  virtual Action *Clone() const { return new Sequence(*this); }
  virtual void Evaluate(IBlackboard *blackboard) {
    Action *child = (*children)[current];
    switch (child->status) {
      case kIdle: status = kFailure; break;
      case kSuccess:
        if (current == children->size() - 1) {
          status = kSuccess;
        } else {
          child->Reset(blackboard);
          ++current;
          (*children)[current]->Begin(blackboard);
          Evaluate(blackboard);
        }
        break;
      default: status = child->status; break;
    }
  }
};

// The steps until one works.
class Selector : public Composite {
public:
  Selector(const eLoop &loop = kOnce) : Composite(loop) {}
  virtual Action *Clone() const { return new Selector(*this); }
  virtual void Evaluate(IBlackboard *blackboard) {
    Action *child = (*children)[current];
    switch (child->status) {
      case kIdle: status = kFailure; break;
      case kFailure:
        if (current == children->size() - 1) {
          status = kFailure;
        } else {
          child->Reset(blackboard);
          ++current;
          child = (*children)[current];
          if (child) {
            child->Begin(blackboard);
            Evaluate(blackboard);
          } else {
            status = kFailure;
          }
        }
        break;
      default: status = child->status; break;
    }
  }
};

// One step with something added.
class Decorator : public Action {
public:
  Decorator(Action *c) : child(c) {}
  Decorator(const Decorator &other) : child(other.child ? other.child->Clone() : NULL) {}
  virtual void Begin(IBlackboard *blackboard) {
    if (child) {
      child->Begin(blackboard);
      Evaluate(blackboard);
    } else {
      status = kFailure;
    }
  }
  virtual void Reset(IBlackboard *blackboard) {
    if (child) child->Reset(blackboard);
    Action::Reset(blackboard);
  }
  virtual void Update(IBlackboard *blackboard, const float &time) {
    if (child->status == kRunning) child->Update(blackboard, time);
    Evaluate(blackboard);
  }
  virtual ~Decorator() { delete child; }
  virtual Action *Clone() const { return new Decorator(*this); }
  virtual void Evaluate(IBlackboard *blackboard) { status = child->status; }

  Action *child;  // +0x10
};

// Any end of the step becomes this status.
class ForceState : public Decorator {
public:
  ForceState(Action *child, eStatus s) : Decorator(child), state(s) {}
  virtual Action *Clone() const { return new ForceState(*this); }
  virtual std::string GetText() const {
    switch (state) {
      case kRunning: return "Running";
      case kSuccess: return "Success";
      case kFailure: return "Failure";
      default: return "";
    }
  }
  virtual void Evaluate(IBlackboard *blackboard) {
    status = child->status;
    if (status != kRunning) status = state;
  }

  eStatus state;  // +0x18
};
}  // namespace BehaviourTree

struct SNKErrorBlackboard : BehaviourTree::IBlackboard {
  NKError error;  // +0x8
};
