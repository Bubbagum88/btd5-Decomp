// Fires its subtasks after a delay, once or several times: bombs, mines.
// MATCH 0x583610 _GLOBAL__sub_I_TimerFireTask.cpp
// MATCH 0x583b54 _ZN14CTimerFireTaskC2EP14CWeaponFactory
// MATCH 0x583c1c _ZN14CTimerFireTaskC2ERKS_
// MATCH 0x583db4 _ZN14CTimerFireTaskD2Ev
// MATCH 0x583dfc _ZN14CTimerFireTaskD0Ev
// MATCH 0x583e4c _ZN14CTimerFireTask4FireEP6CBloon4Vec2S2_
// MATCH 0x583e88 _ZN14CTimerFireTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0x583f10 _ZN14CTimerFireTask6UpdateERKf
// MATCH 0x5840a0 _ZN14CTimerFireTask4DrawEv
// MATCH 0x584194 _ZNK14CTimerFireTask5CloneEv
// MATCH 0x5841ec _ZN14CTimerFireTask9GetTargetEv
// MATCH 0x5841f4 _ZNSt6__ndk16vectorIP11SSpriteInfoNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"

CTimerFireTask::CTimerFireTask(CWeaponFactory *f) : CWeaponTask(f), delay(1), time(0), target(0), sprite(new CSprite(0, 0, 0, 0)), frame(-1), spriteKind(0), repeats(false),
      times(0), timesLeft(0) {
  sprite->UseMatrixOf(this);
}

CTimerFireTask::CTimerFireTask(const CTimerFireTask &o) : CWeaponTask(o), target(0) {
  delay = o.delay;
  time = o.time;
  frame = o.frame;
  frames = o.frames;
  spriteKind = o.spriteKind;
  switch (spriteKind) {
    case 0:
      sprite = new CSprite(0, 0, o.sprite->GetSprite(), 0);
      break;
    case 1: {
      CCompoundSprite *from = static_cast<CCompoundSprite *>(o.sprite);
      CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), 0, 0);
      s->SetSprite(from->def, false, true);
      s->SetTopLeft(from->GetTopLeft());
      s->SetBottomRight(from->GetBottomRight());
      sprite = s;
      break;
    }
  }
  if (sprite) sprite->UseMatrixOf(this);
}

CTimerFireTask::~CTimerFireTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

CWeaponTask *CTimerFireTask::Clone() const {
  CTimerFireTask *t = new CTimerFireTask(*this);
  t->repeats = repeats;
  t->times = times;
  t->timesLeft = times;
  return t;
}

void CTimerFireTask::Fire(CBloon *bloon, Vec2 at, Vec2 dir) {
  MoveTo(at);
  time = delay;
  direction = dir;
}

void CTimerFireTask::SetSprite(SCompoundSpriteDef *def) {
  spriteKind = 1;
  CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), def, 0);
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  sprite = s;
  s->UseMatrixOf(this);
}

void CTimerFireTask::Update(const float &dt) {
  time -= dt;
  if (time <= 0) {
    time = 0;
    std::vector<CWeaponTask *> children;
    factory->GetChildren(this, children, 0);
    std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end();
    for (; i != end; ++i) {
      CWeaponTask *t = *i;
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(target, GetPosition(), direction);
    }
    if (repeats) {
      if (timesLeft > 0) {
        timesLeft--;
        time = delay;
      } else {
        Finish();
      }
    } else {
      Finish();
    }
  } else if (spriteKind == 1) {
    static_cast<CCompoundSprite *>(sprite)->SetTime(delay - time);
  }
}

void CTimerFireTask::Draw() {
  switch (spriteKind) {
    case 0:
      if (frames.size() > 0) {
        int n = Floor(time / delay * frames.size());
        n = Clamp((double)n, 0.0, (double)(frames.size() - 1));
        if (frame != n) {
          frame = n;
          sprite->SetSprite(frames[n], true);
        }
        if (sprite) sprite->Draw(1);
      }
      break;
    case 1:
      if (sprite) sprite->Draw(1);
      break;
  }
}
