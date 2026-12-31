// Buttons: which touches are on them, and who gets told. Graphics/Objects/BaseButton.cpp
// MATCH 0x756a54 _GLOBAL__sub_I_BaseButton.cpp
// MATCH 0x756bd4 _ZN8CSettingD2Ev
// MATCH 0x756be8 _ZN12SButtonEventC2Ev
// MATCH 0x756bf4 _ZN11CBaseButtonC2EP11CTouchInputRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEb
// MATCH 0x756d30 _ZNSt6__ndk13mapIjP6STouchNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEED2Ev
// MATCH 0x756d38 _ZNSt6__ndk110__list_impIP15SButtonDelegateNS_9allocatorIS2_EEED2Ev
// MATCH 0x756f20 _ZN11CBaseButtonD0Ev
// MATCH 0x756f38 _ZN11CBaseButton11AddDelegateERK15SButtonDelegate
// MATCH 0x756fc0 _ZN11CBaseButton5OnOutEv
// MATCH 0x756fc4 _ZN11CBaseButton6UpdateERKf
// MATCH 0x7576d0 _ZN11CBaseButton12OnTouchBeganEjRK4Vec2
// MATCH 0x7578ac _ZN11CBaseButton12OnTouchMovedEjRK4Vec2
// MATCH 0x757ab8 _ZN11CBaseButton12OnTouchEndedEjRK4Vec2
// MATCH 0x757cc4 _ZN11CBaseButton16OnTouchCancelledEj
// MATCH 0x757da4 _ZN11CBaseButton12ClearTouchesEv
// MATCH 0x757e80 _ZN11CBaseButton11SetDisabledEb
// MATCH 0x757ec8 _ZN11CBaseButton23SetInvisibleAndDisabledEv
// MATCH 0x757eec _ZN11CBaseButton20SetVisibleAndEnabledEv
// MATCH 0x757f10 _ZN15IButtonDelegateC2Ev
// MATCH 0x757f40 _ZN15IButtonDelegateD2Ev
// MATCH 0x758148 _ZNSt6__ndk16vectorIP11CBaseButtonNS_9allocatorIS2_EEED2Ev
// MATCH 0x758160 _ZNSt6__ndk16vectorIPP15IButtonDelegateNS_9allocatorIS3_EEED2Ev
// MATCH 0x758178 _ZN15IButtonDelegateD0Ev
// MATCH 0x75817c _ZN15IButtonDelegate10AddPointerEPPS_
// MATCH 0x75828c _ZN15IButtonDelegate13RemovePointerEPPS_
// MATCH 0x758304 _ZN15IButtonDelegate13UpdateButtonsERKf
// MATCH 0x7583c0 _ZN15IButtonDelegate9AddButtonEP11CBaseButton
// MATCH 0x758658 _ZN15IButtonDelegate12RemoveButtonEP11CBaseButton
// MATCH 0x75884c _ZN11CBaseButton8button19Ev
// MATCH 0x758850 _ZNSt6__ndk16__treeINS_12__value_typeIjP6STouchEENS_19__map_value_compareIjS4_NS_4lessIjEELb1EEENS_9allocatorIS4_EEE7destroyEPNS_11__tree_nodeIS4_PvEE
// NEAR  0x756d94 _ZN11CBaseButtonD2Ev
#include <boost/system/error_code.hpp>
#include <algorithm>
#include "../constants/log_channels.h"
#include "events.h"
#include "button.h"

// A setting that a developer can change.
class CSetting {
public:
  CSetting(const char *name, const char *help, const char *value);  // 0x76e6a0
  const char *name, *help;
  std::string value;
  void *unknown28;
  CSetting *next;
};
static CSetting geometryOutlines("button.geometry_outlines", "Flag to display button geometry outlines", "0");

SButtonEvent::SButtonEvent() : unknown4(0), touch(0) {}

CBaseButton::CBaseButton(CTouchInput *i, const std::string &n, bool s)
    : area(0), defaultArea(new AABoundingBox2D), unknown38(0), toLocal(1), scale(1, 1), unknowne0(false),
      unknowne1(false), pressedScale(0.9f), releasedScale(1.05f), scales(s), animates(s), unknownf0(0),
      unknownf8(0.1), wentDown(false), isDown(false), updating(false), clearsLater(false) {
  input = i;
  input->AddListener(this);
  name = n;
}

CBaseButton::~CBaseButton() {
  if (defaultArea) {
    delete defaultArea;
    defaultArea = 0;
  }
  if (area) {
    delete area;
    area = 0;
  }
  input->RemoveListener(this);
  ClearTouches();
  for (std::list<SButtonDelegate *>::iterator i = delegates.begin(); i != delegates.end(); ++i) {
    if ((*i)->delegate) (*i)->delegate->RemoveButton(this);
    if (*i) {
      delete *i;
      *i = 0;
    }
  }
  delegates.clear();
}

