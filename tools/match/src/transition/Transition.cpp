// CTransition: one animated value, and the easing curves (Robert Penner's).
// NEAR 0x85d574 _ZL12BackAndForthffff (register names)
// MATCH 0x85c7d4 _GLOBAL__sub_I_Transition.cpp
// MATCH 0x85cbd8 _ZL6Linearffff
// MATCH 0x85cbe4 _ZL6QuadInffff
// MATCH 0x85cbf4 _ZL7QuadOutffff
// MATCH 0x85cc10 _ZL9QuadInOutffff
// MATCH 0x85cc58 _ZL9QuadOutInffff
// MATCH 0x85cca8 _ZL6BackInffff
// MATCH 0x85ccd8 _ZL7BackOutffff
// MATCH 0x85cd14 _ZL9BackInOutffff
// MATCH 0x85cd90 _ZL9BackOutInffff
// MATCH 0x85ce1c _ZL8BounceInffff
// MATCH 0x85cf08 _ZL9BounceOutffff
// MATCH 0x85cfcc _ZL11BounceInOutffff
// MATCH 0x85d1ac _ZL11BounceOutInffff
// MATCH 0x85d384 _ZL9ElasticInffff
// MATCH 0x85d3d4 _ZL10ElasticOutffff
// MATCH 0x85d414 _ZL12ElasticInOutffff
// MATCH 0x85d4d4 _ZL12ElasticOutInffff
// MATCH 0x85d5a8 _ZN11CTransitionC2Ev
// MATCH 0x85d5c4 _ZN11CTransitionD2Ev
// MATCH 0x85d638 _ZN11CTransition5ClearEv
// MATCH 0x85d698 _ZN11CTransition7AddStepEffif15TRANSITION_TYPE
// MATCH 0x85d86c _ZN11CTransition7RestartEv
// MATCH 0x85d8e4 _ZN11CTransition6FinishEv
// MATCH 0x85d960 _ZN11CTransition6UpdateEf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "transition.h"
#include "logger.h"

static f32 Linear(f32 t, f32 b, f32 c, f32 d) { return c / d * t + b; }
static f32 QuadIn(f32 t, f32 b, f32 c, f32 d) {
  t /= d;
  return c * t * t + b;
}
static f32 QuadOut(f32 t, f32 b, f32 c, f32 d) {
  t /= d;
  return -c * t * (t - 2) + b;
}
static f32 QuadInOut(f32 t, f32 b, f32 c, f32 d) {
  t /= d / 2;
  if (t < 1) return c / 2 * t * t + b;
  --t;
  return -c / 2 * (t * (t - 2) - 1) + b;
}
static f32 QuadOutIn(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return QuadOut(t * 2, b, c / 2, d);
  return QuadIn(t * 2 - d, b + c / 2, c / 2, d);
}
static f32 BackIn(f32 t, f32 b, f32 c, f32 d) {
  f32 s = 1.70158f;
  t /= d;
  return c * t * t * ((s + 1) * t - s) + b;
}
static f32 BackOut(f32 t, f32 b, f32 c, f32 d) {
  f32 s = 1.70158f;
  t = t / d - 1;
  return c * (t * t * ((s + 1) * t + s) + 1) + b;
}
static f32 BackInOut(f32 t, f32 b, f32 c, f32 d) {
  f32 s = 1.70158f;
  t /= d / 2;
  s *= 1.525f;
  if (t < 1) return c / 2 * (t * t * ((s + 1) * t - s)) + b;
  t -= 2;
  return c / 2 * (t * t * ((s + 1) * t + s) + 2) + b;
}
static f32 BackOutIn(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return BackOut(t * 2, b, c / 2, d);
  return BackIn(t * 2 - d, b + c / 2, c / 2, d);
}
static f32 BounceOut(f32 t, f32 b, f32 c, f32 d) {
  t /= d;
  if (t < 1 / 2.75f) return c * (7.5625f * t * t) + b;
  if (t < 2 / 2.75f) {
    t -= 1.5f / 2.75f;
    return c * (7.5625f * t * t + 0.75f) + b;
  }
  if (t < 2.5f / 2.75f) {
    t -= 2.25f / 2.75f;
    return c * (7.5625f * t * t + 0.9375f) + b;
  }
  t -= 2.625f / 2.75f;
  return c * (7.5625f * t * t + 0.984375f) + b;
}
static f32 BounceIn(f32 t, f32 b, f32 c, f32 d) { return c - BounceOut(d - t, 0, c, d) + b; }
static f32 BounceInOut(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return BounceIn(t * 2, 0, c, d) * 0.5f + b;
  return BounceOut(t * 2 - d, 0, c, d) * 0.5f + c * 0.5f + b;
}
static f32 BounceOutIn(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return BounceOut(t * 2, b, c / 2, d);
  return BounceIn(t * 2 - d, b + c / 2, c / 2, d);
}
static f32 ElasticOut(f32 t, f32 b, f32 c, f32 d) {
  t /= d;
  f32 ts = t * t;
  f32 tc = ts * t;
  return b + c * (-0.5f * tc * ts + -1 * ts * ts + 7 * tc + -10 * ts + 5.5f * t);
}
static f32 ElasticIn(f32 t, f32 b, f32 c, f32 d) { return c - ElasticOut(d - t, 0, c, d) + b; }
static f32 ElasticInOut(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return ElasticIn(t * 2, 0, c, d) * 0.5f + b;
  return ElasticOut(t * 2 - d, 0, c, d) * 0.5f + c * 0.5f + b;
}
static f32 ElasticOutIn(f32 t, f32 b, f32 c, f32 d) {
  if (t < d / 2) return ElasticOut(t * 2, b, c / 2, d);
  return ElasticIn(t * 2 - d, b + c / 2, c / 2, d);
}
// Bezier curve from b over b + 2c back to b.
static f32 BackAndForth(f32 t, f32 b, f32 c, f32 d) {
  t /= d;
  f32 middle = b + c + c;
  f32 u = 1 - t;
  return u * u * b + 2 * t * u * middle + t * t * b;
}

