// CCard: an entry of a deck with two sides. It can turn around, bounce, grow and shrink.
// MATCH 0x4cedc8 _GLOBAL__sub_I_Card.cpp
// MATCH 0x4cf30c _ZN5CCardC2EP23CBasePositionableObjectP19CGameSystemPointers
// MATCH 0x4cf630 _ZN5CCardD2Ev
// MATCH 0x4cf6dc _ZN5CCardD0Ev
// MATCH 0x4cf6f4 _ZN5CCard6IsBusyEv
// MATCH 0x4cf730 _ZN5CCard11IsAnimatingEv
// MATCH 0x4cf980 _ZNK5CCard10IsDeckSeenEv
// MATCH 0x4cf9a0 _ZN5CCard16OnDeleteChildrenEv
// MATCH 0x4cf9a8 _ZN5CCard8DrawCardEv
// MATCH 0x4cf9e8 _ZN5CCard6UpdateERKf
// MATCH 0x4d02fc _ZN5CCard4HideEbb
// MATCH 0x4d03d8 _ZN5CCard4ShowEbb
// MATCH 0x4d04e0 _ZN5CCard4GrowEv
// MATCH 0x4d0570 _ZN5CCard6ShrinkEv
// MATCH 0x4d0600 _ZN5CCard14DisableButtonsEb
// MATCH 0x4d0604 _ZN5CCard12OnTransitionEi
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include <cmath>
#include "card.h"
#include "screen.h"
#include "systems.h"

CCard::CCard(CBasePositionableObject *b, CGameSystemPointers *s)
    : background(b), systems(s), bouncesIn(true), bouncesOut(true), wantsToGrow(false), wantsToShrink(false), isBig(true),
      isSmall(false), scaleBefore(1), scalesByPlace(true) {
  background->SetParent(this);
  bounce = systems->transitions->Create(0, true);
  systems->transitions->AddStep(bounce, 1.0f, 1.2f, 1, 0.1f, TRANSITION_QUAD_IN);
  systems->transitions->AddStep(bounce, 1.2f, 1.0f, 1, 0.1f, TRANSITION_QUAD_OUT);
  systems->transitions->Pause(bounce);
  turnIn = systems->transitions->Create(0, true);
  systems->transitions->AddStep(turnIn, 0, 0, 1, 0.1f, TRANSITION_QUAD_OUT);
  systems->transitions->AddStep(turnIn, 0, 1, 1, 0.1f, TRANSITION_QUAD_OUT);
  systems->transitions->Pause(turnIn);
  turnOut = systems->transitions->Create(0, true);
  systems->transitions->AddStep(turnOut, 1, 0, 1, 0.1f, TRANSITION_QUAD_IN);
  systems->transitions->Pause(turnOut);
  slowOut = systems->transitions->Create(0, true);
  systems->transitions->AddStep(slowOut, 1, 0, 1, 0.3f, TRANSITION_QUAD_IN);
  systems->transitions->Pause(slowOut);
  wait = systems->transitions->Create(0, true);
  systems->transitions->AddStep(wait, 1, 0, 1, 0.3f, TRANSITION_QUAD_IN);
  systems->transitions->Pause(wait);
  grow = systems->transitions->Create(0, true);
  systems->transitions->AddStep(grow, 0, 1, 1, 0.15f, TRANSITION_LINEAR);
  systems->transitions->Pause(grow);
  shrink = systems->transitions->Create(0, true);
  systems->transitions->AddStep(shrink, 1, 0, 1, 0.15f, TRANSITION_LINEAR);
  systems->transitions->Pause(shrink);
}

CCard::~CCard() {
  systems->transitions->DeleteTransition(bounce);
  systems->transitions->DeleteTransition(turnIn);
  systems->transitions->DeleteTransition(turnOut);
  systems->transitions->DeleteTransition(slowOut);
  systems->transitions->DeleteTransition(wait);
  systems->transitions->DeleteTransition(grow);
  systems->transitions->DeleteTransition(shrink);
}

bool CCard::IsBusy() {
  if (IsAnimating()) return true;
  if (scroller) return static_cast<CDeck *>(scroller)->IsBusy();
  return false;
}

bool CCard::IsAnimating() {
  return !systems->transitions->IsPaused(turnIn) || !systems->transitions->IsPaused(wait) ||
         !systems->transitions->IsPaused(turnOut) || !systems->transitions->IsPaused(slowOut) ||
         !systems->transitions->IsPaused(grow) || !systems->transitions->IsPaused(shrink);
}

bool CCard::IsDeckSeen() const {
  if (scroller) return scroller->visible;
  return false;
}

void CCard::OnDeleteChildren() { background = 0; }

void CCard::DrawCard() {
  UpdateMatrix(false);
  if (visible) background->Draw(true);
}

