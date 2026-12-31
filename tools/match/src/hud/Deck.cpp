// CDeck: cards side by side. The arrows, the shoulder keys and the wheel go to the next one, and the whole deck can drop
// in from the top of the screen or spread from one pile.
// MATCH 0x4e2d78 _GLOBAL__sub_I_Deck.cpp
// MATCH 0x4e32c4 _ZN5CDeckC2EP14CScreenSystems4Vec2S2_
// MATCH 0x4e35e8 _ZN5CDeckD2Ev
// MATCH 0x4e366c _ZN5CDeckD0Ev
// MATCH 0x4e3684 _ZN5CDeck6IsBusyEv
// MATCH 0x4e3834 _ZN5CDeck11UpdateInputERKf
// MATCH 0x4e3840 _ZN5CDeck11UpdateInputERKfP6CInput
// MATCH 0x4e3b74 _ZN5CDeck6MoveToE4Vec2
// MATCH 0x4e3b88 _ZN5CDeck8RaiseOutEv
// MATCH 0x4e3bdc _ZN5CDeck6GatherEv
// MATCH 0x4e3c30 _ZN5CDeck12WaitThenDropEv
// MATCH 0x4e3c84 _ZN5CDeck14WaitThenSpreadEv
// MATCH 0x4e3cd8 _ZN5CDeck12MoveToTargetERKf
// MATCH 0x4e3e0c _ZN5CDeck6UpdateERKf
// MATCH 0x4e4030 _ZN5CDeck4DrawEb
// MATCH 0x4e4668 _ZN5CDeck14DisableButtonsEb
// MATCH 0x4e46d0 _ZN5CDeck5ResetEv
// MATCH 0x4e47a8 _ZN5CDeck11UpdateCardsEv
// MATCH 0x4e4808 _ZN5CDeck8SetScaleEfb
// MATCH 0x4e4838 _ZN5CDeck4GoToEi
// MATCH 0x4e4850 _ZN5CDeck9AddArrowsEP15IButtonDelegate
// MATCH 0x4e4c84 _ZN5CDeck7RefreshEv
// MATCH 0x4e4db8 _ZN5CDeck15SetCountsClicksEb
// NEAR  0x4e3a60 _ZN5CDeck8OnButtonEP11CBaseButtonRK12SButtonEvent
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "card.h"
#include "screen.h"
#include "systems.h"

static inline Vec2 RoundToInteger(const Vec2 &v) { return Vec2(RoundToInteger(v.x), RoundToInteger(v.y)); }

CDeck::CDeck(CScreenSystems *systems, Vec2 at, Vec2 size)
    : CDynamicScroller(systems, at, size), animates(true), isMoving(false), target(0), before(0), step(1), countsClicks(false),
      previous(0), next(0) {
  scalesCards = false;
  clicked.unknown8 = 0;
  clickedBefore.unknown8 = 0;
  now.unknown8 = 0;
  cardWidth = 200;
  snaps = true;
  SetDirection(Vec2(cardWidth, 0));
  static const float kMargin = 0.5f, kNone = 0;
  SetLimit(LIMIT_ITEMS, Vec2(kMargin, kNone));
  wheelPicksItem = true;
  canFling = true;
  home = Vec2(GetX(), GetY());
  dropWait = transitions->Create(0, true);
  transitions->AddStep(dropWait, 0, 0, 1, 0.2f, TRANSITION_QUAD_IN);
  transitions->Pause(dropWait);
  dropIn = transitions->Create(0, true);
  transitions->AddStep(dropIn, 1, 0, 1, 0.2f, TRANSITION_QUAD_IN);
  transitions->Restart(dropIn);
  transitions->Pause(dropIn);
  raiseOut = transitions->Create(0, true);
  transitions->AddStep(raiseOut, 0, 1, 1, 0.2f, TRANSITION_QUAD_OUT);
  transitions->Pause(raiseOut);
  spreadWait = transitions->Create(0, true);
  transitions->AddStep(spreadWait, 0, 0, 1, 0.2f, TRANSITION_QUAD_IN);
  transitions->Pause(spreadWait);
  spread = transitions->Create(0, true);
  transitions->AddStep(spread, 0, 1, 1, 0.2f, TRANSITION_QUAD_IN);
  transitions->Pause(spread);
  close = transitions->Create(0, true);
  transitions->AddStep(close, 1, 0, 1, 0.2f, TRANSITION_QUAD_OUT);
  transitions->Pause(close);
}

CDeck::~CDeck() {
  transitions->DeleteTransition(dropWait);
  transitions->DeleteTransition(dropIn);
  transitions->DeleteTransition(raiseOut);
  transitions->DeleteTransition(spreadWait);
  transitions->DeleteTransition(spread);
  transitions->DeleteTransition(close);
}

bool CDeck::IsBusy() {
  return isMoving || transitions->IsRunning(dropIn) || transitions->IsRunning(raiseOut) || transitions->IsRunning(spread) ||
         transitions->IsRunning(close);
}

