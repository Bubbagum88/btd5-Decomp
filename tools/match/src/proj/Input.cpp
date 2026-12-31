// BTD5
// MATCH 0x7aecb4 __cxx_global_array_dtor
// MATCH 0x7af274 _ZNSt6__ndk110__list_impIP14IInputListenerNS_9allocatorIS2_EEED2Ev
// MATCH 0x7aedd8 _GLOBAL__sub_I_Input.cpp
// MATCH 0x7aef14 _ZN6CInputC2Ev
// NEAR  0x7af008 _ZN6CInput5ResetEv
// MATCH 0x7af2d0 _ZNK6CInput7IsTouchEjj
// MATCH 0x7af2e8 _ZNK6CInput16GetTouchPositionEjj
// MATCH 0x7af30c _ZNK6CInput12GetTouchTimeEjj
// MATCH 0x7af32c _ZNK6CInput12IsSpecialKeyEjj
// MATCH 0x7af354 _ZNK6CInput5IsKeyEjj
// MATCH 0x7af388 _ZNK6CInput8IsAnyKeyEj
// MATCH 0x7af3cc _ZN6CInput11AddListenerEP14IInputListener
// MATCH 0x7af414 _ZN6CInput14RemoveListenerEP14IInputListener
// MATCH 0x7af488 _ZN6CInput9TouchDownE4Vec2iPvfi
// NEAR  0x7af5b4 _ZN6CInput9TouchMoveE4Vec2iPvfi
// MATCH 0x7af718 _ZN6CInput7TouchUpE4Vec2iPvi
// MATCH 0x7af828 _ZN6CInput11TouchCancelEiPvi
// MATCH 0x7af904 _ZN6CInput7KeyDownEj
// MATCH 0x7af980 _ZN6CInput14SpecialKeyDownEj
// MATCH 0x7af9f0 _ZN6CInput5KeyUpEj
// MATCH 0x7afa60 _ZN6CInput12SpecialKeyUpEj
// MATCH 0x7afac4 _ZN6CInput4IdleEf
// MATCH 0x7afb20 _ZN6CInput16UpdateControllerEv
// MATCH 0x7afb38 _ZN6CInput6UpdateEv
// MATCH 0x7afd58 _ZNK6CInput8HasMouseEv
// MATCH 0x7afd68 _ZNK6CInput6IsHeldEjff
// MATCH 0x7afda0 _ZN6CInputD2Ev
// MATCH 0x7afe10 _ZN6CInputD0Ev
// MATCH 0x7afe84 _ZN6CInput9Unknown11Ev
// MATCH 0x7afe88 _ZN6CInput9Unknown12Ev
// MATCH 0x7afe8c _ZN6CInput9Unknown13Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "input.h"

double GetTime();                          // 0x77c5a0, in seconds

bool CInput::reportsEnd;                   // 0xbe7fa8

inline STouch::STouch() { id = 0; state = 0; for (int i = 0; i < 4; i++) times[i] = 0; handle = 0; force = 1; kind = 0; }

CInput::CInput() : keys() {
  controller = IGameController::Create();
  Reset();
}

void CInput::Reset() {
  for (int i = 0; i < TOUCHES; i++) {
    if (touches[i].kind == MOUSE) {
      touches[i].state = IS_UP;
      touches[i].positions[AT_START] = Vec2(0, 0);
      touches[i].positions[AT_MOVE] = Vec2(0, 0);
      touches[i].positions[AT_END] = Vec2(0, 0);
      touches[i].kind = MOUSE;
    } else {
      memset(touches + i, 0, sizeof(STouch));
      touches[i].id = -1;
      touches[i].kind = 0;
    }
  }
  memset(keys, 0, sizeof keys);
  idleTime = 0;
  for (Listeners::iterator i = listeners.begin(); i != listeners.end(); ++i) (*i)->OnReset();
}

bool CInput::IsTouch(unsigned touch, unsigned state) const { return touches[touch].state & state; }

Vec2 CInput::GetTouchPosition(unsigned touch, unsigned moment) const {
  if (touch >= TOUCHES) return Vec2(0, 0);
  return touches[touch].positions[moment];
}

double CInput::GetTouchTime(unsigned touch, unsigned moment) const {
  if (touch >= TOUCHES) return 0;
  return touches[touch].times[moment];
}

bool CInput::IsSpecialKey(unsigned key, unsigned state) const {
  if (key < CHARACTERS || key >= KEYS) return false;
  return keys[key].state & state;
}

static inline unsigned Upper(unsigned key) { return key >= 'a' && key <= 'z' ? key ^ 0x20 : key; }

bool CInput::IsKey(unsigned key, unsigned state) const {
  if (key >= KEYS) return false;
  return keys[Upper(key)].state & state;
}

bool CInput::IsAnyKey(unsigned state) const {
  for (int i = 0; i < KEYS; i++) {
    if (keys[i].state & state) return true;
  }
  return false;
}

void CInput::AddListener(IInputListener *listener) { listeners.push_back(listener); }

