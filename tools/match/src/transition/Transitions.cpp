// CTransitions: the list of animated values.
// MATCH 0x861b50 _GLOBAL__sub_I_Transitions.cpp
// MATCH 0x861f54 _ZN12CTransitionsC2Ev
// MATCH 0x861fac _ZN12CTransitions4GrowEi
// MATCH 0x862140 _ZN12CTransitionsD2Ev
// MATCH 0x862158 _ZN12CTransitions6UpdateEf
// MATCH 0x862238 _ZN12CTransitions6ExistsERKib
// MATCH 0x862260 _ZN12CTransitions9IsDelayedEi
// MATCH 0x8622d8 _ZN12CTransitions8GetValueEi
// MATCH 0x862300 _ZN12CTransitions5PauseEi
// MATCH 0x862348 _ZN12CTransitions6ResumeEi
// MATCH 0x86239c _ZN12CTransitions7RestartEi
// MATCH 0x8623c8 _ZN12CTransitions7SetLoopEib
// MATCH 0x8623f0 _ZN12CTransitions8SetDelayEifi
// MATCH 0x86241c _ZN12CTransitions6FinishEi
// MATCH 0x862444 _ZN12CTransitions6CreateEib
// MATCH 0x8625ac _ZN12CTransitions6CreateEfff15TRANSITION_TYPEib
// MATCH 0x862748 _ZN12CTransitions6CreateEffif15TRANSITION_TYPEib
// MATCH 0x8628f0 _ZN12CTransitions3SetEifff15TRANSITION_TYPEib
// MATCH 0x862a00 _ZN12CTransitions3SetEiffif15TRANSITION_TYPEib
// MATCH 0x862b14 _ZN12CTransitions7AddStepEiffif15TRANSITION_TYPE
// MATCH 0x862b40 _ZN12CTransitions7AddStepEifff15TRANSITION_TYPE
// MATCH 0x862b68 _ZN12CTransitions16DeleteTransitionEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "transitions.h"
#include "logger.h"