static f32 (*GetTransitionFunctionFromType(const TRANSITION_TYPE &type))(f32, f32, f32, f32) {
  switch (type) {
    case TRANSITION_LINEAR: return Linear;
    case TRANSITION_QUAD_OUT: return QuadOut;
    case TRANSITION_QUAD_IN: return QuadIn;
    case TRANSITION_QUAD_IN_OUT: return QuadInOut;
    case TRANSITION_QUAD_OUT_IN: return QuadOutIn;
    case TRANSITION_BACK_IN: return BackIn;
    case TRANSITION_BACK_OUT: return BackOut;
    case TRANSITION_BACK_IN_OUT: return BackInOut;
    case TRANSITION_BACK_OUT_IN: return BackOutIn;
    case TRANSITION_BOUNCE_IN: return BounceIn;
    case TRANSITION_BOUNCE_OUT: return BounceOut;
    case TRANSITION_BOUNCE_IN_OUT: return BounceInOut;
    case TRANSITION_BOUNCE_OUT_IN: return BounceOutIn;
    case TRANSITION_ELASTIC_IN: return ElasticIn;
    case TRANSITION_ELASTIC_OUT: return ElasticOut;
    case TRANSITION_ELASTIC_IN_OUT: return ElasticInOut;
    case TRANSITION_ELASTIC_OUT_IN: return ElasticOutIn;
    case TRANSITION_BACK_AND_FORTH: return BackAndForth;
    default:
      Logger::Get().Log("Math/Transitions/Transition.cpp", __PRETTY_FUNCTION__, 72,
                        "ERROR: Unhandled case in GetTransitionFunctionFromType().");
      return Linear;
  }
}

CTransition::CTransition() : finished(false), loop(false), target(0), current(-1) {}
CTransition::~CTransition() { Clear(); }
void CTransition::Clear() {
  for (size_t i = 0; i < steps.size(); ++i) {
    if (steps[i]) {
      delete steps[i];
      steps[i] = 0;
    }
  }
  steps.clear();
}
void CTransition::AddStep(f32 from, f32 to, int kind, f32 seconds, TRANSITION_TYPE curve) {
  STransitionStep *step = new STransitionStep;
  step->start = from;
  step->value = from;
  step->end = to;
  step->time = 0;
  step->duration = seconds;
  step->kind = kind;
  step->curve = curve;
  step->state = TRANSITION_RUNNING;
  step->function = GetTransitionFunctionFromType(curve);
  if (steps.size() == 0) current = 0;
  steps.push_back(step);
}
void CTransition::Restart() { Begin(0); }
void CTransition::Finish() {
  current = (int)steps.size() - 1;
  if (current >= 0) {
    steps[current]->value = steps[current]->end;
    steps[current]->time = steps[current]->duration + 1;
    steps[current]->state = TRANSITION_STOPPED;
    value = steps[current]->value;
    time = steps[current]->time;
  }
}
void CTransition::Update(f32 seconds) {
  if (delay > 0) {
    delay -= seconds;
    if (delay < 0) seconds = -delay;
    else return;
  }
  if (!HasStep()) return;
  STransitionStep *step = steps[current];
  step->time += seconds;
  while (step->time >= step->duration) {
    f32 rest = step->time - step->duration;
    if (step == steps.back()) {
      if (!loop) {
        if (finished) SetState(TRANSITION_DONE);
        else finished = true;
        step->time = step->duration;
        step->value = step->end;
        value = step->value;
        return;
      }
      current = 0;
      step = steps[current];
      Begin(0);
    } else {
      ++current;
      step = steps[current];
      Begin(current);
    }
    step->time = rest;
  }
  finished = false;
  step->value = step->function(step->time, step->start, step->end - step->start, step->duration);
  value = step->value;
  time = step->time;
  if (target) *target = value;
}