void CBaseButton::AddDelegate(const SButtonDelegate &d) {
  SButtonDelegate *copy = new SButtonDelegate(d);
  delegates.push_back(copy);
  if (copy->delegate) copy->delegate->AddButton(this);
}

static unsigned ToBit(int touch) {
  switch (touch) {
  case 0: return 1;
  case 1: return 2;
  case 2: return 4;
  case 3: return 8;
  default: return 0xf;
  }
}

static inline bool IsIn(const CBoundingGeometryBase *box, const Vec2 &p) { return box && box->Contains(p); }

void CBaseButton::Update(const float &dt) {
  CBoundingGeometryBase *box = area ? area : defaultArea;
  box = box->GetScaled(scale, box);
  const CTouchInput *in = input;
  Vec2 back(1.f / scale.x, 1.f / scale.y);
  wentDown = in->wentDown && IsIn(box, toLocal * in->downAt);
  isDown = wentDown || (in->isDown && IsIn(box, toLocal * in->at));
  if (flags.disabled) return;
  updating = true;
  for (std::map<unsigned, STouch *>::iterator i = touches.begin(); i != touches.end();) {
    int id = i->first;
    STouch *touch = i->second;
    Vec2 at = toLocal * touch->at;
    Vec2 previous = toLocal * touch->previous;
    Vec2 start = toLocal * touch->start;
    if (touch->state == STouch::BEGAN && IsIn(box, at))
      OnOver();
    else if (touch->state == STouch::MOVED &&
             (touch->previousState == STouch::BEGAN || touch->previousState == STouch::MOVED) && IsIn(box, at) &&
             !IsIn(box, previous))
      OnOver();
    else if (touch->state == STouch::ENDED || !IsIn(box, at))
      OnOut();
    for (std::list<SButtonDelegate *>::iterator d = delegates.begin(); d != delegates.end() && touches.size(); ++d) {
      unsigned bit = ToBit(id);
      SButtonDelegate *to = *d;
      if (!(to->touches & bit)) continue;
      if (to->pressed && touch->state == STouch::BEGAN && IsIn(box, start)) {
          SButtonEvent event;
          event.type = SButtonEvent::PRESSED;
          event.touches = bit;
          event.touch = touch;
          (*d)->delegate->OnButton(this, event);
      }
      if (to->moved && touch->state == STouch::MOVED && IsIn(box, at)) {
          SButtonEvent event;
          event.type = SButtonEvent::MOVED;
          event.touches = bit;
          event.touch = touch;
          (*d)->delegate->OnButton(this, event);
      }
      if (to->released && touch->state == STouch::ENDED && IsIn(box, at)) {
          SButtonEvent event;
          event.type = SButtonEvent::RELEASED;
          event.touches = bit;
          event.touch = touch;
          OnOut();
          (*d)->delegate->OnButton(this, event);
      }
      if (to->clicked && touch->state == STouch::ENDED && IsIn(box, start) && IsIn(box, at)) {
          SButtonEvent event;
          event.type = SButtonEvent::CLICKED;
          event.touches = bit;
          event.touch = touch;
          OnClick();
          (*d)->delegate->OnButton(this, event);
      }
      if (to->left && touch->state == STouch::MOVED &&
            (touch->previousState == STouch::BEGAN || touch->previousState == STouch::MOVED) && !IsIn(box, at) &&
            IsIn(box, previous)) {
          SButtonEvent event;
          event.type = SButtonEvent::LEFT;
          event.touches = bit;
          event.touch = touch;
          (*d)->delegate->OnButton(this, event);
      }
      if (to->outside && touch->state == STouch::MOVED && !IsIn(box, at)) {
          SButtonEvent event;
          event.type = SButtonEvent::OUTSIDE;
          event.touches = bit;
          event.touch = touch;
          (*d)->delegate->OnButton(this, event);
      }
    }
    if (!touches.size()) {
      box->GetScaled(back, box);
      updating = false;
      if (clearsLater) ClearTouches();
      return;
    }
    if (touch->state == STouch::ENDED) {
      delete touch;
      touches.erase(i++);
    } else {
      ++i;
    }
  }
  updating = false;
  box->GetScaled(back, box);
  if (clearsLater) ClearTouches();
}

void CBaseButton::OnTouchBegan(unsigned id, const Vec2 &p) {
  std::map<unsigned, STouch *>::iterator i = touches.find(id);
  if (i != touches.end()) {
    i->second->state = STouch::BEGAN;
    i->second->start = p;
    i->second->at = p;
    i->second->previous = p;
    i->second->id = id;
    i->second->previousState = STouch::NONE;
    return;
  }
  touches.insert(std::pair<unsigned, STouch *>(id, new STouch(id, p)));
}

void CBaseButton::OnTouchMoved(unsigned id, const Vec2 &p) {
  std::map<unsigned, STouch *>::iterator i = touches.find(id);
  if (i != touches.end()) {
    i->second->previousState = touches[id]->state;
    i->second->state = STouch::MOVED;
    i->second->previous = touches[id]->at;
    i->second->at = p;
  }
}

