// Blastapopoulos: shoots at the most valuable towers and stuns them.
// MATCH 0x8ff990 _ZN18CStunTowersAbilityC2EP13BattleSystemsP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEE
// MATCH 0x8ffca0 _ZN18CStunTowersAbilityD2Ev
// MATCH 0x90000c _ZN18CStunTowersAbility6UpdateERKf
// MATCH 0x900104 _ZN18CStunTowersAbility13UpdateStunnedERKf
// MATCH 0x900294 _ZN18CStunTowersAbility11UpdateShotsERKf
// MATCH 0x9003e8 _ZN18CStunTowersAbility5ShootEv
// MATCH 0x900638 _ZN18CStunTowersAbility10DrawTowersEv
// MATCH 0x90069c _ZN18CStunTowersAbility4DrawEv
// MATCH 0x9006b8 _ZN18CStunTowersAbility4StunEP10CBaseTower
// MATCH 0x9008b0 _ZN18CStunTowersAbility11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x9009e8 _ZThn32_N18CStunTowersAbility11HandleEventEP18CTowerRemovedEventRb
// MATCH 0x9009f0 _ZN18CStunTowersAbility11HandleEventEP15CTowerSoldEventRb
// MATCH 0x9009f4 _ZThn48_N18CStunTowersAbility11HandleEventEP15CTowerSoldEventRb
// MATCH 0x900aec _ZNSt6__ndk16vectorIN18CStunTowersAbility4ShotENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// MATCH 0x8fff88 _ZThn32_N18CStunTowersAbilityD1Ev
// MATCH 0x8fff90 _ZThn48_N18CStunTowersAbilityD1Ev
// MATCH 0x8fff98 _ZN18CStunTowersAbilityD0Ev
// MATCH 0x8fffbc _ZThn32_N18CStunTowersAbilityD0Ev
// MATCH 0x8fffe4 _ZThn48_N18CStunTowersAbilityD0Ev
// MATCH 0x900a44 _ZN25CBloonStunProjectileEventD0Ev
#include "bloon_ability.h"
#include "profile.h"
#include "weapon_task.h"
#include "tower_manager.h"

const float kStunTime = 5;

CStunTowersAbility::CStunTowersAbility(BattleSystems *s, CBloon *b, unsigned t, int c, std::vector<float> d)
    : CBloonAbility(s, b, t), health(b->health), time(0), levels(c), level(0), delays(d) {
  CObserver<CTowerRemovedEvent>::Observe(s->events);
  CObserver<CTowerSoldEvent>::Observe(s->events);
  maxHealth = BossHealth(systems->profile->bossRound.Get(), b->GetTypeFlag());
  level = levels - levels * (health / maxHealth);
}

CStunTowersAbility::~CStunTowersAbility() {
  for (size_t i = 0; i < stunned.size(); ++i) End(stunned[i]);
}

void CStunTowersAbility::Update(const float &dt) {
  float h = Positive(bloon->health);
  int now = levels - levels * (h / maxHealth);
  if (level != now) level = now;
  if (now == levels) level = now - 1;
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
    if (stunned[i].tower->type != 0x8000000) stunned[i].tower->SetAngle(stunned[i].angle);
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
      PlaySound(0x31);
      i = shots.erase(i);
    } else {
      ++i;
    }
  }
}

void CStunTowersAbility::Shoot() {
  int round = systems->profile->bossRound.Get();
  std::vector<CBaseTower *> towers;
  systems->towers->GetByCost(towers);
  int n = round < 5 ? 1 : round < 10 ? 2 : 3;
  do {
    if (towers.size() == 0) break;
    if (n > 0 && !towers[0]->removed) {
      Shot shot;
      shot.tower = towers.at(0);
      shots.push_back(shot);
      systems->events->Send(
          new CBloonStunProjectileEvent(bloon, bloon->GetPosition(), shot.tower->GetPosition()));
      PlaySound(0x30);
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
  TowerModifier m;
  m.fireDelay = StatChange(100000, 0);
  m.cooldown = StatChange(100000, 0);
  AffectedTower t;
  t.tower = tower;
  t.modifier = tower->modifiers.Add(m, 1);
  t.left = kStunTime;
  t.angle = tower->angle;
  t.effect = new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonAbilitySprites/", "stun_fx.json", true), 0);
  t.effect->timeline->Loop(true);
  t.effect->MoveTo(tower->GetPosition());
  stunned.push_back(t);
}

void CStunTowersAbility::HandleEvent(CTowerRemovedEvent *event, bool &stop) {
  for (std::vector<AffectedTower>::iterator i = stunned.begin(); i != stunned.end(); ++i)
    if (i->tower == event->tower) {
      CCompoundSprite *effect = i->effect;
      event->tower->modifiers.Remove(1, i->modifier);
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
void CStunTowersAbility::HandleEvent(CTowerSoldEvent *event, bool &stop) { Shoot(); }