void CDeck::UpdateInput(const float &dt) { UpdateInput(dt, systems->input); }

void CDeck::UpdateInput(const float &dt, CInput *input) {
  if (input->IsTouch(0, 8)) SetCanScroll(true);
  CDynamicScroller::UpdateInput(dt);
  if (input->IsTouch(0, 1) && !IsDragged() && animating) {
    StopAnimation();
    input->TouchCancel(0, 0, 0);
  }
  if (IsDragged()) {
    isMoving = false;
  } else {
    before = middle;
  }
  if (previous) previous->UpdateTouches(dt);
  if (next) next->UpdateTouches(dt);
  now = (const SNoTime &)dt;
  SButtonEvent event;
  if (previous && input->IsSpecialKey(261, 8)) {
    event.type = SButtonEvent::MOVED;
    OnButton(previous, event);
  } else if (previous && input->IsSpecialKey(261, 4)) {
    event.type = SButtonEvent::RELEASED;
    OnButton(previous, event);
  }
  if (next && input->IsSpecialKey(262, 8)) {
    event.type = SButtonEvent::MOVED;
    OnButton(next, event);
  } else if (next && input->IsSpecialKey(262, 4)) {
    event.type = SButtonEvent::RELEASED;
    OnButton(next, event);
  }
  if (input->IsSpecialKey(265, 8) || input->IsSpecialKey(267, 8)) {
    if (!isMoving) {
      for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnTap(this, before);
    }
  }
}

void CDeck::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (countsClicks && event.type == SButtonEvent::RELEASED) {
    step = 0;
    return;
  }
  if (button && visible && (button == previous || button == next)) {
    if (clicked.unknown8 + 0.15f <= now.unknown8) {
      if (countsClicks && (clickedBefore.unknown8 + 1.0 <= now.unknown8 || step == 0)) {
        step = step < 3 ? step + 1 : 3;
        clickedBefore = now;
      }
      clicked = now;
      int to = (isMoving ? target : before) + (button == previous ? -step : step);
      if (to < 0) to = 0;
      if (to >= (int)items.size()) to = items.size() - 1;
      GoTo(to);
    }
  }
}

void CDeck::MoveTo(Vec2 to) {
  home = to;
  CDynamicScroller::MoveTo(to);
}

void CDeck::RaiseOut() {
  transitions->Resume(raiseOut);
  transitions->Get(raiseOut)->Update(0);
}

void CDeck::Gather() {
  transitions->Resume(close);
  transitions->Get(close)->Update(0);
}

void CDeck::WaitThenDrop() {
  transitions->Resume(dropWait);
  transitions->Get(dropWait)->Update(0);
}

void CDeck::WaitThenSpread() {
  transitions->Resume(spreadWait);
  transitions->Get(spreadWait)->Update(0);
}

void CDeck::MoveToTarget(const float &dt) {
  if (!animates) return;
  float at = offset;
  float away = GetItem(target)->GetOffset();
  ScrollTo(at + (float)Clamp((double)(away * -5 * dt), (double)-Abs(away), (double)Abs(away)));
  snaps = false;
  CDynamicScroller::Update(dt, false);
  int count = items.size();
  for (int i = 0; i < count; i++) {
    if (items[i]) items[i]->Update(dt);
  }
  snaps = true;
  if (middle == target) isMoving = false;
}

void CDeck::Update(const float &dt) {
  if (isMoving) {
    MoveToTarget(dt);
  } else {
    CDynamicScroller::Update(dt, false);
  }
  if (scalesCards) {
    static_cast<CCard *>(GetItem(middle))->Grow();
    for (int i = 0; i < (int)items.size(); i++) {
      if (i != middle) static_cast<CCard *>(GetItem(i))->Shrink();
    }
  }
  bool hasMouse = systems->input->HasMouse();
  if (hasMouse) {
    CSpriteButton *p = previous;
    int last = items.size() - 1;
    if (p) {
      previous->visible = hasMouse;
      if (!(previous->flags.disabled | middle)) {
        previous->SetDisabled(true);
        previous->SetAlpha((unsigned char)125, 4);
      } else if (previous->IsDisabled() && middle != 0) {
        previous->SetDisabled(false);
        previous->SetAlpha((unsigned char)255, 4);
      }
    }
    if (next) {
      next->visible = hasMouse;
      if (!next->IsDisabled() && middle == last) {
        next->SetDisabled(true);
        next->SetAlpha((unsigned char)125, 4);
      } else if (next->IsDisabled() && middle != last) {
        next->SetDisabled(false);
        next->SetAlpha((unsigned char)255, 4);
      }
    }
  } else {
    if (previous) {
      previous->visible = hasMouse;
      if (!previous->IsDisabled()) {
        previous->SetDisabled(true);
        previous->SetAlpha((unsigned char)125, 4);
      }
    }
    if (next) {
      next->visible = hasMouse;
      if (!next->IsDisabled()) {
        next->SetDisabled(true);
        next->SetAlpha((unsigned char)125, 4);
      }
    }
  }
}