void CBaseButton::OnTouchEnded(unsigned id, const Vec2 &p) {
  std::map<unsigned, STouch *>::iterator i = touches.find(id);
  if (i != touches.end()) {
    i->second->previousState = touches[id]->state;
    i->second->state = STouch::ENDED;
    i->second->previous = touches[id]->at;
    i->second->at = p;
  }
}

void CBaseButton::OnTouchCancelled(unsigned id) {
  std::map<unsigned, STouch *>::iterator i = touches.find(id);
  if (i != touches.end()) {
    STouch *touch = i->second;
    touches.erase(i);
    delete touch;
  }
}

void CBaseButton::ClearTouches() {
  clearsLater = false;
  if (updating) {
    clearsLater = true;
    return;
  }
  for (std::map<unsigned, STouch *>::iterator i = touches.begin(); i != touches.end(); ++i) {
    if (i->second) {
      delete i->second;
      i->second = 0;
    }
  }
  OnOut();
  touches.clear();
}

void CBaseButton::SetDisabled(bool on) {
  if ((flags.disabled && !on) || (!flags.disabled && on)) {
    ClearTouches();
    flags.disabled = on;
  }
}

#line 501 "Graphics/Objects/BaseButton.cpp"
void CBaseButton::SetInvisibleAndDisabled() { LogProblem(0, "Calling empty base method: CBaseButton::SetInvisibleAndDisabled().", __FILE__, __PRETTY_FUNCTION__, __LINE__); }
#line 505
void CBaseButton::SetVisibleAndEnabled() { LogProblem(0, "Calling empty base method: CBaseButton::SetVisibleAndEnabled().", __FILE__, __PRETTY_FUNCTION__, __LINE__); }

IButtonDelegate::IButtonDelegate() : updating(false) {}

IButtonDelegate::~IButtonDelegate() {
  std::vector<CBaseButton *> copy = buttons;
  for (std::vector<CBaseButton *>::iterator i = copy.begin(); i != copy.end(); ++i) {
    CBaseButton *button = *i;
    for (std::list<SButtonDelegate *>::iterator d = button->delegates.begin(); d != button->delegates.end();) {
      if ((*d)->delegate == this) {
        RemoveButton(button);
        delete *d;
        d = button->delegates.erase(d);
      } else {
        ++d;
      }
    }
  }
  for (std::vector<IButtonDelegate **>::iterator i = pointers.begin(); i != pointers.end(); ++i) {
    if (*i) **i = 0;
  }
}

void IButtonDelegate::AddPointer(IButtonDelegate **p) { pointers.push_back(p); }

void IButtonDelegate::RemovePointer(IButtonDelegate **p) {
  for (std::vector<IButtonDelegate **>::iterator i = pointers.begin(); i != pointers.end();) {
    if (*i && *i == p)
      i = pointers.erase(i);
    else
      ++i;
  }
}

void IButtonDelegate::UpdateButtons(const float &dt) {
  updating = true;
  for (std::vector<CBaseButton *>::reverse_iterator i = buttons.rbegin(); i != buttons.rend(); ++i) (*i)->Update(dt);
  updating = false;
  if (toAdd.size()) {
    for (std::vector<CBaseButton *>::iterator i = toAdd.begin(); i != toAdd.end(); ++i) AddButton(*i);
    toAdd.clear();
  }
  if (toRemove.size()) {
    for (std::vector<CBaseButton *>::iterator i = toRemove.begin(); i != toRemove.end(); ++i) RemoveButton(*i);
    toRemove.clear();
  }
}

void IButtonDelegate::AddButton(CBaseButton *button) {
  if (!updating) {
    if (std::find(buttons.begin(), buttons.end(), button) == buttons.end()) buttons.push_back(button);
  } else {
    std::vector<CBaseButton *>::iterator i = std::find(toAdd.begin(), toAdd.end(), button);
    std::vector<CBaseButton *>::iterator j = std::find(toRemove.begin(), toRemove.end(), button);
    if (j != toRemove.end())
      toRemove.erase(j);
    else if (i == toAdd.end())
      toAdd.push_back(button);
  }
}

void IButtonDelegate::RemoveButton(CBaseButton *button) {
  if (!updating) {
    for (std::vector<CBaseButton *>::iterator i = buttons.begin(); i != buttons.end();) {
      if (*i == button)
        i = buttons.erase(i);
      else
        ++i;
    }
  } else {
    std::vector<CBaseButton *>::iterator i = std::find(toAdd.begin(), toAdd.end(), button);
    std::vector<CBaseButton *>::iterator j = std::find(toRemove.begin(), toRemove.end(), button);
    if (i != toAdd.end())
      toAdd.erase(i);
    else if (j == toRemove.end())
      toRemove.push_back(button);
  }
}
