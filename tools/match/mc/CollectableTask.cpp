// Money or lives that lie on the map until someone takes them: bananas, crates.
// NEAR  0xa3375c _ZN16CCollectableTaskC2EP11SSpriteInfo
// NEAR  0xa33a20 _ZN16CCollectableTaskC2EP18SCompoundSpriteDef
// MATCH 0xa33d10 _ZN16CCollectableTaskC2EP18SCompoundSpriteDefRKS_
// MATCH 0xa34068 _ZN16CCollectableTaskC2ERKS_
// MATCH 0xa34394 _ZN16CCollectableTaskD2Ev
// MATCH 0xa343f4 _ZN16CCollectableTaskD0Ev
// MATCH 0xa3445c _ZNK16CCollectableTask10CanCollectEv
// MATCH 0xa3447c _ZNK16CCollectableTask5IsOwnEv
// MATCH 0xa344a8 _ZN16CCollectableTask9SetSpriteEP11SSpriteInfo
// MATCH 0xa344bc _ZN16CCollectableTask9SetSpriteEP18SCompoundSpriteDef
// MATCH 0xa34570 _ZNK16CCollectableTask5CloneEv
// MATCH 0xa34624 _ZN16CCollectableTask4DrawEv
// MATCH 0xa34678 _ZN16CCollectableTask4FireEP6CBloon5CVec2S2_
// MATCH 0xa34954 _ZN16CCollectableTask6UpdateERKf
// MATCH 0xa34a18 _ZN16CCollectableTask7CollectEv
// MATCH 0xa34cc8 _ZN16CCollectableTask8ShowGainEv
// MATCH 0xa352fc _ZN15CGiveLivesEventD0Ev
// MATCH 0x4eba58 _GLOBAL__sub_I_CollectableTask.cpp
// MATCH 0x8ec0a8 _ZN15CGiveMoneyEventD0Ev
#include <boost/system/error_code.hpp>
#include "game_profile.h"
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/territory_colours.h"
#include "constants/easing_names.h"
#include "constants/terrain_names.h"
#include "constants/building_kinds.h"
#include "constants/link_error.h"
#include "constants/link_names.h"
#include "constants/attack_bonuses.h"
#include "constants/timer_kinds.h"
#include "constants/game_constants.h"
#include "movement.h"
#include "math_helper.h"
#include "profile.h"
#include <sstream>

CCollectableTask::CCollectableTask(SSpriteInfo *info)
    : sprite(0), unknown198(0), money(0), moneyRange(0, 0), moneyScale(1), lives(0), livesRange(0, 0),
      livesScale(1), lifetime(-1), time(0), unknown1e0(0), toBank(false), unknown1e5(false),
      levelMoney(0), moves(true), ready(true), takesItself(false), growth(0), loops(false) {
  sprite = new CSprite(0, 0, info, 0);
  sprite->UseMatrixOf(this);
  layer = 4;
}

CCollectableTask::CCollectableTask(SCompoundSpriteDef *def)
    : sprite(0), unknown198(0), money(0), moneyRange(0, 0), moneyScale(1), lives(0), livesRange(0, 0),
      livesScale(1), lifetime(-1), time(0), unknown1e0(0), toBank(false), unknown1e5(false),
      levelMoney(0), moves(true), ready(true), takesItself(false), growth(0), loops(false) {
  CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), 0, 0);
  sprite = s;
  s->SetSprite(def, true, true);
  s->UseMatrixOf(this);
  layer = 4;
}

CCollectableTask::CCollectableTask(SCompoundSpriteDef *def, const CCollectableTask &o)
    : CWeaponTask(o), sprite(0), unknown198(0), money(o.money.Get()), moneyRange(o.moneyRange),
      moneyScale(o.moneyScale.Get()), lives(o.lives), livesRange(o.livesRange),
      livesScale(o.livesScale), lifetime(o.lifetime), time(o.time), unknown1e0(o.unknown1e0), toBank(o.toBank),
      unknown1e5(o.unknown1e5), levelMoney(o.levelMoney), moves(o.moves), ready(o.ready),
      takesItself(o.takesItself), growth(o.growth), loops(false) {
  if (o.sprite) {
    CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), 0, 0);
    sprite = s;
    s->SetSprite(def, true, true);
    s->UseMatrixOf(this);
    layer = 4;
  }
}

