// Dreadbloon: a shield takes the damage. A part of it comes back when the boss reaches the next level
// of its ability, and from boss level 11 on also every 28 to 37 seconds.
// MATCH 0x8fb5f4 _ZN14CShieldAbilityC2EP13BattleSystemsP6CBloonjiNSt6__ndk16vectorIfNS4_9allocatorIfEEEE
// MATCH 0x8fcc0c _ZN14CShieldAbilityD2Ev
// MATCH 0x8fcd4c _ZThn32_N14CShieldAbilityD1Ev
// MATCH 0x8fcd54 _ZThn48_N14CShieldAbilityD1Ev
// MATCH 0x8fcd5c _ZN14CShieldAbilityD0Ev
// MATCH 0x8fcd80 _ZThn32_N14CShieldAbilityD0Ev
// MATCH 0x8fcda8 _ZThn48_N14CShieldAbilityD0Ev
// NEAR  0x8fcdd0 _ZN14CShieldAbility6UpdateERKf
// MATCH 0x8fd508 _ZN14CShieldAbility11UpdateLevelEv
// MATCH 0x8fd708 _ZN14CShieldAbility11QueuePiecesEv
// MATCH 0x8fd93c _ZN14CShieldAbility12UpdatePiecesERKf
// MATCH 0x8fdb30 _ZN14CShieldAbility11UpdateStartERKf
// MATCH 0x8fdc78 _ZN14CShieldAbility11HandleEventEP18CBloonDamagedEventRb
// MATCH 0x8fdfc0 _ZThn32_N14CShieldAbility11HandleEventEP18CBloonDamagedEventRb
// MATCH 0x8fdfc8 _ZN14CShieldAbility11HandleEventEP16CBloonSparkEventRb
// MATCH 0x8fe018 _ZThn48_N14CShieldAbility11HandleEventEP16CBloonSparkEventRb
// MATCH 0x8fe06c _ZN14CShieldAbility10DrawTowersEv
// MATCH 0x8fe080 _ZN14CShieldAbility4DrawEv
// MATCH 0x6f3d80 _ZNSt6__ndk16vectorIP11SSpriteInfoNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
#include "bloon_ability.h"
#include "bloon_manager.h"
#include "profile.h"
#include "weapon_task.h"
#include <stdlib.h>

static const float kGrowTime = 3;

CShieldAbility::CShieldAbility(BattleSystems *s, CBloon *b, unsigned t, int c, std::vector<float> v)
    : CBloonAbility(s, b, t), health(b->health), levels(c), growTime(-1), nextGrow(0), breakTime(0),
      damageTaken(1), shares(v), starting(true), startTime(3), startPiece(-1) {
  CObserver<CBloonDamagedEvent>::Observe(s->events);
  CObserver<CBloonSparkEvent>::Observe(s->events);
  maxHealth = BossHealth(systems->profile->bossRound.Get(), b->GetTypeFlag());
  level = levels - levels * (health / maxHealth);
  bossLevel = systems->profile->bossRound.Get();
  if (bossLevel < 10)
    maxShield = bossLevel * 100;
  else
    maxShield = bossLevel * bossLevel * 10;
  shield = maxShield.Get();
  nextGrow = rand() % 10 + 25;

  armour = new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour.json", true), 0);
  armour->timeline->state = 0;
  armour->UseMatrixOf(bloon);
  armour->visible = false;
  pieces.push_back(new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_01.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_02.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_03.json", true), 0));
  pieces.push_back(new CCompoundSprite(
      CVec2(0, 0), systems->textures->GetCompoundSprite("Assets/JSON/BloonSprites/", "dreadbloon_armour_on_04.json", true), 0));
  for (size_t i = 0; i < pieces.size(); ++i) {
    pieces[i]->timeline->state = 0;
    pieces.at(i)->UseMatrixOf(bloon);
  }

  growing = new CBossEmitter(systems, 0.05f, 100, 0.5f, 150, 1, 7, true);
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_01"));
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_02"));
  growing->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_03"));
  growing->UseMatrixOf(bloon);
  growing->on = false;
  breaking = new CBossEmitter(systems, 0.05f, 30, 0.5f, 150, 1, 4, false);
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_01"));
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_02"));
  breaking->AddSprite(systems->textures->GetSpriteInfoPtr("dreadbloon_sheet", "dreadbloon_rock_particle_03"));
  breaking->UseMatrixOf(bloon);
  breaking->on = false;
}

CShieldAbility::~CShieldAbility() {}

inline void CShieldAbility::ShowArmour(float part) {
  armour->timeline->SetTime(part * armour->timeline->length, false);
  armour->visible = part > 0;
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
      nextGrow = rand() % 10 + 28;
      growTime = kGrowTime;
      target = shares[level] * maxShield.Get();
      target += shield.Get();
      if (target.Get() >= maxShield.Get()) target = maxShield.Get();
      QueuePieces();
      CStatusEffect *still = new CModifySpeedStatusEffect(kPermafrost, 0, kGrowTime, 1);
    bloon->ApplyStatus(still, true);
      PlaySound(0x2d);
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
  float h = Positive(bloon->health);
  int now = levels - levels * (h / maxHealth);
  if (level != now) {
    level = now;
    growTime = kGrowTime;
    target = maxShield.Get();
    nextGrow = rand() % 10 + 28;
    CStatusEffect *still = new CModifySpeedStatusEffect(kPermafrost, 0, kGrowTime, 1);
    bloon->ApplyStatus(still, true);
    PlaySound(0x2d);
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
      PlaySound(0x2e);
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
void CShieldAbility::HandleEvent(CBloonDamagedEvent *event, bool &stop) {
  if (shield.Get() <= 0 || growTime > 0) {
    if (!event->unshielded) PlaySound(4);
  } else {
    PlaySound(5);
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
        PlaySound(0x2f);
      }
    }
  }
}

void CShieldAbility::HandleEvent(CBloonSparkEvent *event, bool &stop) {
  if (shield.Get() <= 0) systems->bloons->effects->AddSpark(event->at, event->angle);
}

void CShieldAbility::DrawTowers() { armour->Draw(1); }
void CShieldAbility::Draw() {}
