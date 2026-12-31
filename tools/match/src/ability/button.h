// Buttons, and those that want to know what happens to them. The class names are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "sprite.h"

class CTouchInput;
class CBaseButton;
class IButtonDelegate;
struct SButtonEvent {
  SButtonEvent();                                  // 0x756be8
  int unknown0, unknown4;
  void *unknown8, *unknown10;
};

enum EButtonEvent { BUTTON_PRESSED = 1, BUTTON_RELEASED = 2, BUTTON_MOVED = 4, BUTTON_CLICKED = 8, BUTTON_LEFT = 0x10, BUTTON_OUTSIDE = 0x20 };
// Which events of which touches go to a delegate.
struct SButtonDelegate {
  SButtonDelegate(unsigned t, unsigned e, IButtonDelegate *d) : touches(t), events(e), delegate(d) {}
  unsigned touches;                                // a bit for each of the first four
  unsigned events;                                 // EButtonEvent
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

  char pad8[0x68];
};

class CBaseButton {
public:
  virtual ~CBaseButton();                          // 0x756d94
  virtual void OnTouchBegan(unsigned id, const Vec2 &p);
  virtual void OnTouchMoved(unsigned id, const Vec2 &p);
  virtual void OnTouchEnded(unsigned id, const Vec2 &p);
  virtual void OnTouchCancelled(unsigned id);
  virtual void touch6();
  virtual void touch7();
  virtual void touch8();
  virtual void ClearTouches();
  virtual void touch10();
  virtual void UpdateTouches(const float &dt);     // slot 11, 0x756fc4
  virtual void AddDelegate(const SButtonDelegate &d);  // 0x756f38
  virtual void OnClick();
  virtual void OnOver();
  virtual void OnOut();
  virtual void SetDisabled(bool on);               // 0x757e80
  virtual void SetInvisibleAndDisabled();
  virtual void SetVisibleAndEnabled();
  virtual void button19();

  char pad8[0x78];
  std::string name;                                // +0x80
  char pad98[0x70];
};
class CSpriteButton : public CBaseButton, public CSprite {
public:
  CSpriteButton(CTouchInput *input, const std::string &name, float x, float y, SSpriteInfo *info, bool scales);  // 0x8371f8
  virtual ~CSpriteButton();
  virtual void UpdateTouches(const float &dt);     // 0x837334
  virtual void Draw(bool pass);                    // slot 20, 0x837598
};
