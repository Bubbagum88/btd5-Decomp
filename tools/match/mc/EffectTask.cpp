// Shows an animation, at a place or on a tower, and can fire when it ends.
// MATCH 0xa3760c _ZN11CEffectTaskC2EP18SCompoundSpriteDef
// MATCH 0xa37720 _ZN11CEffectTaskC2EP11SSpriteInfo
// MATCH 0xa37834 _ZN11CEffectTaskD2Ev
// MATCH 0xa378b4 _ZThn400_N11CEffectTaskD1Ev
// MATCH 0xa37938 _ZN11CEffectTaskD0Ev
// MATCH 0xa379c0 _ZThn400_N11CEffectTaskD0Ev
// MATCH 0xa37a4c _ZN11CEffectTask8SetPlaceE5CVec2
// MATCH 0xa37a60 _ZNK11CEffectTask5CloneEv
// MATCH 0xa37c38 _ZN11CEffectTask4DrawEv
// MATCH 0xa37c8c _ZN11CEffectTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa37f08 _ZN11CEffectTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa37f5c _ZN11CEffectTask9SetSpriteEP11SSpriteInfo
// MATCH 0xa37f98 _ZN11CEffectTask6FinishEv
// MATCH 0xa3811c _ZN11CEffectTask6UpdateERKf
// MATCH 0xa38234 _ZN11CEffectTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0xa38254 _ZThn400_N11CEffectTask11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x4f774c _GLOBAL__sub_I_EffectTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/log_channels.h"
#include "constants/pixel_formats.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include "constants/sound_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "tower_manager.h"

void PlaySound(int id);                       // 0x768c0c
CVec2 FromAngle(float degrees, float length);  // 0xca6524

CEffectTask::CEffectTask(SCompoundSpriteDef *def)
    : sprite(0), duration(-1), place(0, 0), size(1), start(0), times(1), loops(false), hasDuration(false),
      turns(false), atPlace(false), fires(true), onTower(false), target(0), sound(-1) {
  sprite = new CCompoundSprite(CVec2(0, 0), def, 0);
}

CEffectTask::CEffectTask(SSpriteInfo *info)
    : sprite(0), duration(-1), place(0, 0), size(1), start(0), times(1), loops(false), turns(false),
      atPlace(false), fires(true), onTower(false), target(0), sound(-1) {
  sprite = new CSprite(0, 0, info, 0);
}

CEffectTask::~CEffectTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CEffectTask::SetPlace(CVec2 p) {
  atPlace = true;
  place = p;
}

inline void CEffectTask::SetSprite(SCompoundSpriteDef *def, CVec2 topLeft, CVec2 bottomRight) {
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    s->SetSprite(def, false, true);
    s->SetTopLeft(topLeft);
    s->SetBottomRight(bottomRight);
    sprite->visible = false;
  }
}

CWeaponTask *CEffectTask::Clone() const {
  CEffectTask *t = new CEffectTask(*this);
  if (sprite) {
    if (sprite->kind == 2) {
      CCompoundSprite *from = static_cast<CCompoundSprite *>(sprite);
      t->sprite = new CCompoundSprite(CVec2(0, 0), 0, 0);
      t->SetSprite(from->def, from->GetTopLeft(), from->GetBottomRight());
    } else {
      t->sprite = new CSprite(0, 0, sprite->GetSprite(), 0);
    }
  }
  if (atPlace) t->SetPlace(place);
  t->size = size;
  return t;
}

void CEffectTask::Draw() {
  UpdateMatrix(0);
  if (sprite && !onTower) sprite->Draw(1);
}

void CEffectTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  if (!sprite) return;
  if (atPlace) MoveTo(place);
  else MoveTo(at);
  sprite->UseMatrixOf(this);
  sprite->SetScale(CVec2(size, size));
  sprite->visible = true;
  if (turns) sprite->SetAngle(ToDegrees(direction.Angle()) + 90);
  PlaySound(sound);
  times = modifiers.AnimationLoops(times);
  if (sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    CSpriteTimeline *timeline = s->timeline;
    if (!timeline) return;
    timeline->SetTime(start, false);
    if (loops) timeline->Loop(false);
    else timeline->GoTo(s->timeline->length - 0.005f);
    for (unsigned i = 0; i < s->parts.size(); ++i) {
      CSprite *part = s->parts[i];
      if (part->kind == 2) static_cast<CCompoundSprite *>(part)->timeline->Loop(false);
    }
  }
  if (onTower) {
    CBaseTower *t = atPlace ? tower : systems->towers->GetAt(at, true);
    if (t) {
      target = t;
      sprite->UseMatrixOf(t);
      sprite->MoveTo(CVec2(0, 0));
      Observe(systems->events);
    }
  }
}

void CEffectTask::SetSprite(SCompoundSpriteDef *def) {
  if (sprite->kind == 2) {
    static_cast<CCompoundSprite *>(sprite)->SetSprite(def, true, true);
    sprite->visible = false;
  }
}

void CEffectTask::SetSprite(SSpriteInfo *info) {
  if (sprite->kind == 1) {
    sprite->SetSprite(info, true);
    sprite->visible = false;
  }
}

void CEffectTask::Finish() {
  if (fires) {
    CWeaponFactory *factory = systems->weapons;
    std::vector<CWeaponTask *> children;
    factory->GetChildren(this, children, 0);
    for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
      CWeaponTask *child = *i;
      SetUp(child);
      systems->tasks->Add(child);
      CVec2 direction = FromAngle(sprite->angle - 90, 1);
      child->Fire(0, GetPosition(), direction);
    }
  }
  done = true;
}

void CEffectTask::Update(const float &dt) {
  if (done) return;
  if (onTower && target) sprite->SetAngle(target->angle);
  if (sprite) {
    sprite->Update(dt);
    if (times > 0 && !loops && sprite->kind == 2) {
      CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
      if (s->timeline->state == 0) {
        --times;
        if (times == 0) {
          Finish();
        } else {
          s->timeline->SetTime(start, false);
          s->timeline->GoTo(s->timeline->length);
        }
      }
    }
  }
  if (hasDuration && !done) {
    duration -= dt;
    if (duration < 0) Finish();
  }
}

void CEffectTask::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  if (event->tower == target) Finish();
}
