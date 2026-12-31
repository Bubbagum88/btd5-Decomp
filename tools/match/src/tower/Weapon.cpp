// A weapon of a tower: when it fires, its ammunition, its bank.
// MATCH 0x5305f4 _GLOBAL__sub_I_Weapon.cpp
// MATCH 0x530b38 _ZN7CWeaponC2EP13BattleSystemsP14CWeaponFactory
// MATCH 0x530cb4 _ZNSt6__ndk13mapIj18CTowerStatModifierNS_4lessIjEENS_9allocatorINS_4pairIKjS1_EEEEED2Ev
// MATCH 0x530cbc _ZNSt6__ndk110__list_impIP11CWeaponTaskNS_9allocatorIS2_EEED2Ev
// MATCH 0x530d18 _ZN7CWeaponD2Ev
// MATCH 0x530ed8 _ZThn16_N7CWeaponD1Ev
// MATCH 0x530ee0 _ZThn32_N7CWeaponD1Ev
// MATCH 0x530ee8 _ZN7CWeaponD0Ev
// MATCH 0x530f00 _ZThn16_N7CWeaponD0Ev
// MATCH 0x530f1c _ZThn32_N7CWeaponD0Ev
// MATCH 0x530f38 _ZN7CWeapon2OnEP18CRoundStartedEventPb
// MATCH 0x530fc0 _ZN7CWeapon13ResetCooldownEv
// MATCH 0x530ffc _ZN7CWeapon2OnEP16CRoundEndedEventPb
// MATCH 0x5310cc _ZThn16_N7CWeapon2OnEP16CRoundEndedEventPb
// MATCH 0x5310d4 _ZN7CWeapon2OnEP18CTowerSpawnedEventPb
// MATCH 0x531160 _ZThn32_N7CWeapon2OnEP18CTowerSpawnedEventPb
// MATCH 0x5311ec _ZN7CWeapon8SetTowerEP10CBaseTowerb
// MATCH 0x531300 _ZN7CWeapon15ForgetAnnouncedEv
// MATCH 0x531308 _ZN7CWeapon8AnnounceEv
// MATCH 0x531380 _ZNK7CWeapon8GetTowerEv
// MATCH 0x531388 _ZN7CWeapon11AimAtTargetEv
// MATCH 0x531474 _ZN7CWeapon6UpdateERKf
// MATCH 0x531730 _ZN7CWeapon11StartReloadEv
// MATCH 0x53181c _ZN7CWeapon12UpdateSpriteERKf
// MATCH 0x5318fc _ZN7CWeapon7CanFireEP6CBloon
// MATCH 0x531b54 _ZN7CWeapon10PlaySpriteEv
// MATCH 0x531c00 _ZN7CWeapon4DrawEv
// MATCH 0x531d44 _ZN7CWeapon9DrawRangeEv
// MATCH 0x531f48 _ZN7CWeapon7AddTaskEP11CWeaponTask
// MATCH 0x531f8c _ZN7CWeapon8GetTasksEiRNSt6__ndk16vectorIP11CWeaponTaskNS0_9allocatorIS3_EEEE
// MATCH 0x5320c8 _ZN7CWeapon10RemoveTaskEP11CWeaponTask
// MATCH 0x532124 _ZN7CWeapon13EnableSubtaskEj
// MATCH 0x53215c _ZN7CWeapon14DisableSubtaskEj
// MATCH 0x532194 _ZNK7CWeapon9GetMuzzleEv
// MATCH 0x532240 _ZN7CWeapon11AddModifierEiRK18CTowerStatModifier
// MATCH 0x53228c _ZN7CWeapon4FireEv
// MATCH 0x5328a8 _ZN7CWeapon15RollMonkeyMoneyEv
// MATCH 0x532970 _ZN7CWeapon9AddToBankEi
// MATCH 0x53298c _ZN7CWeapon7PayBankEv
// MATCH 0x532a04 _ZN7CWeapon9SetSpriteEP15CCompoundSprite
// MATCH 0x532b90 _ZNK7CWeapon5CloneEv
// MATCH 0x532e10 _ZN28CTowerAddedManualWeaponEventD0Ev
// MATCH 0x532e14 _ZNSt6__ndk16vectorINS_3mapIj18CTowerStatModifierNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEEENS5_ISA_EEEC2ERKSC_
// MATCH 0x532edc _ZNSt6__ndk113__vector_baseINS_3mapIj18CTowerStatModifierNS_4lessIjEENS_9allocatorINS_4pairIKjS2_EEEEEENS5_ISA_EEED2Ev
// MATCH 0x532f4c _ZN25SFiredSpecialAbilityEventD0Ev
// MATCH 0x532f50 _ZN15CGiveMoneyEventD0Ev
// MATCH 0x532f54 _ZN9CObserverI16CRoundEndedEventED2Ev
// MATCH 0x532f90 _ZN9CObserverI16CRoundEndedEventED0Ev
// MATCH 0x532fcc _ZN9CObserverI16CRoundEndedEventE2OnEPS0_Pb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "weapon_task.h"
#include "debug_circle.h"
#include "math_helper.h"
#include <algorithm>

