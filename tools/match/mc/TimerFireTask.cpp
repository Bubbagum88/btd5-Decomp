// Fires its subtasks after a delay, once or several times: bombs, mines.
// MATCH 0xa4173c _ZN14CTimerFireTaskC2Ev
// MATCH 0xa41838 _ZN14CTimerFireTaskC2ERKS_
// MATCH 0xa419f0 _ZN14CTimerFireTaskD2Ev
// MATCH 0xa41a68 _ZN14CTimerFireTaskD0Ev
// MATCH 0xa41ae8 _ZN14CTimerFireTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa41b54 _ZN14CTimerFireTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa41be8 _ZN14CTimerFireTask6UpdateERKf
// MATCH 0xa41db4 _ZN14CTimerFireTask4DrawEv
// MATCH 0xa41ec8 _ZNK14CTimerFireTask5CloneEv
// MATCH 0xa41f24 _ZN14CTimerFireTask9GetTargetEv
// MATCH 0x513484 _GLOBAL__sub_I_TimerFireTask.cpp
// MATCH 0x790244 _ZNSt6__ndk16vectorIP11SSpriteInfoNS_9allocatorIS2_EEE6assignIPS2_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS2_NS_15iterator_traitsIS9_E9referenceEEE5valueEvE4typeES9_S9_
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "weapon_task.h"

CTimerFireTask::CTimerFireTask()
    : delay(1), time(0), target(0), sprite(new CSprite(0, 0, 0, 0)), frame(-1), spriteKind(0), repeats(false),
      times(0), timesLeft(0) {
  sprite->UseMatrixOf(this);
}

CTimerFireTask::CTimerFireTask(const CTimerFireTask &o) : CWeaponTask(o), target(0) {
  delay = o.delay;
  time = o.time;
  frame = o.frame;
  frames = o.frames;
  spriteKind = o.spriteKind;
  if (spriteKind == 0) {
    sprite = new CSprite(0, 0, o.sprite->GetSprite(), 0);
  } else if (spriteKind == 1) {
    CCompoundSprite *from = static_cast<CCompoundSprite *>(o.sprite);
    CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), 0, 0);
    s->SetSprite(from->def, false, true);
    s->topLeft = from->GetTopLeft();
    s->bottomRight = from->GetBottomRight();
    sprite = s;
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

void CTimerFireTask::Fire(CBloon *bloon, CVec2 at, CVec2 dir) {
  MoveTo(at);
  time = modifiers.TimerFireTime(delay);
  timesLeft = modifiers.NumLoops(timesLeft);
  direction = dir;
}

void CTimerFireTask::SetSprite(SCompoundSpriteDef *def) {
  spriteKind = 1;
  CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), def, 0);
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
    CWeaponFactory *factory = systems->weapons;
    std::vector<CWeaponTask *> children;
    factory->GetChildren(this, children, 0);
    for (std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end(); i != end; ++i) {
      CWeaponTask *t = *i;
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(target, GetPosition(), direction);
    }
    if (repeats) {
      if (timesLeft > 0) {
        --timesLeft;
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
  UpdateMatrix(0);
  switch (spriteKind) {
    case 0:
      if (frames.size() > 0) {
        int n = Clamp(Floor(time / delay * frames.size()), 0.0f, (float)(frames.size() - 1));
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

CBloon **CTimerFireTask::GetTarget() { return &target; }
