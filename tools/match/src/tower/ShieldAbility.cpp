// Dreadbloon: a shield takes the damage. A part of it comes back when the boss reaches the next level
// of its ability, and from boss level 11 on also every 28 to 37 seconds.
// MATCH 0x534348 _GLOBAL__sub_I_ShieldAbility.cpp
// MATCH 0x534ed0 _ZN14CShieldAbilityC2EP13BattleSystemsP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEE
// MATCH 0x536394 _ZN14CShieldAbilityD2Ev
// MATCH 0x53645c _ZThn32_N14CShieldAbilityD1Ev
// MATCH 0x536464 _ZThn48_N14CShieldAbilityD1Ev
// MATCH 0x53646c _ZN14CShieldAbilityD0Ev
// MATCH 0x536484 _ZThn32_N14CShieldAbilityD0Ev
// MATCH 0x5364a0 _ZThn48_N14CShieldAbilityD0Ev
// MATCH 0x5364bc _ZN14CShieldAbility6UpdateERKf
// MATCH 0x536c00 _ZN14CShieldAbility11UpdateLevelEv
// MATCH 0x536dec _ZN14CShieldAbility11QueuePiecesEv
// MATCH 0x5371b0 _ZN14CShieldAbility12UpdatePiecesERKf
// MATCH 0x537370 _ZN14CShieldAbility11UpdateStartERKf
// MATCH 0x5374c4 _ZN14CShieldAbility2OnEP18CBloonDamagedEventPb
// MATCH 0x537810 _ZThn32_N14CShieldAbility2OnEP18CBloonDamagedEventPb
// MATCH 0x537818 _ZN14CShieldAbility2OnEP16CBloonSparkEventPb
// MATCH 0x537864 _ZThn48_N14CShieldAbility2OnEP16CBloonSparkEventPb
// MATCH 0x5378b4 _ZN14CShieldAbility10DrawTowersEv
// MATCH 0x5378c8 _ZN14CShieldAbility4DrawEv
// MATCH 0x5378cc _ZN9CObserverI18CBloonDamagedEventE7ReceiveEP6IEventPb
// MATCH 0x53790c _ZN9CObserverI18CBloonDamagedEventE11ManagerGoneEv
// MATCH 0x537914 _ZN9CObserverI18CBloonDamagedEventE2OnEPS0_
// MATCH 0x537918 _ZN9CObserverI16CBloonSparkEventE7ReceiveEP6IEventPb
// MATCH 0x537958 _ZN9CObserverI16CBloonSparkEventE11ManagerGoneEv
// MATCH 0x537960 _ZN9CObserverI16CBloonSparkEventE2OnEPS0_
// MATCH 0x537964 _ZN10MaskedCopyIfEC2Ev
// MATCH 0x537b34 _ZN9CObserverI18CBloonDamagedEventED2Ev
// MATCH 0x537b70 _ZN9CObserverI18CBloonDamagedEventED0Ev
// MATCH 0x537bac _ZN9CObserverI18CBloonDamagedEventE2OnEPS0_Pb
// MATCH 0x537bb8 _ZN9CObserverI16CBloonSparkEventED2Ev
// MATCH 0x537bf4 _ZN9CObserverI16CBloonSparkEventED0Ev
// MATCH 0x537c30 _ZN9CObserverI16CBloonSparkEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/sound_names.h"
#include "bloon_ability.h"
#include "bloon_manager.h"
#include "weapon_task.h"
#include <stdlib.h>

static const float kGrowTime = 3;

