// Shows an animation, at a place or on a tower, and can fire when it ends.
// MATCH 0x56fefc _GLOBAL__sub_I_EffectTask.cpp
// MATCH 0x570a84 _ZN11CEffectTaskC2EP18SCompoundSpriteDefP14CWeaponFactory
// MATCH 0x570b44 _ZN11CEffectTaskC2EP11SSpriteInfoP14CWeaponFactory
// MATCH 0x570bfc _ZN11CEffectTaskD2Ev
// MATCH 0x570c68 _ZThn416_N11CEffectTaskD1Ev
// MATCH 0x570ce0 _ZN11CEffectTaskD0Ev
// MATCH 0x570d54 _ZThn416_N11CEffectTaskD0Ev
// MATCH 0x570dd4 _ZN11CEffectTask8SetPlaceE4Vec2
// MATCH 0x570de8 _ZNK11CEffectTask5CloneEv
// MATCH 0x570fa4 _ZN11CEffectTask4DrawEv
// MATCH 0x570fe8 _ZN11CEffectTask4FireEP6CBloon4Vec2S2_
// MATCH 0x571264 _ZN11CEffectTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0x5712ac _ZN11CEffectTask9SetSpriteEP11SSpriteInfo
// MATCH 0x5712dc _ZN11CEffectTask6FinishEv
// MATCH 0x571408 _ZN11CEffectTask6UpdateERKf
// MATCH 0x57151c _ZN11CEffectTask2OnEP18CTowerRemovedEventPb
// MATCH 0x57153c _ZThn416_N11CEffectTask2OnEP18CTowerRemovedEventPb
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "weapon_task.h"
#include "math_helper.h"
#include "tower_manager.h"

void PlaySound(int id);                       // 0x768c0c
Vec2 FromAngle(float degrees, float length);  // 0xca6524

CEffectTask::CEffectTask(SCompoundSpriteDef *def, CWeaponFactory *f)
    : CWeaponTask(f), sprite(0), duration(-1), place(0, 0), size(1), start(0), times(1), loops(false), 
      turns(false), atPlace(false), onTower(false), target(0), sound(-1) {
  sprite = new CCompoundSprite(Vec2(0, 0), def, 0);
}

CEffectTask::CEffectTask(SSpriteInfo *info, CWeaponFactory *f)
    : CWeaponTask(f), sprite(0), duration(-1), place(0, 0), size(1), start(0), times(1), loops(false), turns(false),
      atPlace(false), onTower(false), target(0), sound(-1) {
  sprite = new CSprite(0, 0, info, 0);
}

CEffectTask::~CEffectTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

void CEffectTask::SetPlace(Vec2 p) {
  atPlace = true;
  place = p;
}

inline void CEffectTask::SetSprite(SCompoundSpriteDef *def, Vec2 topLeft, Vec2 bottomRight) {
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
      t->sprite = new CCompoundSprite(Vec2(0, 0), 0, 0);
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

void CEffectTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  if (!sprite) return;
  if (atPlace) MoveTo(place);
  else MoveTo(at);
  sprite->UseMatrixOf(this);
  sprite->SetScale(Vec2(size, size));
  sprite->visible = true;
  if (turns) sprite->SetAngle(ToDegrees(direction.Angle()) + 90);
  PlaySound(sound);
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
    CBaseTower *t = atPlace ? tower : systems->towers->GetAt(at, true, false);
    if (t) {
      target = t;
      sprite->UseMatrixOf(t);
      sprite->MoveTo(Vec2(0, 0));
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
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    SetUp(child);
    systems->tasks->Add(child);
    Vec2 direction = FromAngle(sprite->angle - 90, 1);
    child->Fire(0, GetPosition(), direction);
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
  if (duration > 0 && !done) {
    duration -= dt;
    if (duration < 0) {
      duration = -1;
      Finish();
    }
  }
}

void CEffectTask::On(CTowerRemovedEvent *event, bool *stop) {
  if (event->tower == target) Finish();
}
