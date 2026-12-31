// Buttons, and those that want to know what happens to them. The class names, and the functions named in the
// binary's texts (SetInvisibleAndDisabled, SetVisibleAndEnabled), are the game's; the other names are ours.
#pragma once
#include <list>
#include <map>
#include <string>
#include <vector>
#include "geometry.h"
#include "matrix.h"

class CBaseButton;
class IButtonDelegate;

// A finger, or a mouse button, that went down on the screen.
struct STouch {
  enum EState { NONE, BEGAN, MOVED, ENDED = 4 };
  STouch(unsigned id_, const Vec2 &p) {
    start = p;
    at = p;
    previous = p;
    id = id_;
    state = BEGAN;
    previousState = NONE;
  }
  unsigned id;
  int state, previousState;
  Vec2 start;                                      // +0xc
  Vec2 at;                                         // +0x14
  Vec2 previous;                                   // +0x1c
};

class ITouchListener {
public:
  virtual ~ITouchListener() {}
  virtual void OnTouchBegan(unsigned id, const Vec2 &p) = 0;
  virtual void OnTouchMoved(unsigned id, const Vec2 &p) = 0;
  virtual void OnTouchEnded(unsigned id, const Vec2 &p) = 0;
  virtual void OnTouchCancelled(unsigned id) = 0;
  virtual void touch6() {}
  virtual void touch7() {}
  virtual void touch8() {}
  virtual void ClearTouches() {}
  virtual void touch10() {}
};

class CTouchInput {
public:
  void AddListener(ITouchListener *l);             // 0x7af3cc
  void RemoveListener(ITouchListener *l);          // 0x7af414
  void *unknown0;
  int unknown8;
  unsigned unknownc : 1, isDown : 1, wentDown : 1, unknownrest : 29; // +0xc
  int unknown10, unknown14;
  Vec2 at;                                         // +0x18
  Vec2 downAt;                                     // +0x20
};

struct SButtonEvent {
  // What a delegate can ask for.
  enum EType {
    PRESSED = 1,        // a touch began on the button
    RELEASED = 2,       // a touch ended on it
    MOVED = 4,          // a touch moved over it
    CLICKED = 8,        // a touch began and ended on it
    LEFT = 0x10,        // a touch moved off it
    OUTSIDE = 0x20      // a touch moves elsewhere
  };
  SButtonEvent();
  unsigned touches;                                // the touch as a bit, 0xf from the fifth on
  int unknown4;
  int type;                                        // +0x8, EType
  STouch *touch;                                   // +0x10
};

// Which events of which touches go to a delegate.
struct SButtonDelegate {
  SButtonDelegate(unsigned touches_, unsigned events_, IButtonDelegate *d) : touches(touches_), events(events_), delegate(d) {}
  SButtonDelegate(const SButtonDelegate &o) : touches(o.touches), events(o.events), delegate(o.delegate) {}
  unsigned touches;                                // a bit for each of the first four
  union {
    unsigned events;                               // SButtonEvent::EType
    struct { unsigned pressed : 1, released : 1, moved : 1, clicked : 1, left : 1, outside : 1; };
  };
  IButtonDelegate *delegate;
};

class IButtonDelegate {
public:
  IButtonDelegate();                               // 0x757f10
  virtual ~IButtonDelegate();                      // 0x757f40
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event) = 0;
  virtual void UpdateButtons(const float &dt);     // 0x758304
  virtual void AddButton(CBaseButton *button);     // 0x7583c0
  virtual void RemoveButton(CBaseButton *button);  // 0x758658
  virtual void AddPointer(IButtonDelegate **p);    // 0x75817c, is cleared when this goes
  virtual void RemovePointer(IButtonDelegate **p); // 0x75828c

  std::vector<CBaseButton *> buttons;              // +0x8
  std::vector<CBaseButton *> toAdd;                // +0x20
  std::vector<CBaseButton *> toRemove;             // +0x38
  bool updating;                                   // +0x50
  std::vector<IButtonDelegate **> pointers;        // +0x58
};

class CBaseButton : public ITouchListener {
public:
  CBaseButton(CTouchInput *input, const std::string &name, bool scales);  // 0x756bf4
  virtual ~CBaseButton();                          // 0x756d94
  virtual void OnTouchBegan(unsigned id, const Vec2 &p);  // 0x7576d0
  virtual void OnTouchMoved(unsigned id, const Vec2 &p);  // 0x7578ac
  virtual void OnTouchEnded(unsigned id, const Vec2 &p);  // 0x757ab8
  virtual void OnTouchCancelled(unsigned id);      // 0x757cc4
  virtual void ClearTouches();                     // 0x757da4
  virtual void Update(const float &dt);            // 0x756fc4
  virtual void AddDelegate(const SButtonDelegate &d);  // 0x756f38
  virtual void OnClick() {}
  virtual void OnOver() {}
  virtual void OnOut() {}
  virtual void SetDisabled(bool on);               // 0x757e80
  virtual void SetInvisibleAndDisabled();          // 0x757ec8
  virtual void SetVisibleAndEnabled();             // 0x757eec
  virtual void button19() {}

  CBoundingGeometryBase *area;                     // +0x8, instead of the default one
  CBoundingGeometryBase *defaultArea;              // +0x10
  Vec2 unknown18, unknown20, unknown28, unknown30;
  void *unknown38;
  CTouchInput *input;                              // +0x40
  std::list<SButtonDelegate *> delegates;          // +0x48
  std::map<unsigned, STouch *> touches;            // +0x60
  struct SFlags {
    SFlags() { *(unsigned *)this = 0; }
    unsigned disabled : 1, unknown1 : 31;
  } flags;                                         // +0x78
  std::string name;                                // +0x80
  Matrix toLocal;                                  // +0x98
  Vec2 scale;                                      // +0xd8
  bool unknowne0, unknowne1;
  float pressedScale, releasedScale;               // +0xe4
  bool scales, animates;                           // +0xec
  double unknownf0, unknownf8;
  bool wentDown;                                   // +0x100
  bool isDown;                                     // +0x101
  bool updating;                                   // +0x102
  bool clearsLater;                                // +0x103
};