CWeapon::CWeapon(BattleSystems *s, CWeaponFactory *f)
    : systems(s), factory(f), automatic(false), tower(0), state(kReady), activeTime(0), mostTasks(-1), target(0),
      direction(0, -1), halfArc(0), hasTarget(false), alongTower(false), turnsSprite(true), needsTarget(true),
      manual(false), announced(false), reloadsEachRound(false), mostAmmo(-1), ammo(0), sprite(0),
      animatesParts(false), playing(false), keepsFrame(false), drawnEmpty(true), muzzleAngle(0), aimsItself(false),
      firesInRounds(false), mostShots(0), shotsOut(0), firesByRounds(false), roundsBetween(0), roundsWaited(0),
      bankSize(0), bank(0), interest(0), monkeyMoney(0), drops(-1), leastDrop(0), mostDrop(0), tiers(0),
      startsCooling(false), fireDelay(0), cooldown(0), goesWhenEmpty(false), canTargetHidden(false),
      showsRange(true), sharesRanges(false), heldModes(0), cost(0), slot(0), def(0) {}

CWeapon::~CWeapon() {
  for (std::list<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) (*i)->SetWeapon(0);
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
}

// All shots in one round, evenly spread.
static inline float CooldownForRound(CRoundManager *rounds, int shots) {
  return rounds->length == 0 ? 0 : rounds->length / shots;
}

void CWeapon::On(CRoundStartedEvent *event, bool *stop) {
  if (reloadsEachRound) {
    ammo = mostAmmo;
    cooldown = CooldownForRound(systems->rounds, mostAmmo);
    ResetCooldown();
  }
}

void CWeapon::ResetCooldown() {
  state = kCooling;
  activeTime = 0;
  if (tower) tower->WeaponCools(tower->GetSlot(this));
}

void CWeapon::On(CRoundEndedEvent *event, bool *stop) {
  target = 0;
  bank = std::min(unsigned(bank * interest), bankSize);
  if (firesByRounds && automatic && state == kReady && ++roundsWaited >= roundsBetween) {
    CanFire(0);
    if (state == kFiring) {
      Fire();
      ResetCooldown();
    }
    roundsWaited = 0;
  }
}

void CWeapon::On(CTowerSpawnedEvent *event, bool *stop) {
  if (reloadsEachRound && systems->rounds->playing && tower == event->tower) {
    ammo = mostAmmo;
    cooldown = CooldownForRound(systems->rounds, mostAmmo);
    ResetCooldown();
  }
}

void CWeapon::SetTower(CBaseTower *t, bool observe) {
  if (observe) {
    CObserver<CRoundStartedEvent>::Observe(systems->events);
    CObserver<CRoundEndedEvent>::Observe(systems->events);
    if (reloadsEachRound) CObserver<CTowerSpawnedEvent>::Observe(systems->events);
  }
  tower = t;
  if (t) factory = systems->weapons[t->player];
  announced = false;
}

void CWeapon::ForgetAnnounced() { announced = false; }

void CWeapon::Announce() {
  if (!tower->isPreview && manual && !announced) {
    systems->events->Send(new CTowerAddedManualWeaponEvent(tower, this));
    announced = true;
  }
}

