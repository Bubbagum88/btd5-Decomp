// CTransitions and CTransition as far as the engine objects need them. The bloon thread's sources in ../transition have the whole classes.
#pragma once
#include <vector>

typedef float f32;
typedef int TRANS_ID;
enum TRANSITION_TYPE { TRANSITION_LINEAR };
enum TRANSITION_STATE { TRANSITION_RUNNING, TRANSITION_PAUSED, TRANSITION_DONE, TRANSITION_STOPPED };

struct STransitionStep {
  f32 start, value, end, time, duration;
  int kind;
  TRANSITION_TYPE curve;
  TRANSITION_STATE state;                          // +0x1c
};

class CTransition {
public:
  bool HasStep() const { return current >= 0 && current < (int)steps.size(); }
  TRANSITION_STATE GetState() const { return HasStep() ? steps[current]->state : TRANSITION_STOPPED; }

  char pad[0x28];
  std::vector<STransitionStep *> steps;            // +0x28
  int current;                                     // +0x40
};

class CTransitions {
public:
  CTransitions();                                  // 0x861f54
  ~CTransitions();                                 // 0x862140
  void Update(f32 seconds);                        // 0x862158
  bool Exists(const TRANS_ID &id, bool unused);    // 0x862238
  bool IsDelayed(TRANS_ID id);                     // 0x862260
  f32 GetValue(TRANS_ID id);                       // 0x8622d8
  void Pause(TRANS_ID id);                         // 0x862300
  void Resume(TRANS_ID id);                        // 0x862348
  void Reset(TRANS_ID id);                         // 0x86239c
  void SetDelay(TRANS_ID id, f32 delay, int mode);  // 0x8623f0
  TRANS_ID Reserve(int group, bool keep);          // 0x862444, one without steps
  void AddStep(TRANS_ID id, f32 from, f32 to, f32 seconds, int kind, TRANSITION_TYPE curve);  // 0x862b14
  TRANS_ID Create(f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve, int group, bool keep);  // 0x8625ac
  void DeleteTransition(TRANS_ID id);              // 0x862b68

  bool IsPaused(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_PAUSED; }
  bool IsRunning(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_RUNNING; }
  bool IsDone(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_DONE; }
  bool IsOver(TRANS_ID id) {
    if (!Exists(id, false)) return false;
    TRANSITION_STATE state = transitions[id]->GetState();
    return state == TRANSITION_DONE || state == TRANSITION_STOPPED;
  }

private:
  int created, deleted, count;
  std::vector<CTransition *> transitions;          // +0x10, number 0 stays free
  int unknown28;
};
