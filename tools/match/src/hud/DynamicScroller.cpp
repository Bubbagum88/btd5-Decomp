// A list that the player scrolls.
// NEAR 0x7977a0 _ZN16CDynamicScroller11IsItemShownEi
// NEAR 0x798840 _ZN16CDynamicScroller6UpdateERKfb
// MATCH 0x796034 _GLOBAL__sub_I_DynamicScroller.cpp
// MATCH 0x796580 _ZN16CDynamicScrollerC2EP14CScreenSystems4Vec2S2_
// MATCH 0x79679c _ZNSt6__ndk16vectorIPN16CDynamicScroller4STapENS_9allocatorIS3_EEED2Ev
// MATCH 0x7967b4 _ZN11CLocalTimerD2Ev
// MATCH 0x7967b8 _ZNSt6__ndk16vectorIP17CBaseScrollerItemNS_9allocatorIS2_EEED2Ev
// MATCH 0x7967d0 _ZNSt6__ndk16vectorIP24CDynamicScrollerDelegateNS_9allocatorIS2_EEED2Ev
// MATCH 0x7967e8 _ZN16CDynamicScrollerD2Ev
// MATCH 0x79692c _ZN16CDynamicScroller9ClearTapsEv
// MATCH 0x79698c _ZN16CDynamicScrollerD0Ev
// MATCH 0x7969a4 _ZN16CDynamicScroller16OnDeleteChildrenEv
// MATCH 0x7969d0 _ZN16CDynamicScroller11AddDelegateEP24CDynamicScrollerDelegate
// MATCH 0x796b38 _ZN16CDynamicScroller3AddEP17CBaseScrollerItem
// MATCH 0x796c94 _ZN16CDynamicScroller6InsertEP17CBaseScrollerItemj
// MATCH 0x796e74 _ZNSt6__ndk16vectorIP17CBaseScrollerItemNS_9allocatorIS2_EEE6insertENS_11__wrap_iterIPKS2_EERS7_
// MATCH 0x7971e0 _ZN16CDynamicScroller6RemoveEP17CBaseScrollerItem
// MATCH 0x7972b0 _ZN16CDynamicScroller6DeleteEi
// MATCH 0x79737c _ZN16CDynamicScroller6DeleteEP17CBaseScrollerItem
// MATCH 0x797470 _ZN16CDynamicScroller14DeleteChildrenEv
// MATCH 0x797498 _ZN16CDynamicScroller8ContainsE4Vec2
// MATCH 0x797504 _ZN16CDynamicScroller8FindItemE4Vec2
// MATCH 0x797658 _ZN16CDynamicScroller5PlaceEv
// MATCH 0x797818 _ZN16CDynamicScroller8SetLimitENS_6ELimitE4Vec2
// MATCH 0x797910 _ZN16CDynamicScroller8SetOrderEP14IScrollerOrder
// MATCH 0x797944 _ZN16CDynamicScroller8ScrollToEf
// MATCH 0x797a90 _ZN16CDynamicScroller10SetEnabledEb
// MATCH 0x797a98 _ZN16CDynamicScroller12SetCanScrollEb
// MATCH 0x797aa0 _ZN16CDynamicScroller11UpdateInputERKf
// MATCH 0x798700 _ZNK4Vec210NormalisedEv
// MATCH 0x798744 _ZN16CDynamicScroller10HandleKeysEv
// MATCH 0x798830 _ZN16CDynamicScroller13StopAnimationEv
// MATCH 0x798838 _ZN16CDynamicScroller6UpdateERKf
// NEAR  0x798840 _ZN16CDynamicScroller6UpdateERKfb
// MATCH 0x798d40 _ZN16CDynamicScroller4DrawEb
// MATCH 0x798e40 _ZN11CLocalTimerD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <algorithm>
#include <math.h>
#include <time.h>
#include "dynamic_scroller.h"
#include "geometry.h"
#include "input.h"

float AngleBetween(Vec3 a, Vec3 b);                // 0x879f50, degrees

// What Update gets when no time passes.
struct SNoTime {
  SNoTime() : seconds(0), unknown8(0), unknown10(false), now(time(0)), unknown20(0), unknown28(0) {}
  float seconds;
  double unknown8;
  bool unknown10;
  time_t now;
  double unknown20, unknown28;
};

CDynamicScroller::CDynamicScroller(CScreenSystems *s, Vec2 at, Vec2 size)
    : systems(s), input(s->input), transitions(s->transitions), limit(ENDLESS), order(0), enabled(true), canScroll(true),
      spacing(0), dragDistance(10), pixels(0), offset(0), touched(false), dragging(false), snaps(false),
      canDragOut(false), draggedOut(false), canDrag(true), dragOutAngle(45), drag(), canFling(false), animating(false), speed(0),
      speedScale(1.5f), flingSpeed(200), middle(-1), middleBefore(-1), doubleTaps(false), doubleTapTime(0.2f), tapped(-1),
      touchedItem(-1), lastMove(0), holds(false), holdForce(4), holdTime(0.1f), wheelStep(100), wheelPicksItem(false) {
  MoveTo(at);
  SetSize(size);
  sinceTap.StartIn(-1e37f);
  animation = transitions->Create(0, true);
}