// Not quite its start, so that it doesn't count as over.
static inline void ToStart(CSpriteTimeline *t) { t->SetTime(0.0001f, false); }

static inline float Degrees(const Vec2 &v) { return v.Angle() * 180.0f / 3.1415927f + 90.0f; }

CBaseTower *CWeapon::GetTower() const { return tower; }

void CWeapon::AimAtTarget() {
  if (target) {
    direction = target->GetPosition() - tower->GetPosition();
    if (tower->turns && !aimsItself && tower->targetMode != 0x40) tower->SetAngle(Degrees(direction));
  }
}

bool CWeapon::Update(const float &dt) {
  if (manual && !systems->rounds->playing) return false;
  if (startsCooling && !systems->rounds->playing) return false;
  bool fired = false;
  switch (state) {
  case kReady:
    if (automatic && !IsHeld() && !manual && !firesByRounds) CanFire(target);
    break;
  case kFiring:
    activeTime += dt;
    AimAtTarget();
    if (activeTime >= tower->GetModifiers().GetFireDelay(fireDelay)) {
      Fire();
      ResetCooldown();
      fired = true;
    }
    break;
  case kCooling:
    activeTime += dt;
    if (GetCooldown() - activeTime <= 0) {
      if (manual || !automatic || IsHeld() || !CanFire(target) || firesByRounds) StartReload();
    }
    break;
  }
  if (sprite) UpdateSprite(dt);
  return fired;
}

void CWeapon::StartReload() {
  state = kReady;
  activeTime = 0;
  if (tower) tower->WeaponReady(tower->GetSlot(this));
  if (sprite && sprite->timeline) {
    CSpriteTimeline *t = sprite->timeline;
    ToStart(t);
    t->state = 0;
    if (animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator end = parts.end(), i = parts.begin(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) {
            ToStart(t);
            t->state = 0;
          }
        }
      }
    }
    playing = false;
  }
}

void CWeapon::UpdateSprite(const float &dt) {
  if (sprite) {
    sprite->Update(dt);
    CSpriteTimeline *t = sprite->timeline;
    if (t && t->state == 0 && playing) {
      if (sprite && !keepsFrame) {
        ToStart(t);
        if (animatesParts) {
          std::vector<CSprite *> &parts = sprite->parts;
          for (std::vector<CSprite *>::iterator end = parts.end(), i = parts.begin(); i != end; ++i) {
            if ((*i)->kind == 2) {
              CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
              if (t) ToStart(t);
            }
          }
        }
      }
      playing = false;
    }
  }
}

bool CWeapon::CanFire(CBloon *b) {
  if (((target && !target->popped) || !needsTarget || (firesInRounds && systems->rounds->playing)) &&
      (mostAmmo < 0 || ammo != 0)) {
  if (tower) tower->WeaponFires(tower->GetSlot(this));
  PlaySprite();
  state = kFiring;
  activeTime = 0;
  AimAtTarget();
  return true;
  }
  if (ammo == 0 && goesWhenEmpty) tower->GetSlot(this)->SetEnabled(false);
  return false;
}

void CWeapon::PlaySprite() {
  if (sprite && sprite->timeline) {
    sprite->timeline->GoTo(sprite->timeline->length - 0.0001f);
    if (animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator end = parts.end(), i = parts.begin(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) t->GoTo(t->length - 0.0001f);
        }
      }
    }
    playing = true;
  }
}

void CWeapon::Draw() {
  if (sprite) {
    sprite->MoveTo(tower->GetPosition() + spriteOffset);
    if (turnsSprite) {
      if (aimsItself && target && showsRange) sprite->SetAngle(direction.Angle() * 180.0f / 3.1415927f + 90.0f);
      else sprite->SetAngle(tower->angle);
    }
    if (drawnEmpty || sprite->timeline->state || !IsEmpty()) sprite->Draw(1);
  }
}

