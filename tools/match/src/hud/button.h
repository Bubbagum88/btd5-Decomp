// Buttons, and those that want to know what happens to them. The class names, and the functions named in the
// binary's texts (SetInvisibleAndDisabled, SetVisibleAndEnabled), are the game's; the other names are ours.
#pragma once
#include <list>
#include <map>
#include <string>
#include <vector>
#include "geometry.h"
#include "input.h"
#include "matrix.h"

class CBaseButton;
class CBasePositionableObject;
class IButtonDelegate;

// A finger, or a mouse button, that went down on the screen.
struct SButtonTouch {
  enum EState { NONE, BEGAN, MOVED, ENDED = 4 };
  SButtonTouch(unsigned id_, const Vec2 &p) {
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
  SButtonTouch *touch;                                   // +0x10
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

class CBaseButton : public IInputListener {
public:
  CBaseButton(CInput *input, const std::string &name, bool scales);  // 0x756bf4
  virtual ~CBaseButton();                          // 0x756d94
  virtual void OnTouchDown(int touch, const Vec2 &p);  // 0x7576d0
  virtual void OnTouchMove(int touch, const Vec2 &p);  // 0x7578ac
  virtual void OnTouchUp(int touch, const Vec2 &p);    // 0x757ab8
  virtual void OnTouchEnded(int touch);            // 0x757cc4
  virtual void OnTouchCancelled(int touch) {}
  virtual void OnKeyDown(unsigned key) {}
  virtual void OnKeyUp(unsigned key) {}
  virtual void OnReset();                          // 0x757da4, forgets the touches
  virtual void OnWheel(float by) {}
  virtual void UpdateTouches(const float &dt);     // 0x756fc4
  virtual void AddDelegate(const SButtonDelegate &d);  // 0x756f38
  virtual void OnClick() {}
  virtual void OnOver() {}
  virtual void OnOut() {}
  virtual void SetDisabled(bool on);               // 0x757e80
  virtual void SetInvisibleAndDisabled();          // 0x757ec8
  virtual void SetVisibleAndEnabled();             // 0x757eec
  virtual void UpdateArea() {}                     // where the touches of the next update are looked up

  void DrawOutline(CBasePositionableObject *object);  // 0x756fc0, nothing in this build

  bool IsDisabled() const { return flags.disabled; }
  void SetTouchScale(const Vec2 &v) { scale = v; }

  CBoundingGeometryBase *area;                     // +0x8, instead of the default one
  CBoundingGeometryBase *defaultArea;              // +0x10
  Vec2 unknown18, unknown20, unknown28, unknown30;
  void *unknown38;
  CInput *input;                              // +0x40
  std::list<SButtonDelegate *> delegates;          // +0x48
  std::map<unsigned, SButtonTouch *> touches;            // +0x60
  struct SFlags {
    SFlags() { *(unsigned *)this = 0; }
    unsigned disabled : 1, unknown1 : 31;
  } flags;                                         // +0x78
  void SetName(const std::string &n) { name = n; }  // inlined everywhere, name is a guess
  std::string name;                                // +0x80
  Matrix toLocal;                                  // +0x98
  Vec2 scale;                                      // +0xd8
  bool isPressed, isHovered;                       // +0xe0, drawn with that scale
  float pressedScale, hoverScale;                  // +0xe4
  bool scalesPressed, scalesHovered;               // +0xec
  double unknownf0, unknownf8;
  bool isOver;                                     // +0x100, a mouse without a button
  bool isDown;                                     // +0x101
  bool updating;                                   // +0x102
  bool clearsLater;                                // +0x103
};