CTransitions::CTransitions() : created(0), deleted(0), unknown28(0) { count = Grow(10); }
int CTransitions::Grow(int n) {
  transitions.reserve(n);
  for (int i = 0; i < n; ++i) transitions.push_back(0);
  return (int)transitions.size();
}
CTransitions::~CTransitions() {}
void CTransitions::Update(f32 seconds) {
  for (int i = 0; i < count; ++i) {
    CTransition *t = transitions[i];
    if (!t) continue;
    if (t->IsInState(TRANSITION_DONE)) {
      if (t->keep) {
        t->SetState(TRANSITION_STOPPED);
      } else {
        delete t;
        transitions[i] = 0;
        ++deleted;
      }
    } else if (t->IsInState(TRANSITION_RUNNING)) {
      t->Update(t->speed * seconds);
    }
  }
}
bool CTransitions::Exists(const TRANS_ID &id, bool) { return id >= 0 && id < (int)transitions.size(); }
bool CTransitions::IsDelayed(TRANS_ID id) {
  if (Valid(id) && transitions[id]) {
    switch (transitions[id]->delayMode) {
      case 0: return false;
      case 1: return transitions[id]->delay > 0;
      default:
        Logger::Get().Log("Math/Transitions/Transitions.cpp", __PRETTY_FUNCTION__, 214,
                          "ERROR: Unhandled case in CTransitions::IsDelayed().");
    }
  }
  return false;
}
f32 CTransitions::GetValue(TRANS_ID id) {
  if (Valid(id)) return transitions[id]->value;
  return 0;
}
void CTransitions::Pause(TRANS_ID id) {
  if (Valid(id)) transitions[id]->SetState(TRANSITION_PAUSED);
}
void CTransitions::Resume(TRANS_ID id) {
  if (Valid(id)) {
    transitions[id]->SetState(TRANSITION_RUNNING);
    transitions[id]->delay = 0;
  }
}
void CTransitions::Restart(TRANS_ID id) {
  if (Valid(id) && id != 0 && transitions[id]) transitions[id]->Restart();
}
void CTransitions::SetLoop(TRANS_ID id, bool loop) {
  if (Valid(id)) transitions[id]->loop = loop;
}
void CTransitions::SetDelay(TRANS_ID id, f32 delay, int mode) {
  if (Valid(id) && transitions[id]) {
    CTransition *t = transitions[id];
    t->delayMode = mode;
    t->delay = delay;
  }
}
void CTransitions::Finish(TRANS_ID id) {
  if (Valid(id) && transitions[id]) transitions[id]->Finish();
}
TRANS_ID CTransitions::Create(int group, bool keep) {
  TRANS_ID id = FindFree();
  if (!Exists(id, false)) return -1;
  transitions[id] = new CTransition;
  transitions[id]->value = 0;
  transitions[id]->time = 0;
  transitions[id]->keep = keep;
  transitions[id]->delay = 0;
  transitions[id]->group = group;
  transitions[id]->SetState(TRANSITION_STOPPED);
  transitions[id]->delayMode = 0;
  transitions[id]->speed = 1;
  ++created;
  return id;
}
TRANS_ID CTransitions::Create(f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve, int group, bool keep) {
  TRANS_ID id = FindFree();
  if (!Exists(id, false)) return -1;
  transitions[id] = new CTransition;
  transitions[id]->AddStep(from, to, 1, seconds, curve);
  transitions[id]->value = from;
  transitions[id]->time = 0;
  transitions[id]->keep = keep;
  transitions[id]->delay = 0;
  transitions[id]->group = group;
  transitions[id]->SetState(TRANSITION_RUNNING);
  transitions[id]->delayMode = 0;
  transitions[id]->speed = 1;
  ++created;
  return id;
}
TRANS_ID CTransitions::Create(f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve, int group, bool keep) {
  TRANS_ID id = FindFree();
  if (!Exists(id, false)) return -1;
  transitions[id] = new CTransition;
  transitions[id]->AddStep(from, to, kind, seconds, curve);
  transitions[id]->value = from;
  transitions[id]->time = 0;
  transitions[id]->keep = keep;
  transitions[id]->delay = 0;
  transitions[id]->group = group;
  transitions[id]->SetState(TRANSITION_RUNNING);
  transitions[id]->delayMode = 0;
  transitions[id]->speed = 1;
  ++created;
  return id;
}
void CTransitions::Set(TRANS_ID id, f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve, int group, bool keep) {
  if (Valid(id) && transitions[id]) {
    transitions[id]->Clear();
    transitions[id]->AddStep(from, to, 1, seconds, curve);
    transitions[id]->value = from;
    transitions[id]->time = 0;
    transitions[id]->keep = keep;
    transitions[id]->delay = 0;
    transitions[id]->group = group;
    transitions[id]->SetState(TRANSITION_RUNNING);
    transitions[id]->delayMode = 0;
  }
}
void CTransitions::Set(TRANS_ID id, f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve, int group, bool keep) {
  if (Valid(id) && transitions[id]) {
    transitions[id]->Clear();
    transitions[id]->AddStep(from, to, kind, seconds, curve);
    transitions[id]->value = from;
    transitions[id]->time = 0;
    transitions[id]->keep = keep;
    transitions[id]->delay = 0;
    transitions[id]->group = group;
    transitions[id]->SetState(TRANSITION_RUNNING);
    transitions[id]->delayMode = 0;
  }
}
void CTransitions::AddStep(TRANS_ID id, f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve) {
  if (Valid(id)) transitions[id]->AddStep(from, to, kind, seconds, curve);
}
void CTransitions::AddStep(TRANS_ID id, f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve) {
  if (Valid(id)) transitions[id]->AddStep(from, to, 1, seconds, curve);
}
void CTransitions::DeleteTransition(TRANS_ID id) {
  if (Valid(id)) {
    if (transitions[id]) {
      delete transitions[id];
      transitions[id] = 0;
      ++deleted;
    } else {
      Logger::Get().Log("Math/Transitions/Transitions.cpp", __PRETTY_FUNCTION__, 570,
                        "WARNING: tried to delete a non existant transition.");
    }
  }
}