void CWeapon::DrawRange() {
  static CDebugCircle *circle = new CDebugCircle(Vec2(0, 0), 1, CColour(0xff, 0xff, 0xff, 0x80), 360);
  float range = GetTargetRange();
  if (tower && tower->showsRange && !manual) {
    if (tower->shownRange.used) range = tower->GetModifiers().GetTargetRange(float(tower->shownRange.value));
    circle->SetColour(CColour(tower->rangeColour));
    circle->MoveTo(tower->GetPosition());
    circle->SetRadius(range);
    circle->Draw(1);
    circle->SetRadius(range - 0.85f);
    circle->Draw(1);
  }
}

void CWeapon::AddTask(CWeaponTask *task) { tasks.push_back(task); }

void CWeapon::GetTasks(int kind, std::vector<CWeaponTask *> &out) {
  for (std::list<CWeaponTask *>::iterator i = tasks.begin(); i != tasks.end(); ++i) {
    if (*i && (*i)->kind == kind) out.push_back(*i);
  }
}

void CWeapon::RemoveTask(CWeaponTask *task) {
  std::list<CWeaponTask *>::iterator i = std::find(tasks.begin(), tasks.end(), task);
  if (i != tasks.end()) tasks.erase(i);
}

void CWeapon::EnableSubtask(unsigned id) { enabled.Remove(1, FilterRule(1, 1UL << id, 1)); }

void CWeapon::DisableSubtask(unsigned id) { enabled.Add(1, FilterRule(1, 1UL << id, 1)); }

Vec2 CWeapon::GetMuzzle() const {
  Vec2 v = muzzle;
  float a = muzzleAngle;
  if (sprite) a += sprite->angle * 3.1415927f / 180.0f;
  v.SetAngle(a);
  return v + tower->GetPosition();
}

void CWeapon::AddModifier(int every, const CTowerStatModifier &m) { everyNth[every] = m; }

void CWeapon::Fire() {
  if ((mostTasks < 0 || tasks.size() < mostTasks) && (!mostShots || shotsOut < mostShots)) {
    CModifierStack modifiers = tower->modifiers;
    for (std::map<unsigned, CTowerStatModifier>::iterator i = everyNth.begin(); i != everyNth.end(); ++i)
      if (shotsOut % i->first == 0) modifiers.Add(i->second, 0);
    ++shotsOut;
    if (ammo > 0) --ammo;
    std::vector<CWeaponTask *> children;
    CWeaponTaskManager *manager = systems->tasks;
    factory->GetTasks(this, children);
    std::vector<CWeaponTask *>::iterator i = children.begin(), end = children.end();
    if (manual) systems->events->Send(new SFiredSpecialAbilityEvent(type));
    for (; i != end; ++i) {
      CWeaponTask *t = *i;
      t->SetWeapon(this);
      t->SetTower(tower);
      if (camo.set) t->canTargetCamo = camo.value;
      else {
        bool any = tower->CanTargetCamo();
        t->canTargetCamo = any;
      }
      t->modifiers = modifiers;
      t->modifiers.Prepare();
      t->canTargetCamo = t->modifiers.CanTargetCamo(t->canTargetCamo);
      manager->Add(t);
      Vec2 at = tower->GetMuzzle();
      Vec2 d = direction;
      if (alongTower) {
        d = Vec2(1, 0);
        d.SetAngle(ToRadians(tower->angle - 90));
      } else if (tower->targetMode & 0xc0) {
        if (tower->firesFromTarget || hasTarget) at = tower->GetAim();
        d = tower->GetAim() - tower->GetPosition();
      } else if (target) {
        if (tower->firesFromTarget || hasTarget) at = target->GetPosition();
        d = target->GetPosition() - tower->GetMuzzle();
        if (tower->type == 0x8000) {
          switch (tower->targetMode) {
            case 1: case 2: case 4: case 8:
              tower->SetTrackPlace(target->GetPosition());
          }
        }
      } else {
        if (tower->type == 0x8000) {
          switch (tower->targetMode) {
            case 1: case 2: case 4: case 8:
              at = tower->GetTrackPlace();
              d = tower->GetTrackPlace() - tower->GetPosition();
          }
        }
      }
      if ((muzzle.x != 0 || muzzle.y != 0) && sprite) {
        at = GetMuzzle();
        if (target) {
          d = target->GetPosition() - at;
          if (aimsItself) direction = d;
        }
      }
      t->Fire(target, at, d);
    }
  }
}

