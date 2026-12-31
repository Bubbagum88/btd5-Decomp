// Blastapopoulos: shoots at the most valuable towers and stuns them.
// MATCH 0x53ad54 _GLOBAL__sub_I_StunTowersAbility.cpp
// MATCH 0x53b8dc _ZN18CStunTowersAbilityC2EP19CGameSystemPointersP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEE
// MATCH 0x53baf0 _ZNSt6__ndk16vectorIN18CStunTowersAbility4ShotENS_9allocatorIS2_EEED2Ev
// MATCH 0x53bb08 _ZNSt6__ndk16vectorI13AffectedTowerNS_9allocatorIS1_EEED2Ev
// MATCH 0x53bb20 _ZNSt6__ndk16vectorIfNS_9allocatorIfEEED2Ev
// MATCH 0x53bb38 _ZN9ScopedPtrI15CCompoundSpriteED2Ev
// MATCH 0x53bb50 _ZN18CStunTowersAbilityD2Ev
// MATCH 0x53bcfc _ZThn32_N18CStunTowersAbilityD1Ev
// MATCH 0x53bd04 _ZThn48_N18CStunTowersAbilityD1Ev
// MATCH 0x53bd0c _ZN18CStunTowersAbilityD0Ev
// MATCH 0x53bd24 _ZThn32_N18CStunTowersAbilityD0Ev
// MATCH 0x53bd40 _ZThn48_N18CStunTowersAbilityD0Ev
// MATCH 0x53bd5c _ZN18CStunTowersAbility6UpdateERKf
// MATCH 0x53be58 _ZN18CStunTowersAbility13UpdateStunnedERKf
// MATCH 0x53bfbc _ZN18CStunTowersAbility11UpdateShotsERKf
// NEAR  0x53c104 _ZN18CStunTowersAbility5ShootEv
// MATCH 0x53c358 _ZN18CStunTowersAbility10DrawTowersEv
// MATCH 0x53c3b0 _ZN18CStunTowersAbility4DrawEv
// MATCH 0x53c3cc _ZN18CStunTowersAbility4StunEP10CBaseTower
// MATCH 0x53c648 _ZN18CStunTowersAbility2OnEP18CTowerRemovedEventPb
// MATCH 0x53c770 _ZThn32_N18CStunTowersAbility2OnEP18CTowerRemovedEventPb
// MATCH 0x53c778 _ZN18CStunTowersAbility2OnEP15CTowerSoldEventPb
// MATCH 0x53c77c _ZThn48_N18CStunTowersAbility2OnEP15CTowerSoldEventPb
// MATCH 0x53c784 _ZN9CObserverI15CTowerSoldEventE7ReceiveEP6IEventPb
// MATCH 0x53c7c4 _ZN9CObserverI15CTowerSoldEventE11ManagerGoneEv
// MATCH 0x53c7cc _ZN9CObserverI15CTowerSoldEventE2OnEPS0_
// MATCH 0x53c7d0 _ZN25CBloonStunProjectileEventD0Ev
// MATCH 0x53c7d4 _ZN9CObserverI15CTowerSoldEventED2Ev
// MATCH 0x53c810 _ZN9CObserverI15CTowerSoldEventED0Ev
// MATCH 0x53c84c _ZN9CObserverI15CTowerSoldEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "bloon_ability.h"
#include "weapon_task.h"
#include "tower_manager.h"

const float kStunTime = 5;

CStunTowersAbility::CStunTowersAbility(CGameSystemPointers *s, CBloon *b, unsigned t, int c, std::vector<float> d)
    : CBloonAbility(s, b, t), health(b->health), time(0), levels(c), level(0), delays(d) {
  CObserver<CTowerRemovedEvent>::Observe(s->events);
  CObserver<CTowerSoldEvent>::Observe(s->events);
  maxHealth = systems->boss->health;
  level = levels - health / maxHealth * levels;
}

CStunTowersAbility::~CStunTowersAbility() {
  for (size_t i = 0; i < stunned.size(); ++i) End(stunned[i]);
}

