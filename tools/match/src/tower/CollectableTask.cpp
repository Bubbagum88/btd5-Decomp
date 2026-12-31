// Money or lives that lie on the map until someone takes them: bananas, crates.
// MATCH 0x56ad38 _GLOBAL__sub_I_CollectableTask.cpp
// MATCH 0x56b3c4 _ZN16CCollectableTaskC2EP11SSpriteInfoP14CWeaponFactory
// MATCH 0x56b4a4 _ZN16CCollectableTaskC2EP18SCompoundSpriteDefP14CWeaponFactory
// MATCH 0x56b5b4 _ZN16CCollectableTaskC2EP18SCompoundSpriteDefRKS_
// MATCH 0x56b73c _ZN16CCollectableTaskC2ERKS_
// MATCH 0x56b8a0 _ZN16CCollectableTaskD2Ev
// MATCH 0x56b8f0 _ZN16CCollectableTaskD0Ev
// MATCH 0x56b948 _ZNK16CCollectableTask10CanCollectEv
// MATCH 0x56b968 _ZNK16CCollectableTask5IsOwnEv
// MATCH 0x56b994 _ZN16CCollectableTask9SetSpriteEP11SSpriteInfo
// MATCH 0x56b9a8 _ZN16CCollectableTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0x56ba58 _ZNK16CCollectableTask5CloneEv
// MATCH 0x56bb00 _ZN16CCollectableTask4DrawEv
// MATCH 0x56bb44 _ZN16CCollectableTask4FireEP6CBloon4Vec2S2_
// MATCH 0x56bd3c _ZN16CCollectableTask6UpdateERKf
// NEAR  0x56bdfc _ZN16CCollectableTask7CollectEv
// MATCH 0x56bfc8 _ZN16CCollectableTask8ShowGainEv
// MATCH 0x56c5dc _ZN15CGiveLivesEventD0Ev
// MATCH 0x56c5e0 _ZN21CGiveMonkeyMoneyEventD0Ev
// MATCH 0x56c5e4 _ZN15CGiveAgentEventD0Ev
#include "../constants/pixel_formats.h"
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "movement.h"
#include "math_helper.h"
#include <sstream>

// What the player owns.
class CPlayerProfile {
public:
  bool Has(const std::string &item) const;         // 0x476008
};
class CMultipliers {
public:
  static CMultipliers *Get();                      // 0x435530
  float Find(int kind) const;                      // 0x43594c
};

CCollectableTask::CCollectableTask(SSpriteInfo *info, CWeaponFactory *f)
    : CWeaponTask(f), sprite(0), unknown1a8(0), money(0), moneyRange(0, 0), moneyScale(1), lives(0), livesRange(0, 0),
      livesScale(1), monkeyMoney(0), monkeyMoneyRange(0, 0), monkeyMoneyScale(1), lifetime(-1), time(0),
      unknown1e8(0), toBank(false), monkeyMoneyOfWeapon(false), givesAgent(false), unknown1ef(false),
      touchFetches(true), moves(true), ready(true), takesItself(false), growth(0), loops(false) {
  sprite = new CSprite(0, 0, info, 0);
  sprite->UseMatrixOf(this);
  layer = 4;
}

CCollectableTask::CCollectableTask(SCompoundSpriteDef *def, CWeaponFactory *f)
    : CWeaponTask(f), sprite(0), unknown1a8(0), money(0), moneyRange(0, 0), moneyScale(1), lives(0), livesRange(0, 0),
      livesScale(1), monkeyMoney(0), monkeyMoneyRange(0, 0), monkeyMoneyScale(1), lifetime(-1), time(0),
      unknown1e8(0), toBank(false), monkeyMoneyOfWeapon(false), givesAgent(false), unknown1ef(false),
      touchFetches(true), moves(true), ready(true), takesItself(false), growth(0), loops(false) {
  CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), 0, 0);
  sprite = s;
  s->SetSprite(def, true, true);
  s->UseMatrixOf(this);
  layer = 4;
}

CCollectableTask::CCollectableTask(SCompoundSpriteDef *def, const CCollectableTask &o)
    : CWeaponTask(o), sprite(0), unknown1a8(0), money(o.money), moneyRange(o.moneyRange),
      moneyScale(o.moneyScale), lives(o.lives), livesRange(o.livesRange), livesScale(o.livesScale),
      monkeyMoney(o.monkeyMoney), monkeyMoneyRange(o.monkeyMoneyRange), monkeyMoneyScale(o.monkeyMoneyScale),
      lifetime(o.lifetime), time(o.time), unknown1e8(o.unknown1e8), toBank(o.toBank),
      monkeyMoneyOfWeapon(o.monkeyMoneyOfWeapon), givesAgent(o.givesAgent), unknown1ef(o.unknown1ef),
      touchFetches(o.touchFetches), moves(o.moves), ready(o.ready), takesItself(o.takesItself), growth(o.growth),
      loops(false) {
  if (o.sprite) {
    CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), 0, 0);
    sprite = s;
    s->SetSprite(def, true, true);
    s->UseMatrixOf(this);
    layer = 4;
  }
}

CCollectableTask::CCollectableTask(const CCollectableTask &o)
    : CWeaponTask(o), sprite(0), unknown1a8(0), money(o.money), moneyRange(o.moneyRange),
      moneyScale(o.moneyScale), lives(o.lives), livesRange(o.livesRange), livesScale(o.livesScale),
      monkeyMoney(o.monkeyMoney), monkeyMoneyRange(o.monkeyMoneyRange), monkeyMoneyScale(o.monkeyMoneyScale),
      lifetime(o.lifetime), time(o.time), unknown1e8(o.unknown1e8), toBank(o.toBank),
      monkeyMoneyOfWeapon(o.monkeyMoneyOfWeapon), givesAgent(o.givesAgent), unknown1ef(o.unknown1ef),
      touchFetches(o.touchFetches), moves(o.moves), ready(o.ready), takesItself(o.takesItself), growth(o.growth),
      loops(false) {
  if (o.sprite) {
    sprite = new CSprite(0, 0, o.sprite->GetSprite(), 0);
    sprite->UseMatrixOf(this);
  }
  layer = 4;
}

