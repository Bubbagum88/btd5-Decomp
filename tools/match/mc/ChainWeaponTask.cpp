// Lightning.
// MATCH 0xa31040 _ZN16CChainWeaponTaskC2Ev
// MATCH 0xa310b0 _ZN16CChainWeaponTaskD2Ev
// MATCH 0xa31260 _ZN16CChainWeaponTaskD0Ev
// MATCH 0xa31284 _ZN16CChainWeaponTask4JumpEPNS_4LinkE
// MATCH 0xa317a0 _ZN16CChainWeaponTask7AddLineE5CVec2S0_P6CBloonP11CThickLines
// MATCH 0xa3192c _ZN16CChainWeaponTask3HitEP6CBloonPNS_4LinkE5CVec2
// MATCH 0xa31c48 _ZN16CChainWeaponTask4FireEP6CBloon5CVec2S2_
// NEAR  0xa31e54 _ZN16CChainWeaponTask6UpdateERKf
// MATCH 0xa31f78 _ZN16CChainWeaponTask6FinishEv
// MATCH 0xa31f84 _ZN16CChainWeaponTask4DrawEv
// MATCH 0xa32044 _ZNK16CChainWeaponTask5CloneEv
// MATCH 0xa320a8 _ZN16CChainWeaponTaskC2ERKS_
// MATCH 0x4e5bd0 _GLOBAL__sub_I_ChainWeaponTask.cpp
#include <boost/system/error_code.hpp>
#include "constants/pixel_formats.h"
#include "constants/log_channels.h"
#include "constants/empty_string.h"
#include "constants/easing_names.h"
#include <boost/none.hpp>
#include <boost/system/error_code.hpp>
#include "weapon_task.h"
#include "bloon_manager.h"

CChainWeaponTask::CChainWeaponTask()
    : chains(0), jumps(0), range(0), unknown1cc(0), unknown1d0(0), hitId(0), sprite(0), state(0) {
  unknown1e0 = 0.5f;
  unknown1e4 = 0;
}

CChainWeaponTask::~CChainWeaponTask() {
  if (sprite) {
    delete sprite;
    sprite = 0;
  }
  for (unsigned i = 0; i < children.size(); ++i) delete children[i];
  children.clear();
}

void CChainWeaponTask::Jump(Link *from) {
  if (!weapon) {
    Finish();
    return;
  }
  CBloonManager *bloons = systems->bloons;
  CBloonTargetingFilter filter = weapon->def->filter;
  if (!CanTargetCamo()) filter.Add(1, FilterRule(kFilterStatus, 0x400, 1));
  std::vector<CBloon *> found;
  bloons->filter = &filter;
  bloons->GetBloonsInRange(from->at, range, found);
  bloons->filter = &bloons->noFilter;
  CBloon *next = 0;
  for (unsigned i = 0; i < found.size(); ++i) {
    CBloon *b = found[i];
    if (HasHit(b)) continue;
    if (!b->WasHitBy(hitId)) next = b;
  }
  if (next) {
    CVec2 last = from->line->points.back().at;
    AddLine(last, next->GetPosition(), next, from->line);
    for (int i = 0; i < jumps; ++i) {
      --from->jumps;
      Hit(next, from, CVec2(0, 0));
    }
  }
}

void CChainWeaponTask::AddLine(CVec2 from, CVec2 to, CBloon *bloon, CThickLines *line) {
  static const float kWidth = 4;
  CVec2 d = to - from;
  float distance = d.x * d.x + d.y * d.y;
  line->Add(from, kWidth);
  unsigned parts = distance < 200 ? 1 : 3;
  CBaseTower *t = tower;
  for (unsigned i = 1; i < parts; ++i) {
    CVec2 p = from + (to - from) * ((float)i / (float)parts);
    p.x += (int)t->NextRandom() % 12 - 6;
    p.y += (int)t->NextRandom() % 12 - 6;
    line->Add(p, kWidth);
  }
  line->Add(to, kWidth);
}

void CChainWeaponTask::Hit(CBloon *bloon, Link *from, CVec2 at) {
  if (!HasHit(bloon)) {
    for (std::vector<CWeaponTask *>::iterator i = children.begin(); i != children.end(); ++i) {
      CWeaponTask *t = (*i)->Clone();
      SetUp(t);
      systems->tasks->Add(t);
      t->Fire(bloon, bloon->GetPosition(), CVec2(1, 1));
    }
    if (bloon->GetTypeFlag() < 0x1000) bloon->hitBy.Add(hitId);
    hitBloons.push_back(int(bloon->id));
  }
  int left = from ? from->jumps : jumps;
  if (left < 0) return;
  Link *link = new Link;
  link->at = bloon->GetPosition();
  link->jumps = left;
  if (from) {
    link->line = from->line;
    link->line->Build();
  } else {
    link->line = new CThickLines(CVec2(0, 0), CColour(255, 255, 255, 255));
    link->line->SetTexture(sprite->texture);
    link->line->SetInfo(sprite->GetSprite());
    AddLine(at, link->at, bloon, link->line);
    link->line->Build();
    lines.push_back(link->line);
  }
  links.push_back(link);
}

void CChainWeaponTask::Fire(CBloon *bloon, CVec2 at, CVec2 direction) {
  hitId = NextHitId();
  if (!bloon) {
    Finish();
    return;
  }
  systems->weapons->GetChildren(this, children, 0);
  fade = 0.65f;
  state = 0;
  static SSpriteInfo *info = systems->textures->GetSpriteInfoPtr("InGame", "monkey_apprentice_lightning");
  sprite = new CSprite(0, 0, info, false);
  for (int i = 0; i < chains; ++i) Hit(bloon, 0, at);
}

void CChainWeaponTask::Update(const float &dt) {
  switch (state) {
    case 0: {
      std::list<Link *>::iterator i = links.begin();
      while (i != links.end()) {
        Link *link = *i;
        link->time += dt;
        if (link->time > 0.05f) {
          Jump(link);
          delete link;
          i = links.erase(i);
        } else {
          ++i;
        }
      }
      if (links.size() == 0) state = 1;
      break;
    }
    case 1:
      fade -= dt;
      if (fade <= 0) Finish();
      break;
  }
}

void CChainWeaponTask::Finish() { done = true; }

void CChainWeaponTask::Draw() {
  for (std::list<CThickLines *>::iterator i = lines.begin(); i != lines.end(); ++i) {
    CColour colour((*i)->colour);
    colour.a = (int)(fade / 0.65f * 255.0f);
    (*i)->SetColour(colour);
    (*i)->Draw(1);
  }
}

CWeaponTask *CChainWeaponTask::Clone() const {
  CChainWeaponTask *t = new CChainWeaponTask(*this);
  t->chains = chains;
  t->range = range;
  t->unknown1e0 = unknown1e0;
  t->unknown1e4 = 0;
  return t;
}