void CStunTowersAbility::Update(const float &dt) {
  float h = Positive(bloon->health);
  int now = levels - h / maxHealth * levels;
  if (level != now) level = now;
  if (level == levels) level = levels - 1;
  UpdateStunned(dt);
  UpdateShots(dt);
  time += dt;
  if (time >= delays.at(level)) {
    time = 0;
    Shoot();
  }
  if (sprite) {
    sprite->Update(dt);
    if (sprite->timeline->state == 0) sprite->visible = false;
  }
}

void CStunTowersAbility::UpdateStunned(const float &dt) {
  for (size_t i = 0; i < stunned.size(); ++i) {
    stunned[i].left -= dt;
    stunned[i].effect->MoveTo(stunned[i].tower->GetPosition());
    stunned[i].effect->Update(dt);
    if (stunned[i].tower->type != 1ul << 49) stunned[i].tower->SetAngle(stunned[i].angle);
  }
  for (std::vector<AffectedTower>::iterator i = stunned.begin(); i != stunned.end();) {
    if (i->left <= 0) {
      End(*i);
      i = stunned.erase(i);
    } else {
      ++i;
    }
  }
}

// A tower that is stunned already gets the full time again.
void CStunTowersAbility::UpdateShots(const float &dt) {
  for (std::vector<Shot>::iterator i = shots.begin(); i != shots.end();) {
    i->left -= dt;
    if (i->left <= 0) {
      bool isNew = true;
      for (size_t j = 0; j < stunned.size(); ++j)
        if (i->tower == stunned[j].tower) {
          stunned[j].left = kStunTime;
          isNew = false;
        }
      if (isNew) {
        Stun(i->tower);
        CBaseTower *tower = i->tower;
        if (!tower->made.empty())
          for (size_t j = 0; j < tower->made.size(); ++j) Stun(tower->made[j]);
      }
      PlaySound(0x1d);
      i = shots.erase(i);
    } else {
      ++i;
    }
  }
}

void CStunTowersAbility::Shoot() {
  int round = systems->boss->level;
  std::vector<CBaseTower *> towers;
  systems->towers->GetByCost(towers);
  int n = round < 5 ? 1 : round < 10 ? 2 : 3;
  do {
    if (towers.size() == 0) break;
    if (n > 0 && !towers[0]->removed) {
      Shot shot;
      shot.tower = towers.at(0);
      shots.push_back(shot);
      systems->events->Send(new CBloonStunProjectileEvent(bloon, bloon->GetPosition(), shot.tower->GetPosition()));
      PlaySound(0x1c);
      --n;
    }
    towers.erase(towers.begin());
  } while (n > 0);
}

void CStunTowersAbility::DrawTowers() {
  for (size_t i = 0; i < stunned.size(); ++i) stunned[i].effect->Draw(1);
}
void CStunTowersAbility::Draw() {
  if (sprite) sprite->Draw(1);
}

void CStunTowersAbility::Stun(CBaseTower *tower) {
  CTowerStatModifier m;
  m.fireDelay = StatChange(100000, 0);
  m.cooldown = StatChange(100000, 0);
  AffectedTower t;
  t.tower = tower;
  t.modifier = tower->modifiers.Add(m, 1);
  t.left = kStunTime;
  t.angle = tower->angle;
  t.effect = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "stun_fx.json", true), 0);
  t.effect->timeline->Loop(true);
  t.effect->MoveTo(tower->GetPosition());
  stunned.push_back(t);
}

void CStunTowersAbility::On(CTowerRemovedEvent *event, bool *stop) {
  for (std::vector<AffectedTower>::iterator i = stunned.begin(); i != stunned.end(); ++i)
    if (i->tower == event->tower) {
      int id = i->modifier;
      CCompoundSprite *effect = i->effect;
      event->tower->modifiers.Remove(1, id);
      effect->UseMatrixOf(0);
      delete effect;
      stunned.erase(i);
      break;
    }
  for (std::vector<Shot>::iterator i = shots.begin(); i != shots.end(); ++i)
    if (i->tower == event->tower) {
      shots.erase(i);
      break;
    }
}

// Selling a tower brings the next shots at once.
void CStunTowersAbility::On(CTowerSoldEvent *event, bool *stop) { Shoot(); }
