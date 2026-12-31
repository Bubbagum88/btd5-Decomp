// Transition: a value that runs through steps, each with an easing curve. Names from debug texts, members are ours.
#pragma once
#include <vector>

typedef float f32;
typedef int TRANS_ID;

// In the order of kEasings (constants/easing_names.h).
enum TRANSITION_TYPE {
  TRANSITION_LINEAR,
  TRANSITION_QUAD_OUT,
  TRANSITION_QUAD_IN,
  TRANSITION_QUAD_IN_OUT,
  TRANSITION_QUAD_OUT_IN,
  TRANSITION_BACK_IN,
  TRANSITION_BACK_OUT,
  TRANSITION_BACK_IN_OUT,
  TRANSITION_BACK_OUT_IN,
  TRANSITION_BOUNCE_IN,
  TRANSITION_BOUNCE_OUT,
  TRANSITION_BOUNCE_IN_OUT,
  TRANSITION_BOUNCE_OUT_IN,
  TRANSITION_ELASTIC_IN,
  TRANSITION_ELASTIC_OUT,
  TRANSITION_ELASTIC_IN_OUT,
  TRANSITION_ELASTIC_OUT_IN,
  TRANSITION_BACK_AND_FORTH
};
enum TRANSITION_STATE { TRANSITION_RUNNING, TRANSITION_PAUSED, TRANSITION_DONE, TRANSITION_STOPPED };

// (time, start, change, duration)
typedef f32 (*TransitionFunction)(f32, f32, f32, f32);

struct STransitionStep {
  STransitionStep() : function(0) {}
  f32 start;
  f32 value;                                   // +0x04
  f32 end;                                     // +0x08
  f32 time;                                    // +0x0c
  f32 duration;                                // +0x10
  int kind;                                    // +0x14, 1 everywhere seen
  TRANSITION_TYPE curve;                       // +0x18
  TRANSITION_STATE state;                      // +0x1c
  TransitionFunction function;                 // +0x20
};

class CTransition {
public:
  CTransition();                               // 0x85d5a8
  ~CTransition();                              // 0x85d5c4
  void Clear();                                // 0x85d638
  void AddStep(f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve);  // 0x85d698
  void Restart();                              // 0x85d86c
  void Finish();                               // 0x85d8e4
  void Update(f32 seconds);                    // 0x85d960
  bool HasStep() const { return current >= 0 && current < (int)steps.size(); }
  void SetState(TRANSITION_STATE state) {
    if (HasStep()) steps[current]->state = state;
  }
  TRANSITION_STATE GetState() const { return HasStep() ? steps[current]->state : TRANSITION_STOPPED; }
  bool IsInState(TRANSITION_STATE state) const { return HasStep() && steps[current]->state == state; }
  void Begin(int step) {
    current = step;
    value = 0;
    time = 0;
    if (step >= 0 && step < (int)steps.size()) {
      steps[step]->value = steps[step]->start;
      steps[current]->time = 0;
      steps[current]->state = TRANSITION_RUNNING;
      value = steps[current]->value;
      time = steps[current]->time;
    }
    finished = false;
    delay = 0;
  }

  f32 value;
  f32 time;                                    // +0x04
  bool finished;                               // +0x08
  bool loop;                                   // +0x09
  bool keep;                                   // +0x0a, stays after the end instead of being deleted
  int delayMode;                               // +0x0c, 1: waits for `delay`
  f32 delay;                                   // +0x10
  f32 *target;                                 // +0x18, gets the value too
  int group;                                   // +0x20
  f32 speed;                                   // +0x24
  std::vector<STransitionStep *> steps;        // +0x28
  int current;                                 // +0x40
};