CDynamicScroller::~CDynamicScroller() {
  ClearTaps();
  for (size_t i = 0; i < items.size(); i++) {
    if (items[i]) {
      delete items[i];
      items[i] = 0;
    }
  }
  items.clear();
  if (order) {
    delete order;
    order = 0;
  }
  transitions->DeleteTransition(animation);
}

void CDynamicScroller::ClearTaps() {
  for (size_t i = 0; i < taps.size(); i++) {
    if (taps[i]) {
      delete taps[i];
      taps[i] = 0;
    }
  }
  taps.clear();
}

void CDynamicScroller::OnDeleteChildren() {
  for (size_t i = 0; i < items.size(); i++) items[i] = 0;
}

void CDynamicScroller::AddDelegate(CDynamicScrollerDelegate *d) {
  if (Find(delegates, d) == -1) delegates.push_back(d);
}

CBaseScrollerItem *CDynamicScroller::Add(CBaseScrollerItem *item) {
  item->SetParent(this);
  item->scroller = this;
  items.push_back(item);
  Number();
  Place();
  return item;
}

CBaseScrollerItem *CDynamicScroller::Insert(CBaseScrollerItem *item, unsigned at) {
  size_t index = at, last = items.size() - 1;
  item->SetParent(this);
  item->scroller = this;
  if (index > last) {
    items.push_back(item);
    Number();
  } else {
    items.insert(items.begin() + index, item);
    Number();
  }
  Place();
  return item;
}

CBaseScrollerItem *CDynamicScroller::GetItem(int i) const {
  if (items.size() == 0) return 0;
  int n = items.size();
  while (i < 0) i += n;
  while (i >= items.size()) i -= n;
  return items[i];
}

void CDynamicScroller::Remove(CBaseScrollerItem *item) {
  int i = Find(items, item);
  if (i != -1) items.erase(items.begin() + i);
  Number();
  Place();
}

void CDynamicScroller::Delete(int i) {
  size_t n = items.size();
  if (i < 0 || n == 0 || i >= n) return;
  if (items[i]) {
    delete items[i];
    items[i] = 0;
  }
  items.erase(items.begin() + i);
  Number();
  Place();
}

void CDynamicScroller::Delete(CBaseScrollerItem *item) {
  int i = Find(items, item);
  if (i != -1) {
    if (items[i]) {
      delete items[i];
      items[i] = 0;
    }
    items.erase(items.begin() + i);
  }
  Number();
  Place();
}

void CDynamicScroller::DeleteChildren() {
  CBasePositionableObject::DeleteChildren();
  items.clear();
  Place();
}

bool CDynamicScroller::Contains(Vec2 at) {
  Vec3 p = GetTotalPosition();
  return IsInRect(Vec2(at.x - p.x, at.y - p.y), Vec2(0, 0), size * 0.5f, 1.0f);
}

int CDynamicScroller::FindItem(Vec2 at) {
  int found = -1;
  if (Contains(at)) {
    float best = 1e37f;
    float most = spacing;
    size_t n = items.size();
    for (unsigned i = 0; i < n; i++) {
      if (!IsItemShown(i)) continue;
      float o = offset + i;
      Vec3 p = GetTotalPosition();
      Vec2 by = Vec2(p.x, p.y) + direction * o - at;
      float distance = by.Length();
      if (distance < best && distance < most) {
        best = distance;
        found = i;
      }
    }
  }
  return found;
}

void CDynamicScroller::Place() {
  if (items.size() == 0) return;
  float best = 1e37f;
  int found = middle;
  size_t n = items.size();
  for (unsigned i = 0; i < n; i++) {
    CBaseScrollerItem *item = items[i];
    item->isShown = IsItemShown(i);
    float o = offset + i;
    item->MoveTo(direction * o);
    float pixels = o * spacing;
    item->offset = o;
    item->pixels = pixels;
    float distance = fabsf(o);
    if (distance < best) {
      best = distance;
      found = i;
    }
  }
  if (found != middle) {
    middleBefore = middle;
    middle = found;
    for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnMiddle(this, middle);
  }
}

bool CDynamicScroller::IsItemShown(int item) {
  float o = offset + item;
  Vec2 at = direction * o;
  Vec2 half = direction * 0.5f;
  float left = at.x - half.x, right = at.x + half.x, top = at.y - half.y, bottom = at.y + half.y;
  float w = halfSize.x, h = halfSize.y;
  return !(left > w || right < -w || top > h || bottom < -h);
}