unsigned CWeapon::RollMonkeyMoney() {
  unsigned n = Lerp(leastDrop, mostDrop, tower->NextRandomUnit());
  if (drops > 0) {
    n = drops == 1 ? monkeyMoney : monkeyMoney / drops + rand() % 5;
    --drops;
  }
  n = std::min(n, monkeyMoney);
  monkeyMoney -= n;
  return n;
}

void CWeapon::AddToBank(int money) {
  bank += money;
  if (bank > bankSize) bank = bankSize;
}

void CWeapon::PayBank() {
  if (bank) {
    unsigned long type = tower ? tower->GetType() : 0;
    systems->events->Send(new CGiveMoneyEvent(bank, type, true));
    bank = 0;
  }
}

void CWeapon::SetSprite(CCompoundSprite *s) {
  sprite = s;
  CSpriteTimeline *t = s->timeline;
  if (t) {
    t->SetTime(0.0001f, false);
    CSpriteTrack *track = t->Find("FirePosition");
    if (track) {
      Vec2 at = track->points->at;
      muzzle = at;
      muzzleAngle = at.Angle();
    } else {
      muzzle = Vec2(0, 0);
      muzzleAngle = 0;
    }
    if (!animatesParts) {
      std::vector<CSprite *> &parts = sprite->parts;
      for (std::vector<CSprite *>::iterator end = parts.end(), i = parts.begin(); i != end; ++i) {
        if ((*i)->kind == 2) {
          CSpriteTimeline *t = static_cast<CCompoundSprite *>(*i)->timeline;
          if (t) {
            t->SetTime(0.0001f, false);
            t->Loop(false);
          }
        }
      }
    }
  }
}

// Not copied: `automatic`, the slot and the cost.
CWeapon *CWeapon::Clone() const {
  CWeapon *w = new CWeapon(systems, factory);
  if (sprite) {
    SCompoundSpriteDef *def = sprite->def;
    CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), 0, 0);
    s->SetSprite(def, false, true);
    s->SetTopLeft(sprite->GetTopLeft());
    s->SetBottomRight(sprite->GetBottomRight());
    w->SetSprite(s);
  }
  w->spriteOffset = spriteOffset;
  w->target = target;
  w->tower = tower;
  w->state = state;
  w->type = type;
  w->activeTime = activeTime;
  w->direction = direction;
  w->halfArc = halfArc;
  w->upgrades = upgrades;
  w->camo = camo;
  w->targetMode = targetMode;
  w->needsTarget = needsTarget;
  w->manual = manual;
  w->announced = announced;
  w->reloadsEachRound = reloadsEachRound;
  w->mostAmmo = mostAmmo;
  w->ammo = ammo;
  w->hasTarget = hasTarget;
  w->mostTasks = mostTasks;
  w->animatesParts = animatesParts;
  w->playing = playing;
  w->keepsFrame = keepsFrame;
  w->drawnEmpty = drawnEmpty;
  w->muzzle = muzzle;
  w->muzzleAngle = muzzleAngle;
  w->aimsItself = aimsItself;
  w->mostShots = mostShots;
  w->shotsOut = shotsOut;
  w->everyNth = everyNth;
  w->turnsSprite = turnsSprite;
  w->firesInRounds = firesInRounds;
  w->firesByRounds = firesByRounds;
  w->roundsBetween = roundsBetween;
  w->roundsWaited = roundsWaited;
  w->bankSize = bankSize;
  w->bank = bank;
  w->interest = interest;
  w->monkeyMoney = monkeyMoney;
  w->drops = drops;
  w->leastDrop = leastDrop;
  w->mostDrop = mostDrop;
  w->targetRange = targetRange;
  w->fireDelay = fireDelay;
  w->cooldown = cooldown;
  w->enabled = enabled;
  w->goesWhenEmpty = goesWhenEmpty;
  w->def = def;
  w->canTargetHidden = canTargetHidden;
  w->alongTower = alongTower;
  w->startsCooling = startsCooling;
  w->showsRange = showsRange;
  w->sharesRanges = sharesRanges;
  w->heldModes = heldModes;
  if (startsCooling) w->ResetCooldown();
  return w;
}