CShieldAbility::CShieldAbility(BattleSystems *s, CBloon *b, unsigned t, int c, std::vector<float> v)
    : CBloonAbility(s, b, t), health(b->health), levels(c), growTime(-1), nextGrow(0), breakTime(0),
      maxShield(0), shield(0), target(0), damageTaken(1), shares(v), starting(true), startTime(3), startPiece(-1) {
  CObserver<CBloonDamagedEvent>::Observe(s->events);
  CObserver<CBloonSparkEvent>::Observe(s->events);
  maxHealth = systems->boss->health;
  level = (-health / maxHealth) * levels + levels;
  bossLevel = systems->boss->round;
  if (bossLevel < 10)
    maxShield.Set(bossLevel * 100);
  else
    maxShield.Set(bossLevel * bossLevel * 10);
  shield = maxShield.Get();
  nextGrow = rand() % 10 + 25;

  armour = new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour.json", true), 0);
  armour->timeline->state = 0;
  armour->UseMatrixOf(bloon);
  armour->visible = false;
  pieces.push_back(new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_01.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_02.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_03.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      Vec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_04.json", true), 0));
  for (size_t i = 0; i < pieces.size(); ++i) {
    pieces[i]->timeline->state = 0;
    pieces.at(i)->UseMatrixOf(bloon);
  }

  growing = new CBossShieldEmitter(systems, 0.05f, 100, 0.5f, 150, 1, 7, true);
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_01"));
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_02"));
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_03"));
  growing->UseMatrixOf(bloon);
  growing->on = false;
  breaking = new CBossShieldEmitter(systems, 0.05f, 30, 0.5f, 150, 1, 4, false);
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_01"));
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_02"));
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_03"));
  breaking->UseMatrixOf(bloon);
  breaking->on = false;
}

CShieldAbility::~CShieldAbility() {}

inline void ApplyAnyway(CBloon *bloon, CStatusEffect *effect) { bloon->ApplyStatus(effect, true); }

inline void CShieldAbility::ShowArmour(float part) {
  armour->timeline->SetTime(part * armour->timeline->length, false);
  armour->Show(part > 0);
}

// The bloon takes no damage while it has a shield or grows one.
void CShieldAbility::Update(const float &dt) {
  if (bloon->damageTaken > 0) damageTaken = bloon->damageTaken;
  if (shield.Get() > 0 || growTime > 0)
    bloon->damageTaken = 0;
  else
    bloon->SetDamageTaken(damageTaken);
  UpdateLevel();
  if (growTime > 0) {
    growTime -= dt;
    float part = growTime / -kGrowTime + 1;
    shield = target.Get() * part;
    if (growTime < 0) {
      growTime = 0;
      shield = target.Get();
      growing->on = false;
    }
  } else if (!starting) {
    float part = shield.Get() / maxShield.Get();
    ShowArmour(part);
  }
  if (nextGrow > 0 && bossLevel > 10) {
    nextGrow -= dt;
    if (nextGrow <= 0) {
      nextGrow = rand() % 10 + 28.0f;
      growTime = kGrowTime;
      target = shares[level] * maxShield.Get();
      target += shield.Get();
      if (target.Get() >= maxShield.Get()) target = maxShield.Get();
      QueuePieces();
      CStatusEffect *still = new CModifySpeedStatusEffect(kPermafrost, 0, kGrowTime, 1);
      ApplyAnyway(bloon, still);
      C_GameSFXManager::PlayKnown(0x19);
    }
  }
  UpdatePieces(dt);
  growing->MoveTo(bloon->GetPosition());
  growing->Update(dt);
  breaking->MoveTo(bloon->GetPosition());
  breaking->Update(dt);
  breakTime -= dt;
  if (breakTime <= 0) breaking->on = false;
  UpdateStart(dt);
}

// At a new level the whole shield comes back. The bloon stands still while it grows.
void CShieldAbility::UpdateLevel() {
  int now = (-fmaxf(bloon->health, 0) / maxHealth) * levels + levels;
  if (level != now) {
    level = now;
    growTime = kGrowTime;
    target = maxShield.Get();
    nextGrow = rand() % 10 + 28.0f;
    CStatusEffect *still = new CModifySpeedStatusEffect(kPermafrost, 0, kGrowTime, 1);
    ApplyAnyway(bloon, still);
    C_GameSFXManager::PlayKnown(0x19);
    QueuePieces();
    growing->on = true;
  }
  if (level == levels) level = levels - 1;
}

void CShieldAbility::QueuePieces() {
  float from = shield.Get() / maxShield.Get();
  float to = target.Get() / maxShield.Get();
  queue.clear();
  for (int i = 0; i < 4; ++i)
    if (from < (i + 1) * 0.25f && to >= (i + 1) * 0.25f) queue.push_back(i);
  if (!queue.empty()) {
    pieces.at(queue[0])->timeline->SetTime(0, false);
    pieces.at(queue[0])->timeline->Play(true);
  }
}

void CShieldAbility::UpdatePieces(const float &dt) {
  for (size_t i = 0; i < pieces.size(); ++i) {
    pieces[i]->Update(dt);
    CCompoundSprite *p = pieces.at(i);
    p->visible = p->timeline->IsPlaying();
  }
  if (!queue.empty()) {
    int i = queue.at(0);
    if (!pieces.at(i)->timeline->IsPlaying()) {
      armour->timeline->SetTime((i + 1) * 0.25f * armour->timeline->length, false);
      armour->visible = true;
      queue.erase(queue.begin());
      if (!queue.empty()) {
        pieces.at(queue[0])->timeline->SetTime(0, false);
        pieces.at(queue[0])->timeline->Play(true);
      }
    }
  }
}

// Shows the pieces one after another when the boss appears.
void CShieldAbility::UpdateStart(const float &dt) {
  startTime -= dt;
  if (startTime <= 0 && starting) {
    if (startPiece == -1) {
      startPiece = 0;
      pieces[0]->timeline->Play(true);
      armour->visible = false;
      C_GameSFXManager::PlayKnown(0x1a);
    } else if (!pieces[startPiece]->timeline->IsPlaying()) {
      float part = shield.Get() / maxShield.Get();
      if (part >= (startPiece + 1) * 0.25) {
        ++startPiece;
        if (startPiece < 4) {
          pieces[startPiece]->timeline->Play(true);
          armour->visible = true;
          armour->timeline->SetTime(armour->timeline->length * (startPiece * 0.25f), false);
          return;
        }
      }
      starting = false;
    }
  }
}

// What is left of the damage when the shield breaks goes to the bloon.
void CShieldAbility::On(CBloonDamagedEvent *event, bool *stop) {
  if (shield.Get() <= 0 || growTime > 0) {
    if (!event->unshielded) C_GameSFXManager::PlayKnown(4);
  } else {
    C_GameSFXManager::PlayKnown(5);
    float before = shield.Get() / maxShield.Get();
    float damage = event->damage * damageTaken;
    shield = shield.Get() - damage;
    if (shield.Get() <= 0) {
      bloon->damageTaken = 1;
      if (shield.Get() < 0) bloon->TakeDamage(-shield.Get(), 0, false);
      bloon->SetDamageTaken(damageTaken);
      shield = 0;
    }
    float after = shield.Get() / maxShield.Get();
    if (!starting) {
      if ((before > 0.75f && after <= 0.75f) || (before > 0.5f && after <= 0.5f) ||
          (before > 0.25f && (after <= 0.25f || after == 0)) || after == 0) {
        breaking->on = true;
        breakTime = 0.5f;
        C_GameSFXManager::PlayKnown(0x1b);
      }
    }
  }
}

void CShieldAbility::On(CBloonSparkEvent *event, bool *stop) {
  if (shield.Get() <= 0) systems->bloons->effects->AddSpark(event->at, event->angle);
}

void CShieldAbility::DrawTowers() { armour->Draw(1); }
void CShieldAbility::Draw() {}