void CDynamicScroller::SetLimit(ELimit l, Vec2 m) {
  limit = l;
  margin = m;
  SetOffset(GetLimited(false));
}

void CDynamicScroller::SetOrder(IScrollerOrder *o) {
  if (order) delete order;
  order = o;
}

void CDynamicScroller::ScrollTo(float to) {
  SetOffset(to);
  SetOffset(GetLimited(false));
  Place();
  for (unsigned i = 0; i < items.size(); i++) {
    CBaseScrollerItem *item = items[i];
    SNoTime t;
    item->Update(t.seconds);
  }
}

void CDynamicScroller::SetEnabled(bool on) { enabled = on; }

void CDynamicScroller::SetCanScroll(bool on) { canScroll = on; }

void CDynamicScroller::UpdateInput(const float &dt) {
  if (input->IsTouch(0, IS_NEW) && enabled) {
    if (Contains(input->GetTouchPosition(0, AT_START))) {
      draggedOut = false;
      touched = true;
    }
  }
  if (input->IsTouch(0, IS_DOWN)) {
    if (touched && !dragging && !draggedOut) {
      int item = FindItem(input->GetTouchPosition(0, AT_MOVE));
      for (size_t i = 0; i < delegates.size(); i++) {
        delegates[i]->OnTouch(this, item);
        if (holds && input->IsHeld(0, holdForce, holdTime)) delegates[i]->OnHold(this, item);
      }
      if ((input->GetTouchPosition(0, AT_START) - input->GetTouchPosition(0, AT_MOVE)).Length() > dragDistance && canScroll) {
        Vec2 by = input->GetTouchPosition(0, AT_MOVE) - input->GetTouchPosition(0, AT_START);
        if (canDragOut) {
          Vec2 along = direction.Normalised();
          if (Abs(AngleBetween(Vec3(by.x, by.y, 0), Vec3(along.x, along.y, 0)) - 90) < 90 - dragOutAngle) {
            draggedOut = true;
            int item = FindItem(input->GetTouchPosition(0, AT_START));
            for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnDragOut(this, item);
          }
        }
        if (!draggedOut && canDrag) {
          dragStart = input->GetTouchPosition(0, AT_MOVE);
          animating = false;
          pixelsAtStart = pixels;
          dragging = true;
        }
      }
    }
    if (dragging) {
      float angle = ToAngle(direction);
      Vec2 by = input->GetTouchPosition(0, AT_MOVE) - dragStart;
      drag.x = by.x;
      drag.y = by.y;
      drag.z = 0;
      drag.w = 0;
      Matrix m(1);
      m.SetRotation(-angle);
      drag.Transform(m);
      float moved = drag.x;
      if (lastMove != input->GetTouchTime(0, AT_MOVE)) {
        lastMove = input->GetTouchTime(0, AT_MOVE);
        speed = (moved + pixelsAtStart - pixels) * speedScale * (1 / dt);
      }
      pixels = moved + pixelsAtStart;
      offset = pixels / spacing;
      SetOffset(GetLimited(true));
      Place();
    }
  }
  if (input->IsTouch(0, IS_UP) && canDrag) {
    if (Contains(input->GetTouchPosition(0, AT_HOVER))) {
      if (input->wheel > 0) {
        if (wheelPicksItem) {
          float to = 1 - middle;
          if (!transitions->IsOver(animation)) to = transitions->GetLastStep(animation)->end + 1;
          float from = offset;
          if (transitions->IsRunning(animation)) from = transitions->GetValue(animation);
          animating = true;
          transitions->Set(animation, from, to, 0.5f, TRANSITION_QUAD_OUT, 0, true);
        } else {
          pixels += wheelStep;
          offset = pixels / spacing;
        }
      } else if (input->wheel < 0) {
        if (wheelPicksItem) {
          float to = -1 - middle;
          if (!transitions->IsOver(animation)) to = transitions->GetLastStep(animation)->end - 1;
          float from = offset;
          if (transitions->IsRunning(animation)) from = transitions->GetValue(animation);
          animating = true;
          transitions->Set(animation, from, to, 0.5f, TRANSITION_QUAD_OUT, 0, true);
        } else {
          pixels -= wheelStep;
          offset = pixels / spacing;
        }
      }
      SetOffset(GetLimited(true));
      Place();
    }
  }
  if (input->IsTouch(0, HAS_ENDED) || !enabled) {
    if (touched && !dragging && !draggedOut) {
      if ((input->GetTouchPosition(0, AT_START) - input->GetTouchPosition(0, AT_MOVE)).Length() < 20) {
        int item = FindItem(input->GetTouchPosition(0, AT_END));
        if (item != -1) {
          if (doubleTaps) {
            if (sinceTap.GetElapsed() < doubleTapTime && item == tapped) {
              ClearTaps();
              for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnDoubleTap(this, tapped);
              sinceTap.StartIn(-1e37f);
              tapped = -1;
            } else {
              tapped = item;
              taps.push_back(new STap(item, doubleTapTime));
              sinceTap.Restart();
            }
          } else {
            for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnTap(this, item);
          }
        }
      }
    } else if (dragging && canFling && fabsf(speed) > flingSpeed) {
      float v = speed / spacing;
      animating = true;
      float further = v * 0.25f;
      if (fabsf(further) < 1) further *= 1 / fabsf(further);
      transitions->Set(animation, offset + v * dt, RoundToInteger(offset + further), 1, TRANSITION_QUAD_OUT, 0, true);
    }
    touched = false;
    dragging = false;
  }
  HandleKeys();
  size_t n = items.size();
  Vec2 at = input->touches[0].state & IS_UP ? input->touches[0].positions[AT_HOVER] : Vec2(0, 0);
  int found = -1;
  for (size_t i = 0; i < n; i++) {
    CBaseScrollerItem *item = items[i];
    if (item && item->visible && item->isShown) {
      item->UpdateTouch(dt, at);
      if (item->isTouched) found = i;
    }
  }
  touchedItem = found;
}

