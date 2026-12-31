// CTransitions: all the animated values of the game, by number.
#pragma once
#include "transition.h"

class CTransitions {
public:
  CTransitions();                              // 0x861f54
  int Grow(int count);                         // 0x861fac
  ~CTransitions();                             // 0x862140
  void Update(f32 seconds);                    // 0x862158
  bool Exists(const TRANS_ID &id, bool unused);  // 0x862238
  bool IsDelayed(TRANS_ID id);                 // 0x862260
  f32 GetValue(TRANS_ID id);                   // 0x8622d8
  void Pause(TRANS_ID id);                     // 0x862300
  void Resume(TRANS_ID id);                    // 0x862348
  void Restart(TRANS_ID id);                   // 0x86239c
  void SetLoop(TRANS_ID id, bool loop);        // 0x8623c8
  void SetDelay(TRANS_ID id, f32 delay, int mode);  // 0x8623f0
  void Finish(TRANS_ID id);                    // 0x86241c
  TRANS_ID Create(int group, bool keep);       // 0x862444
  TRANS_ID Create(f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve, int group, bool keep);  // 0x8625ac
  TRANS_ID Create(f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve, int group, bool keep);  // 0x862748
  void Set(TRANS_ID id, f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve, int group, bool keep);  // 0x8628f0
  void Set(TRANS_ID id, f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve, int group, bool keep);  // 0x862a00
  void AddStep(TRANS_ID id, f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve);  // 0x862b14
  void AddStep(TRANS_ID id, f32 from, f32 to, f32 seconds, TRANSITION_TYPE curve);  // 0x862b40
  void DeleteTransition(TRANS_ID id);          // 0x862b68

  bool IsRunning(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_RUNNING; }
  bool IsPaused(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_PAUSED; }
  bool IsOver(TRANS_ID id) {
    if (!Exists(id, false)) return false;
    TRANSITION_STATE state = transitions[id]->GetState();
    return state == TRANSITION_DONE || state == TRANSITION_STOPPED;
  }
  bool IsDone(TRANS_ID id) { return Exists(id, false) && transitions[id]->GetState() == TRANSITION_DONE; }
  CTransition *Get(TRANS_ID id) {
    Exists(id, false);
    return transitions[id];
  }

private:
  bool Valid(TRANS_ID id) const { return id >= 0 && id < (int)transitions.size(); }
  TRANS_ID FindFree() {
    for (;;) {
      for (int i = 1; i < count; ++i) {
        if (!transitions[i]) return i;
      }
      count = Grow(100);
    }
  }

  int created;
  int deleted;                                 // +0x04
  int count;                                   // +0x08
  std::vector<CTransition *> transitions;      // +0x10, number 0 stays free
  int unknown28;
};
