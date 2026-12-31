// Touches, keys and game controllers. CInput and C_GameController are in the binary, the rest of the names is ours.
#pragma once
#include <cstring>
#include <list>
#include "vec2.h"

// State of a touch or a key. Bit 4 is a mouse that only hovers for touches, bit 8 is the end of a touch, but a key that is held.
enum EButtonState { IS_NEW = 1, IS_DOWN = 2, IS_UP = 4, HAS_ENDED = 8, IS_HELD = 8 };
enum ETouchMoment { AT_START, AT_MOVE, AT_HOVER, AT_END };
enum { TOUCHES = 6, CHARACTERS = 256, KEYS = 275, MOUSE = 1 };

struct STouch {
  STouch() : id(0), state(0), force(1), kind(0), handle(0) { memset(times, 0, sizeof times); }
  void Clear() {
    if (kind != MOUSE) {
      memset(this, 0, sizeof *this);
      id = -1;
      kind = 0;
    } else {
      state = IS_UP;
      positions[AT_START] = Vec2(0, 0);
      positions[AT_MOVE] = Vec2(0, 0);
      positions[AT_END] = Vec2(0, 0);
      kind = MOUSE;
    }
  }
  int id;
  unsigned state;                 // EButtonState
  Vec2 positions[4];              // +0x8, by ETouchMoment
  double times[4];                // +0x28
  float force;                    // +0x48
  int kind;                       // MOUSE or a finger
  void *handle;                   // +0x50, of the system, 0 = this slot is free
};
struct SKey {
  unsigned state, previous;
};

class IInputListener {
public:
  virtual ~IInputListener() {}
  virtual void OnTouchDown(int id, const Vec2 &at) = 0;
  virtual void OnTouchMove(int touch, const Vec2 &at) = 0;
  virtual void OnTouchUp(int id, const Vec2 &at) = 0;
  virtual void OnTouchEnded(int id) = 0;
  virtual void OnTouchCancelled(int id) = 0;
  virtual void OnKeyDown(unsigned key) = 0;
  virtual void OnKeyUp(unsigned key) = 0;
  virtual void OnReset() = 0;
  virtual void OnIdle(float dt) = 0;
};

class IGameController {
public:
  virtual ~IGameController() {}
  virtual void Update() = 0;
  virtual float GetValue(unsigned button) = 0;
  virtual int GetState(unsigned button) = 0;
  static IGameController *Create();                                  // 0x7afe90
};

class CInput {
public:
  CInput();                                                          // 0x7aef14
  virtual ~CInput();                                                 // 0x7afda0
  virtual void TouchDown(Vec2 at, int id, void *handle, float force, int kind);   // 0x7af488
  virtual void TouchMove(Vec2 at, int id, void *handle, float force, int kind);   // 0x7af5b4
  virtual void TouchUp(Vec2 at, int id, void *handle, int kind);     // 0x7af718
  virtual void TouchCancel(int id, void *handle, int kind);          // 0x7af828
  virtual void KeyDown(unsigned key);                                // 0x7af904
  virtual void KeyUp(unsigned key);                                  // 0x7af9f0
  virtual void SpecialKeyDown(unsigned key);                         // 0x7af980
  virtual void SpecialKeyUp(unsigned key);                           // 0x7afa60
  virtual void Idle(float dt);                                       // 0x7afac4
  virtual void Unknown11() {}
  virtual void Unknown12() {}
  virtual void Unknown13() {}
  virtual void UpdateController();                                   // 0x7afb20
  virtual void Update();                                             // 0x7afb38

  void Reset();                                                      // 0x7af008
  bool IsTouch(unsigned touch, unsigned state) const;                // 0x7af2d0
  Vec2 GetTouchPosition(unsigned touch, unsigned moment) const;      // 0x7af2e8
  double GetTouchTime(unsigned touch, unsigned moment) const;        // 0x7af30c
  bool IsSpecialKey(unsigned key, unsigned state) const;             // 0x7af32c
  bool IsKey(unsigned key, unsigned state) const;                    // 0x7af354
  bool IsAnyKey(unsigned state) const;                               // 0x7af388
  void AddListener(IInputListener *listener);                        // 0x7af3cc
  void RemoveListener(IInputListener *listener);                     // 0x7af414
  bool HasMouse() const;                                             // 0x7afd58
  bool IsHeld(unsigned touch, float force, float seconds) const;     // 0x7afd68

  static bool reportsEnd;                                            // 0xbe7fa8
private:
  typedef std::list<IInputListener *> Listeners;
  int FindTouch(void *handle) const {
    for (int i = 0; i < TOUCHES; i++) {
      if (touches[i].handle == handle) return i;
    }
    return -1;
  }
  int FindOrTakeTouch(void *handle) const {
    int i = FindTouch(handle);
    if (i == -1) i = FindTouch(0);
    return i;
  }

  STouch touches[TOUCHES];
  SKey keys[KEYS];               // +0x218
  IGameController *controller;   // +0xab0
  Listeners listeners;           // +0xab8
  float idleTime;                // +0xad0
};