void CDynamicScroller::HandleKeys() {
  int found = -1;
  size_t n = items.size();
  for (unsigned i = 0; i < n; i++) {
    if (!items[i]->hasKey) continue;
    if (input->IsKey(items[i]->key, IS_NEW) || input->IsKey(toupper(items[i]->key), IS_NEW)) found = i;
  }
  if (found == -1) return;
  for (size_t i = 0; i < delegates.size(); i++) delegates[i]->OnKey(this, found);
}

void CDynamicScroller::StopAnimation() { animating = false; }

void CDynamicScroller::Update(const float &dt) { Update(dt, true); }

void CDynamicScroller::Update(const float &dt, bool withItems) {
  if (!input->IsTouch(0, IS_DOWN)) {
    for (int i = 0; i < taps.size(); i++) {
      STap *tap = taps[i];
      if (!(tap->timer.GetElapsed() >= 0)) continue;
      if (enabled) {
        for (size_t j = 0; j < delegates.size(); j++) delegates[j]->OnTap(this, tap->item);
      }
      delete tap;
      taps.erase(taps.begin() + i--);
    }
  }
  if (withItems) {
    for (size_t i = 0, n = items.size(); i < n; i++) {
      if (items[i]) items[i]->Update(dt);
    }
  }
  if (dragging) return;
  if (animating) {
    if (transitions->IsRunning(animation)) {
      float v = transitions->GetValue(animation);
      SetOffset(v);
      SetOffset(GetLimited(true));
      if (offset != v) transitions->Finish(animation);
    } else {
      animating = false;
    }
    Place();
    return;
  }
  if (limit == LIMIT_EDGES) {
    float edge = halfSize.x * scale.x / spacing;
    float least = edge + (-(int)items.size() - (margin.x + margin.y)) + 1;
    float most = 0 + (margin.x + margin.y) - edge;
    if (offset > most) {
      offset = most;
    } else if (offset < least) {
      offset = least;
    }
    float to;
    if (offset > (to = most - margin.y) || offset < (to = least + margin.y)) {
      offset += (to - offset) * 10 * dt;
      if (fabsf(offset - to) * spacing < 0.1f) offset = to;
    }
    pixels = spacing * offset;
    Place();
  } else {
    float most = snaps ? floorf(margin.x) : margin.x;
    float least = -(int)items.size() - margin.x + 1;
    if (snaps) least = ceilf(least);
    float by = 0;
    if (offset < least) {
      by = least - offset;
    } else if (offset > most) {
      by = most - offset;
    }
    if (by == 0 && snaps) {
      float to = RoundToInteger(offset);
      if (to != offset) {
        while (to > most) to -= 1;
        while (to < least) to += 1;
        by = to - offset;
      }
    }
    if (by == 0) return;
    if (fabsf(by * spacing) > 0.125f) {
      offset += by * 10 * dt;
    } else {
      offset += by;
    }
    pixels = spacing * offset;
    Place();
  }
}

void CDynamicScroller::Draw(bool withChildren) {
  if (!visible) return;
  UpdateMatrix(false);
  if (order) {
    std::vector<unsigned> sorted;
    order->Sort(items, sorted);
    for (std::vector<unsigned>::iterator i = sorted.begin(); i != sorted.end(); ++i) items[*i]->Draw(withChildren);
  } else {
    for (std::vector<CBaseScrollerItem *>::iterator i = items.begin(); i != items.end(); ++i) (*i)->Draw(withChildren);
  }
}