CCollectableTask::~CCollectableTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  if (unknown1a8) {
    delete unknown1a8;
    unknown1a8 = 0;
  }
}

bool CCollectableTask::CanCollect() const { return ready && !done; }

bool CCollectableTask::IsOwn() const {
  if (tower) return tower->GetPlayer() == systems->mode->side;
  return true;
}

void CCollectableTask::SetSprite(SSpriteInfo *info) {
  if (sprite) sprite->SetSprite(info, true);
}

void CCollectableTask::SetSprite(SCompoundSpriteDef *def) {
  if (sprite->kind != 2) {
    delete sprite;
    CCompoundSprite *s = new CCompoundSprite(Vec2(0, 0), def, 0);
    s->UseMatrixOf(this);
    sprite = s;
  } else {
    static_cast<CCompoundSprite *>(sprite)->SetSprite(def, true, true);
  }
}

CWeaponTask *CCollectableTask::Clone() const {
  CCollectableTask *t;
  if (sprite->kind == 2) t = new CCollectableTask(static_cast<CCompoundSprite *>(sprite)->def, *this);
  else t = new CCollectableTask(*this);
  if (movement) t->movement = movement->Clone();
  t->takesItself = takesItself;
  t->growth = growth;
  t->loops = loops;
  return t;
}

void CCollectableTask::Draw() {
  UpdateMatrix(0);
  if (sprite && !toBank) sprite->Draw(1);
}

void CCollectableTask::Fire(CBloon *bloon, Vec2 at, Vec2 direction) {
  CBaseTower *t = tower;
  money = (unsigned)Lerp(moneyRange.least, moneyRange.most, t->NextRandomUnit());
  lives = (unsigned)Lerp(livesRange.least, livesRange.most, t->NextRandomUnit());
  monkeyMoney = (unsigned)Lerp(monkeyMoneyRange.least, monkeyMoneyRange.most, t->NextRandomUnit());
  if (toBank) {
    weapon->AddToBank(money);
    Finish();
  }
  if (monkeyMoneyOfWeapon) {
    monkeyMoney = weapon->RollMonkeyMoney();
    if (monkeyMoney == 0) Finish();
  }
  if (sprite && sprite->kind == 2) {
    CCompoundSprite *s = static_cast<CCompoundSprite *>(sprite);
    if (s->timeline) {
      if (loops) s->timeline->Loop(false);
      else s->timeline->GoTo(s->timeline->length - 0.01f);
    }
    s = static_cast<CCompoundSprite *>(sprite);
    for (unsigned i = 0; i < s->parts.size(); ++i) {
      CSprite *part = s->parts[i];
      if (part->kind == 2 && static_cast<CCompoundSprite *>(part)->timeline)
        static_cast<CCompoundSprite *>(part)->timeline->Loop(false);
    }
  }
  if (movement) movement->Start(this, bloon, at, direction);
}

void CCollectableTask::Update(const float &dt) {
  if (done) return;
  if (lifetime > 0 && ready) {
    time += dt;
    if (time >= lifetime) {
      if (takesItself) Collect();
      else Finish();
      return;
    }
  }
  if (movement && moves) movement->Update(dt);
  if (sprite) sprite->Update(dt);
}

void CCollectableTask::Collect() {
  if (growth > 0 && time <= lifetime) moneyScale += growth;
  if (IsOwn()) {
    if (money) {
      unsigned long from = tower ? tower->type : 0;
      systems->events->Send(new CGiveMoneyEvent((unsigned)(money * moneyScale), from));
    }
    if (lives) systems->events->Send(new CGiveLivesEvent((unsigned)(lives * livesScale)));
    if (monkeyMoney) systems->events->Send(new CGiveMonkeyMoneyEvent((unsigned)(monkeyMoney * monkeyMoneyScale)));
    if (givesAgent) systems->events->Send(new CGiveAgentEvent(GetPosition()));
  }
  ShowGain();
  Finish();
  ready = false;
}

void CCollectableTask::ShowGain() {
  std::vector<CWeaponTask *> children;
  factory->GetChildren(this, children, 0);
  bool twice = systems->profile->Has("btd5doublecashmode") || systems->profile->Has("btd5doublecash_sub");
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    if (child->kind == kTextEffectTask) {
      CTextEffectTask *text = static_cast<CTextEffectTask *>(child);
      std::stringstream s;
      if (money * moneyScale != 0) {
        float gain = money * moneyScale;
        s << "$" << (unsigned)(twice ? gain * 2 : gain);
        text->SetText(s.str());
      } else if (lives * livesScale != 0) {
        s.str("");
        s << (unsigned)(lives * livesScale);
        text->SetText(s.str());
        text->SetIcon("in_game_hud", "lives_icon");
      } else if (monkeyMoney * monkeyMoneyScale != 0) {
        unsigned n = monkeyMoney * monkeyMoneyScale;
        float scale = CMultipliers::Get()->Find(101);
        s << "$" << (unsigned)(int)(scale * n);
        text->SetText(s.str());
      } else if (givesAgent) {
        s << "+1";
        text->SetText(s.str());
      }
    }
    SetUp(child);
    systems->tasks->Add(child);
    child->Fire(0, GetPosition(), GetDirection());
  }
}