void CCard::Update(const float &dt) {
  float base = isSmall ? 0.75f : 1.0f;
  if (scalesByPlace && isShown) {
    float way = std::abs(scroller->GetTotalPosition().x - GetTotalPosition().x) / CScreen::Instance()->width;
    float s = (1.0f - Clamp(way, 0, 1)) * 0.2f + (base - 0.2f);
    SetScale(s, s);
  }
  if (systems->transitions->IsRunning(turnIn)) {
    base *= systems->transitions->GetValue(turnIn);
    SetScaleX(base);
  } else if (systems->transitions->IsRunning(turnOut)) {
    base *= systems->transitions->GetValue(turnOut);
    SetScaleX(base);
  }
  if (systems->transitions->IsRunning(bounce)) {
    SetScale(base * systems->transitions->GetValue(bounce), systems->transitions->GetValue(bounce));
  }
  if (systems->transitions->IsRunning(grow)) {
    float s = Lerp(scaleBefore, 1.0f, systems->transitions->GetValue(grow));
    if (s < scale.x) s = scale.x;
    SetScale(s, s);
  }
  if (systems->transitions->IsRunning(shrink)) {
    float s = Lerp(0.75f, scaleBefore, systems->transitions->GetValue(shrink));
    if (s > scale.x) s = scale.x;
    SetScale(s, s);
  }
  if (systems->transitions->IsDone(turnIn)) {
    systems->transitions->Restart(turnIn);
    systems->transitions->Pause(turnIn);
    OnTransition(turnIn);
  }
  if (systems->transitions->IsDone(turnOut)) {
    systems->transitions->Restart(turnOut);
    systems->transitions->Pause(turnOut);
    OnTransition(turnOut);
    visible = false;
  }
  if (systems->transitions->IsDone(slowOut)) {
    systems->transitions->Restart(slowOut);
    systems->transitions->Pause(slowOut);
    OnTransition(slowOut);
    Hide(false, bouncesOut);
  }
  if (systems->transitions->IsDone(wait)) {
    systems->transitions->Restart(wait);
    systems->transitions->Pause(wait);
    OnTransition(wait);
    Show(false, bouncesIn);
  }
  if (systems->transitions->IsDone(bounce)) {
    systems->transitions->Restart(bounce);
    systems->transitions->Pause(bounce);
  }
  if (systems->transitions->IsDone(grow)) {
    systems->transitions->Restart(grow);
    systems->transitions->Pause(grow);
    isBig = true;
  }
  if (systems->transitions->IsDone(shrink)) {
    systems->transitions->Restart(shrink);
    systems->transitions->Pause(shrink);
    isSmall = true;
  }
  if (wantsToGrow) {
    if (!isBig) {
      if (systems->transitions->IsRunning(shrink)) {
        systems->transitions->Restart(shrink);
        systems->transitions->Pause(shrink);
        wantsToShrink = false;
      }
      if (!IsAnimating()) {
        systems->transitions->Resume(grow);
        isBig = false;
        isSmall = false;
        scaleBefore = scale.x;
        wantsToGrow = false;
      }
    } else {
      wantsToGrow = false;
    }
  }
  if (wantsToShrink) {
    if (!isSmall) {
      if (systems->transitions->IsRunning(grow)) {
        systems->transitions->Restart(grow);
        systems->transitions->Pause(grow);
        wantsToGrow = false;
      }
      if (!IsAnimating()) {
        systems->transitions->Resume(shrink);
        isBig = false;
        isSmall = false;
        scaleBefore = scale.x;
        wantsToShrink = false;
      }
    } else {
      wantsToShrink = false;
    }
  }
  background->Update(dt);
}

void CCard::Hide(bool slowly, bool bounces) {
  DisableButtons(true);
  systems->transitions->Resume(slowly ? slowOut : turnOut);
  systems->transitions->Get(slowly ? slowOut : turnOut)->Update(0);
  bouncesOut = bounces;
  if (bounces && !slowly) {
    systems->transitions->Resume(bounce);
    systems->transitions->Get(bounce)->Update(0);
  }
}

void CCard::Show(bool delayed, bool bounces) {
  DisableButtons(false);
  SetScaleX(0);
  if (delayed) {
    systems->transitions->Resume(wait);
    return;
  }
  visible = true;
  bouncesIn = bounces;
  if (bounces) {
    systems->transitions->Resume(bounce);
    systems->transitions->Get(bounce)->Update(0);
  }
  systems->transitions->Resume(turnIn);
  systems->transitions->Get(turnIn)->Update(0);
}

void CCard::Grow() {
  if (isBig) return;
  wantsToGrow = true;
  if (systems->transitions->IsRunning(shrink)) return;
  wantsToShrink = false;
}

void CCard::Shrink() {
  if (isSmall) return;
  wantsToShrink = true;
  if (systems->transitions->IsRunning(grow)) return;
  wantsToGrow = false;
}

void CCard::DisableButtons(bool on) {}

void CCard::OnTransition(TRANS_ID id) {}