CCollectableTask::CCollectableTask(const CCollectableTask &o)
    : CWeaponTask(o), sprite(0), unknown198(0), money(o.money.Get()), moneyRange(o.moneyRange),
      moneyScale(o.moneyScale.Get()), lives(o.lives), livesRange(o.livesRange),
      livesScale(o.livesScale), lifetime(o.lifetime), time(o.time), unknown1e0(o.unknown1e0), toBank(o.toBank),
      unknown1e5(o.unknown1e5), levelMoney(o.levelMoney), moves(o.moves), ready(o.ready),
      takesItself(o.takesItself), growth(o.growth), loops(false) {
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
  if (unknown198) {
    delete unknown198;
    unknown198 = 0;
  }
}

bool CCollectableTask::CanCollect() const { return ready && !done; }

bool CCollectableTask::IsOwn() const {
  if (tower) return tower->side == systems->mode->side;
  return true;
}

void CCollectableTask::SetSprite(SSpriteInfo *info) {
  if (sprite) sprite->SetSprite(info, true);
}

void CCollectableTask::SetSprite(SCompoundSpriteDef *def) {
  if (sprite->kind != 2) {
    delete sprite;
    CCompoundSprite *s = new CCompoundSprite(CVec2(0, 0), def, 0);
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
  t->levelMoney = levelMoney;
  return t;
}

void CCollectableTask::Draw() {
  UpdateMatrix(0);
  if (sprite && !toBank) sprite->Draw(1);
}

void CCollectableTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  CBaseTower *t = tower;
  moneyRange.least = modifiers.CollectableMoney(moneyRange.least);
  moneyRange.most = modifiers.CollectableMoney(moneyRange.most);
  money = (unsigned)Lerp(moneyRange.least, moneyRange.most, t->NextRandomUnit());
  livesRange.least = modifiers.CollectableHealth(livesRange.least);
  livesRange.most = modifiers.CollectableHealth(livesRange.most);
  lives = (unsigned)Lerp(livesRange.least, livesRange.most, t->NextRandomUnit());
  if (toBank) {
    weapon->AddToBank(money.Get());
    Finish();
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
  else MoveTo(at);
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
    if (levelMoney != 0) {
      int each = systems->profile->CurrentCity().level.Get() * 100 + 250;
      float amount = levelMoney * each;
      systems->events->Send(new CGiveMoneyEvent((int)amount));
    }
    if (money.Get() != 0) systems->events->Send(new CGiveMoneyEvent((unsigned)(money.Get() * moneyScale.Get())));
    if (lives != 0) systems->events->Send(new CGiveLivesEvent((unsigned)(lives * livesScale)));
  }
  ShowGain();
  Finish();
  ready = false;
}

void CCollectableTask::ShowGain() {
  CWeaponFactory *weapons = systems->weapons;
  std::vector<CWeaponTask *> children;
  weapons->GetChildren(this, children, 0);
  for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
    CWeaponTask *child = *i;
    if (child->kind == kTextEffectTask) {
      CTextEffectTask *text = static_cast<CTextEffectTask *>(child);
      std::stringstream s;
      if ((unsigned)(money.Get() * moneyScale.Get()) != 0) {
        s << "$" << (unsigned)(money.Get() * moneyScale.Get());
        text->SetText(s.str());
      } else if ((unsigned)(lives * livesScale) != 0) {
        s.str("");
        s << (unsigned)(lives * livesScale);
        text->SetText(s.str());
        text->SetIcon("in_game_hud", "lives_icon");
      } else if (levelMoney != 0) {
        int each = systems->profile->CurrentCity().level.Get() * 100 + 250;
        float scale = levelMoney;
        s << "$" << (int)(each * scale);
        text->SetText(s.str());
      }
    }
    SetUp(child);
    systems->tasks->Add(child);
    child->Fire(0, GetPosition(), GetDirection());
  }
}