void CInput::RemoveListener(IInputListener *listener) {
  for (Listeners::iterator i = listeners.begin(); i != listeners.end();) {
    if (*i == listener) {
      i = listeners.erase(i);
    } else {
      ++i;
    }
  }
}

void CInput::TouchDown(Vec2 at, int id, void *handle, float force, int kind) {
  int i = FindOrTakeTouch(handle);
  if (i == -1) return;
  STouch &t = touches[i];
  t.id = id;
  t.state = (t.state & ~(IS_NEW | IS_DOWN | IS_UP)) | IS_NEW | IS_DOWN;
  t.handle = handle;
  t.positions[AT_START] = at;
  t.positions[AT_MOVE] = at;
  t.times[AT_START] = t.times[AT_MOVE] = GetTime();
  t.kind = kind;
  t.force = force;
  int touch = t.id;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchDown(touch, t.positions[AT_START]);
}

void CInput::TouchMove(Vec2 at, int id, void *handle, float force, int kind) {
  int i = FindOrTakeTouch(handle);
  if (i == -1) return;
  STouch &t = touches[i];
  if (t.state & IS_NEW) return;
  int moment = AT_MOVE;
  if (kind == MOUSE && !(t.state & IS_DOWN)) {
    t.state |= IS_UP;
    moment = AT_HOVER;
  }
  t.id = id;
  t.handle = handle;
  t.times[moment] = GetTime();
  t.kind = kind;
  t.force = force;
  t.positions[moment] = at;
}

void CInput::TouchUp(Vec2 at, int id, void *handle, int kind) {
  int i = FindOrTakeTouch(handle);
  if (i == -1) return;
  STouch &t = touches[i];
  t.state = HAS_ENDED;
  t.positions[AT_END] = at;
  t.times[AT_END] = GetTime();
  t.force = 1;
  t.kind = kind;
  int touch = t.id;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchUp(touch, t.positions[AT_END]);
}

void CInput::TouchCancel(int id, void *handle, int kind) {
  int i = FindTouch(handle);
  if (i == -1) return;
  STouch &t = touches[i];
  t.state = HAS_ENDED;
  t.positions[AT_END] = t.positions[AT_MOVE];
  t.force = 1;
  t.kind = kind;
  int touch = t.id;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchCancelled(touch);
}

void CInput::KeyDown(unsigned key) {
  if (key >= CHARACTERS) return;
  if (!(keys[Upper(key)].state & IS_HELD)) keys[Upper(key)].state = IS_HELD | IS_NEW;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnKeyDown(key);
}

void CInput::SpecialKeyDown(unsigned key) {
  if (key < CHARACTERS || key >= KEYS) return;
  if (!(keys[key].state & IS_HELD)) keys[key].state = IS_HELD | IS_NEW;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnKeyDown(key);
}

void CInput::KeyUp(unsigned key) {
  if (key >= CHARACTERS) return;
  keys[Upper(key)].state = IS_UP;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnKeyUp(key);
}

void CInput::SpecialKeyUp(unsigned key) {
  if (key < CHARACTERS || key >= KEYS) return;
  keys[key].state = IS_UP;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnKeyUp(key);
}

void CInput::Idle(float dt) {
  idleTime += dt;
  for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnIdle(dt);
}

void CInput::UpdateController() {
  if (controller) controller->Update();
}

void CInput::Update() {
  for (int i = 0; i < KEYS; i++) {
    keys[i].previous = keys[i].state;
    if (keys[i].state & IS_UP) {
      keys[i].state = 0;
    } else if (keys[i].state & IS_NEW) {
      keys[i].state &= ~IS_NEW;
    }
  }
  for (int i = 0; i < TOUCHES; i++) {
    STouch &t = touches[i];
    if (t.state & HAS_ENDED) {
      if (reportsEnd) {
        int touch = t.id;
        for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchEnded(touch);
      }
      t.state = 0;
      if (t.kind == MOUSE) {
        t.positions[AT_HOVER] = t.positions[AT_END];
        t.state = IS_UP;
      } else {
        t.handle = 0;
        t.id = -1;
      }
      t.positions[AT_END] = Vec2(0, 0);
      t.positions[AT_START] = Vec2(0, 0);
      t.positions[AT_MOVE] = Vec2(0, 0);
    } else if (t.state & IS_NEW) {
      t.state = IS_DOWN;
      t.positions[AT_MOVE] = t.positions[AT_START];
      for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchMove(i, t.positions[AT_MOVE]);
    } else if (t.state & IS_DOWN) {
      for (Listeners::iterator l = listeners.begin(); l != listeners.end(); ++l) (*l)->OnTouchMove(i, t.positions[AT_MOVE]);
    }
  }
  idleTime = 0;
}

bool CInput::HasMouse() const { return touches[0].kind == MOUSE; }

bool CInput::IsHeld(unsigned touch, float force, float seconds) const {
  bool r = IsTouch(touch, IS_DOWN);
  r &= touches[touch].force > force;
  r &= touches[touch].times[AT_MOVE] - touches[touch].times[AT_START] > seconds;
  return r;
}

CInput::~CInput() {}
