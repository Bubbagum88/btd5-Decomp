// CPoppingObject: grows from nothing and shrinks again.
// MATCH 0x50bcd0 _GLOBAL__sub_I_PoppingObject.cpp
// MATCH 0x50c21c _ZN14CPoppingObjectC2EP19CGameSystemPointers8PopState15TRANSITION_TYPES3_f
// MATCH 0x50c30c _ZL10ApplyScaleP14CPoppingObjectf
// MATCH 0x50c31c _ZN14CPoppingObjectD2Ev
// MATCH 0x50c368 _ZN14CPoppingObjectD0Ev
// MATCH 0x50c3bc _ZN14CPoppingObject6UpdateERKf
// MATCH 0x50c4f8 _ZN14CPoppingObject4ShowEv
// MATCH 0x50c5cc _ZN14CPoppingObject7AddStepEfff15TRANSITION_TYPE
// MATCH 0x50c5e4 _ZN14CPoppingObject4HideEv
// MATCH 0x50c6b8 _ZN14CPoppingObject8SetStateE8PopState
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/easing_names.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "popping.h"

static void ApplyScale(CPoppingObject *p, float value) { p->SetScale(Vec2(value, value)); }

CPoppingObject::CPoppingObject(CGameSystemPointers *s, PopState state, TRANSITION_TYPE in, TRANSITION_TYPE out, float seconds)
    : systems(s), transitions(s->transitions), transition(-1), state(state), seconds(seconds), delay(0), in(in), out(out),
      apply(ApplyScale) {
  transition = transitions->Create(0, true);
  transitions->AddStep(transition, 0, 1, 1, seconds, in);
  transitions->Restart(transition);
  transitions->Pause(transition);
  SetState(state);
  enabled = true;
}
CPoppingObject::~CPoppingObject() {
  DeleteChildren();
  transitions->DeleteTransition(transition);
}
void CPoppingObject::Update(const float &) {
  if (!enabled) return;
  if (transitions->IsRunning(transition)) {
    if (state == POP_SHOWING || state == POP_HIDING) {
      float now = transitions->GetValue(transition);
      apply(this, now);
    }
  }
  if (transitions->IsOver(transition)) {
    if (state == POP_SHOWING || state == POP_HIDING) {
      transitions->Pause(transition);
      if (state == POP_SHOWING) SetState(POP_SHOWN);
      else SetState(POP_HIDDEN);
    }
  }
}
void CPoppingObject::Show() {
  if (state == POP_SHOWING || state == POP_SHOWN) return;
  float now = transitions->GetValue(transition);
  transitions->Set(transition, now, 1, seconds, in, 0, true);
  if (transitions->IsPaused(transition)) transitions->Resume(transition);
  transitions->SetDelay(transition, delay, 1);
  state = POP_SHOWING;
}
void CPoppingObject::AddStep(float from, float to, float seconds, TRANSITION_TYPE curve) {
  transitions->AddStep(transition, from, to, 1, seconds, curve);
}
void CPoppingObject::Hide() {
  if (state == POP_HIDDEN || state == POP_HIDING) return;
  float now = transitions->GetValue(transition);
  transitions->Set(transition, now, 0, seconds, out, 0, true);
  if (transitions->IsPaused(transition)) transitions->Resume(transition);
  transitions->SetDelay(transition, delay, 1);
  state = POP_HIDING;
}
void CPoppingObject::SetState(PopState s) {
  state = s;
  switch (s) {
    case POP_HIDDEN:
      transitions->Pause(transition);
      apply(this, 0);
      break;
    case POP_SHOWING:
      apply(this, 0);
      state = POP_HIDDEN;
      Show();
      break;
    case POP_SHOWN:
      apply(this, 1);
      break;
    case POP_HIDING:
      SetState(POP_SHOWN);
      Hide();
      break;
  }
}
