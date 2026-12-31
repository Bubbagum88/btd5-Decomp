// Behaviour trees: the file client is built from them. File name chosen, class names from the binary.
// MATCH 0x7e860c _ZNK13BehaviourTree6Action7GetTextEv
// MATCH 0x7ea09c _ZN13BehaviourTree9Decorator5BeginEPNS_11IBlackboardE
// MATCH 0x7ea0f0 _ZN13BehaviourTree9Decorator5ResetEPNS_11IBlackboardE
// MATCH 0x7ea124 _ZN13BehaviourTree9Decorator6UpdateEPNS_11IBlackboardERKf
// MATCH 0x7ea170 _ZN13BehaviourTree10ForceState8EvaluateEPNS_11IBlackboardE
// MATCH 0x7ea190 _ZNK13BehaviourTree10ForceState7GetTextEv
// MATCH 0x7ea22c _ZN13BehaviourTree9CompositeC2ERKNS_5eLoopE
// MATCH 0x7ea264 _ZN13BehaviourTree9CompositeC2ERKS0_
// MATCH 0x7ea3f8 _ZN13BehaviourTree9CompositeD0Ev
// MATCH 0x7ea3fc _ZNK13BehaviourTree9Composite7GetTextEv
// MATCH 0x7ea480 _ZN13BehaviourTree9Composite5BeginEPNS_11IBlackboardE
// MATCH 0x7ea548 _ZN13BehaviourTree9Composite5ResetEPNS_11IBlackboardE
// MATCH 0x7ea59c _ZN13BehaviourTree9Composite6UpdateEPNS_11IBlackboardERKf
// MATCH 0x7ea668 _ZN13BehaviourTree8Sequence8EvaluateEPNS_11IBlackboardE
// MATCH 0x7ea738 _ZN13BehaviourTree8Selector8EvaluateEPNS_11IBlackboardE
// MATCH 0x7ea7f8 _ZN13BehaviourTree9DecoratorD0Ev
// MATCH 0x7ea82c _ZNK13BehaviourTree9Decorator5CloneEv
// MATCH 0x7ea8a8 _ZN13BehaviourTree9Decorator8EvaluateEPNS_11IBlackboardE
// MATCH 0x7ea8b8 _ZN13BehaviourTree10ForceStateD0Ev
// MATCH 0x7ea8ec _ZNK13BehaviourTree10ForceState5CloneEv
// MATCH 0x7ea960 _ZN13BehaviourTree9DecoratorD2Ev
// MATCH 0x7ea988 _ZN13BehaviourTree8SequenceD0Ev
// MATCH 0x7eaa34 _ZNK13BehaviourTree8Sequence5CloneEv
// MATCH 0x7eaa84 _ZN13BehaviourTree8SelectorD0Ev
// MATCH 0x7eab30 _ZNK13BehaviourTree8Selector5CloneEv
// MATCH 0x7eab80 _ZN13BehaviourTree9CompositeD2Ev
#include "behaviour_tree.h"

using namespace BehaviourTree;

// 0x7ea09c
void Decorator::Begin(IBlackboard *blackboard) {
  if (child) {
    child->Begin(blackboard);
    Evaluate(blackboard);
  } else {
    status = kFailure;
  }
}

// 0x7ea0f0
void Decorator::Reset(IBlackboard *blackboard) {
  if (child) child->Reset(blackboard);
  Action::Reset(blackboard);
}

// 0x7ea124
void Decorator::Update(IBlackboard *blackboard, const float &time) {
  if (child->status == kRunning) child->Update(blackboard, time);
  Evaluate(blackboard);
}

// 0x7ea170
void ForceState::Evaluate(IBlackboard *blackboard) {
  status = child->status;
  if (status != kRunning) status = state;
}

// 0x7ea190
std::string ForceState::GetText() const {
  switch (state) {
    case kSuccess: return "Success";
    case kRunning: return "Running";
    case kFailure: return "Failure";
    default: return "";
  }
}

// 0x7ea22c
Composite::Composite(const eLoop &l) : loop(l) { children = new std::vector<Action *>(); }

// 0x7ea264
Composite::Composite(const Composite &other) : loop(other.loop) {
  children = new std::vector<Action *>();
  for (std::vector<Action *>::iterator it = other.children->begin(); it != other.children->end(); ++it) children->push_back(*it ? (*it)->Clone() : NULL);
}

// 0x7ea3fc
std::string Composite::GetText() const {
  if (loop == kLoop) return "Looping";
  if (loop == kLoopOnSuccess) return "Loop on success";
  if (loop == kLoopOnFailure) return "Loop on failure";
  return "";
}

// 0x7ea480
void Composite::Begin(IBlackboard *blackboard) {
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

// 0x7ea548
void Composite::Reset(IBlackboard *blackboard) {
  if (children && current < children->size() && (*children)[current]) (*children)[current]->Reset(blackboard);
  current = 0;
  Action::Reset(blackboard);
}

// 0x7ea59c
void Composite::Update(IBlackboard *blackboard, const float &time) {
  if (status != kRunning) return;
  Action *child = (*children)[current];
  if (child->status == kRunning) child->Update(blackboard, time);
  Evaluate(blackboard);
  if ((status == kSuccess && (loop == kLoopOnSuccess || loop == kLoop)) || (status == kFailure && (loop == kLoopOnFailure || loop == kLoop))) {
    Reset(blackboard);
    Begin(blackboard);
  }
}

// 0x7ea668
void Sequence::Evaluate(IBlackboard *blackboard) {
  Action *child = (*children)[current];
  switch (child->status) {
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
    case kIdle: status = kFailure; break;
    default: status = child->status; break;
  }
}

// 0x7ea738
void Selector::Evaluate(IBlackboard *blackboard) {
  Action *child = (*children)[current];
  switch (child->status) {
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
    case kIdle: status = kFailure; break;
    default: status = child->status; break;
  }
}