void CDeck::Draw(bool withChildren) {
  if (transitions->IsRunning(dropIn)) {
    SetY(home.y + (float)CScreen::Instance()->height * transitions->GetValue(dropIn));
  } else if (transitions->IsRunning(raiseOut)) {
    SetY(home.y + (float)CScreen::Instance()->height * transitions->GetValue(raiseOut));
  } else if (transitions->IsRunning(spread)) {
    SetDirection(Vec2(cardWidth * transitions->GetValue(spread), 0));
    Place();
  } else if (transitions->IsRunning(close)) {
    SetDirection(Vec2(cardWidth * transitions->GetValue(close), 0));
    Place();
  }
  UpdateMatrix(false);
  if (transitions->IsDone(raiseOut)) {
    visible = false;
    transitions->Restart(raiseOut);
    transitions->Pause(raiseOut);
  } else if (visible) {
    for (std::vector<CBaseScrollerItem *>::iterator i = items.begin(); i != items.end(); ++i) (*i)->Draw(withChildren);
  }
  if (transitions->IsDone(spreadWait)) {
    visible = true;
    transitions->Restart(spreadWait);
    transitions->Pause(spreadWait);
    transitions->Resume(spread);
    transitions->Get(spread)->Update(0);
  }
  if (transitions->IsDone(dropWait)) {
    transitions->Restart(dropWait);
    transitions->Pause(dropWait);
    transitions->Resume(dropIn);
    transitions->Get(dropIn)->Update(0);
    visible = true;
  }
  if (transitions->IsDone(dropIn)) {
    transitions->Restart(dropIn);
    transitions->Pause(dropIn);
    GetItem(before)->SetParent(this);
    GetItem(before)->SetY(0);
  }
  if (transitions->IsDone(spread)) {
    transitions->Restart(spread);
    transitions->Pause(spread);
    GetItem(before)->SetParent(this);
    GetItem(before)->MoveTo(Vec2(0, 0));
  }
  if (transitions->IsDone(close)) {
    visible = false;
    transitions->Restart(close);
    transitions->Pause(close);
  }
  if (previous) previous->Draw(true);
  if (next) next->Draw(true);
}

void CDeck::DisableButtons(bool on) {
  for (int i = 0; i < (int)items.size(); i++) static_cast<CCard *>(GetItem(i))->DisableButtons(on);
}

void CDeck::Reset() {
  for (int i = 0; i < (int)items.size(); i++) {
    GetItem(i)->SetParent(this);
    GetItem(i)->MoveTo(Vec2(0, 0));
    GetItem(i)->visible = true;
    bool isSmall = static_cast<CCard *>(GetItem(i))->isSmall;
    GetItem(i)->SetScaleX(isSmall ? 0.75f : 1.0f);
  }
}

void CDeck::UpdateCards() {
  for (int i = 0; i < (int)items.size(); i++) static_cast<CCard *>(GetItem(i))->vf49();
}

void CDeck::SetScale(float s, bool canMirror) {
  CDynamicScroller::SetScale(s, canMirror);
  if (s < 0.5f) visible = false;
}

void CDeck::GoTo(int item) {
  if (animates) {
    target = item;
    isMoving = true;
  }
}

void CDeck::AddArrows(IButtonDelegate *delegate) {
  previous = new CSpriteButton(systems->input, "PrevCard", Vec2(0, 0),
                              systems->textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  previous->SetParent(this);
  previous->scalesPressed = true;
  previous->scalesHovered = true;
  previous->MoveTo(RoundToInteger(Vec2(-(int)CScreen::Instance()->unknown44[0] * 0.5 + 50.0, 0)));
  previous->AddDelegate(SButtonDelegate(15, SButtonEvent::MOVED, delegate));
  previous->AddDelegate(SButtonDelegate(15, SButtonEvent::RELEASED, delegate));
  next = new CSpriteButton(systems->input, "NextCard", Vec2(0, 0),
                              systems->textures->GetSpriteInfoPtr("newshared", "newshared_blue_arrow"), false);
  next->SetParent(this);
  next->scalesPressed = true;
  next->scalesHovered = true;
  next->MoveTo(RoundToInteger(Vec2((int)CScreen::Instance()->unknown44[0] * 0.5 - 50.0, 0)));
  next->AddDelegate(SButtonDelegate(15, SButtonEvent::MOVED, delegate));
  next->AddDelegate(SButtonDelegate(15, SButtonEvent::RELEASED, delegate));
  next->SetScaleX(-1);
}

void CDeck::Refresh() {
  if (previous) previous->MoveTo(RoundToInteger(Vec2(-(int)CScreen::Instance()->unknown44[0] * 0.5 + 50.0, 0)));
  if (next) next->MoveTo(RoundToInteger(Vec2((int)CScreen::Instance()->unknown44[0] * 0.5 - 50.0, 0)));
  Place();
  SetWidth((int)CScreen::Instance()->unknown44[0]);
}

void CDeck::SetCountsClicks(bool on) {
  countsClicks = on;
  step = !on;
}
