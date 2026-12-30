// MATCH 0x706cdc _ZN13CBloonManagerC2Ev
// MATCH 0x707074 _ZN13CBloonManagerD2Ev
// MATCH 0x707394 _ZN13CBloonManagerD0Ev
// MATCH 0x7073b8 _ZN13CBloonManager11MakeEffectsEv
// MATCH 0x707410 _ZN13CBloonManager9FindFirstERK4Vec2f
// MATCH 0x707788 _ZN13CBloonManager8FindLastERK4Vec2f
// MATCH 0x707b18 _ZN13CBloonManager13FindStrongestERK4Vec2f
// MATCH 0x707df0 _ZN13CBloonManager17FindFirstOnScreenEv
// MATCH 0x708000 _ZN13CBloonManager11FindClosestE4Vec2f
// NEAR  0x708278 _ZN13CBloonManager16GetBloonsInRangeE4Vec2fRNSt6__ndk16vectorIP6CBloonNS1_9allocatorIS4_EEEE
// MATCH 0x708584 _Z8GetCellsfRK4Vec2S1_
// MATCH 0x7087fc _Z9IsFurtherRK6CBloonS1_
// MATCH 0x708848 _ZN13CBloonManager21FindStrongestOnScreenEv
// MATCH 0x7089f8 _Z10IsStrongerRK6CBloonS1_
// MATCH 0x708a68 _ZN13CBloonManager3AddEP6CBloon
// MATCH 0x708b40 _ZN13ObjectManagerIP6CBloonE3AddES1_
// MATCH 0x708b88 _ZN13CBloonManager5ClearEv
// MATCH 0x708c00 _ZN13ObjectManagerIP6CBloonE5ClearEv
// MATCH 0x708c74 _ZN13CBloonManager9RemoveAllEv
// MATCH 0x708d48 _ZN13CBloonManager4DrawEj
// MATCH 0x708da0 _ZN13CBloonManager11DrawEffectsEv
// MATCH 0x70a428 _ZN13CBloonManager10ForgetGoneEPP6CBloon
// MATCH 0x70a474 _ZN13CBloonManager7CollideEP11CProjectile
// MATCH 0x70a600 _Z6TryHitP13CBloonManagerP6CBloonP11CProjectileRK4Vec2
// MATCH 0x70b8d8 _ZN13ObjectManagerIP6CBloonE6RemoveES1_
// MATCH 0x70b968 _ZN13ObjectManagerIP6CBloonE4DrawEv
// MATCH 0x70b9a0 _ZN13ObjectManagerIP6CBloonE10SetSystemsEP13BattleSystems
// MATCH 0x70b9b8 _ZN13ObjectManagerIP6CBloonED2Ev
// MATCH 0x70ba84 _ZN13ObjectManagerIP6CBloonED0Ev
// MATCH 0x70bb4c _ZN13ObjectManagerIP6CBloonE6UpdateERKf
#include "weapon_task.h"

bool CirclesTouch(const Vec2 &a, const float &radiusA, const Vec2 &b, const float &radiusB);  // 0xb1ce28
bool RayTouches(const Vec2 &from, const Vec2 &step, const Vec2 &at, const float &radius);     // 0xb1ce58

GridCells GetCells(float radius, const Vec2 &at, const Vec2 &cell) {
  int x0 = Clamp(Floor((at.x - radius) / cell.x) - 1, 0.0f, 23.0f);
  int y0 = Clamp(Floor((at.y - radius) / cell.y) - 1, 0.0f, 15.0f);
  int x1 = Clamp(Floor((at.x + radius) / cell.x) + 1, 0.0f, 23.0f);
  int y1 = Clamp(Floor((at.y + radius) / cell.y) + 1, 0.0f, 15.0f);
  GridCells c = {x0, y0, x1, y1};
  return c;
}

bool IsFurther(const CBloon &a, const CBloon &b) {
  if (a.distance == b.distance) return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
  return a.distance > b.distance;
}
bool IsStronger(const CBloon &a, const CBloon &b) {
  if (a.GetRBE() == b.GetRBE()) return a.distance > b.distance;
  return (unsigned)a.GetRBE() > (unsigned)b.GetRBE();
}

CBloonManager::CBloonManager() : time(0), filter(0), bossPath(0), effects(0) {
  filter = &noFilter;
  hashing = new CSpatialHashing(1);
}

CBloonManager::~CBloonManager() {
  if (hashing) {
    delete hashing;
    hashing = 0;
  }
  if (effects) {
    delete effects;
    effects = 0;
  }
  for (std::vector<CBloon *>::iterator i = gone.begin(); i != gone.end();) {
    CBloon *b = *i;
    i = gone.erase(i);
    if (b) delete b;
  }
}

void CBloonManager::MakeEffects() {
  if (!effects) effects = new CBloonEffects(systems->textures, 40);
}

inline bool Near(const CBloon &b, const Vec2 &at, float range) {
  Vec2 d = b.GetPosition() - at;
  float r = b.GetTargetRadius() + range;
  return d.LengthSquared() <= r * r;
}

CBloon *CBloonManager::FindFirst(const Vec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    CBloon *b = &*i;
    if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

CBloon *CBloonManager::FindLast(const Vec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::reverse_iterator i = l.rbegin(), e = l.rend(); i != e; ++i) {
        CBloon *b = &*i;
        if ((!best || !IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::reverse_iterator i = bigByDistance.rbegin(), e = bigByDistance.rend(); i != e; ++i) {
    CBloon *b = &*i;
    if ((!best || !IsFurther(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

CBloon *CBloonManager::FindStrongest(const Vec2 &at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  for (ByStrength::iterator i = bigByStrength.begin(); i != bigByStrength.end(); ++i) {
    CBloon *b = &*i;
    if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByStrength &l = byStrength[x][y];
      for (ByStrength::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsStronger(*b, *best)) && b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  return best;
}

CBloon *CBloonManager::FindFirstOnScreen() {
  CBloon *best = 0;
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    CBloon *b = &*i;
    if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  return best;
}

// Goes by how far they are between cells, unlike FindStrongest.
CBloon *CBloonManager::FindStrongestOnScreen() {
  CBloon *best = 0;
  for (ByStrength::iterator i = bigByStrength.begin(); i != bigByStrength.end(); ++i) {
    CBloon *b = &*i;
    if (b->IsInPlay() && filter->Accepts(b)) {
      best = b;
      break;
    }
  }
  for (int x = 0; x < 24; ++x) {
    for (int y = 0; y < 16; ++y) {
      ByStrength &l = byStrength[x][y];
      for (ByStrength::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if ((!best || IsFurther(*b, *best)) && b->IsInPlay() && filter->Accepts(b)) {
          best = b;
          break;
        }
      }
    }
  }
  return best;
}

CBloon *CBloonManager::FindClosest(const Vec2 at, float range) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *best = 0;
  float least = 1e37f;
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        CBloon *b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          float d = (b->GetPosition() - at).LengthSquared();
          if (d <= least) {
            least = d;
            best = &*i;
          }
        }
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i)
    {
        CBloon *b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) {
          float d = (b->GetPosition() - at).LengthSquared();
          if (d <= least) {
            least = d;
            best = &*i;
          }
        }
      }
  return best;
}

void CBloonManager::GetBloonsInRange(const Vec2 at, float range, std::vector<CBloon *> &out) {
  GridCells c = GetCells(range, at, cell);
  int x1 = c.x1, y1 = c.y1;
  CBloon *b = 0;
  size_t n = bigByDistance.size();
  for (int x = c.x0; x <= x1; ++x)
    for (int y = c.y0; y <= y1; ++y) n += byDistance[x][y].size();
  out.reserve(n);
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        b = &*i;
        if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) out.push_back(b);
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    b = &*i;
    if (b->IsInPlay() && Near(*b, at, range) && filter->Accepts(b)) out.push_back(b);
  }
}

void CBloonManager::Add(CBloon *bloon) {
  objects.push_back(bloon);
  CPath *p = *(bloon->boss ? &bossPath : &path);
  bloon->MoveTo(p->GetStartPosition());
  bloon->path = p;
  bloon->MoveAlongPath(0, 0);
  systems->events->Send(new CBloonSpawnedEvent(bloon));
}

void CBloonManager::Clear() {
  ObjectManager<CBloon *>::Clear();
  effects->Clear();
}

void CBloonManager::RemoveAll() {
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end();) {
    CBloon *b = *i;
    systems->events->Send(new CBloonEscapedEvent(b, false));
    if (*i) {
      delete *i;
      *i = 0;
    }
    i = objects.erase(i);
  }
}

void CBloonManager::Draw(unsigned moveStates) {
  for (std::vector<CBloon *>::iterator i = objects.begin(); i != objects.end(); ++i)
    if ((*i)->moveState & moveStates) (*i)->DrawWithEffects();
}

void CBloonManager::DrawEffects() { effects->Draw(); }

void CBloonManager::ForgetGone(CBloon **bloon) {
  if (!bloon) return;
  CBloon *b = *bloon;
  if (b && (b->popped || b->HasReachedEnd() || b->regrowType)) *bloon = 0;
}

void TryHit(CBloonManager *manager, CBloon *bloon, CProjectile *shot, const Vec2 &back) {
  if (shot->hitMode == kHitsOnArrival || !bloon->IsInPlay() || bloon->IsHidden() || bloon->IsUnderBridge()) return;
  if (bloon->Has(kCamo) && !shot->CanTargetCamo()) return;
  if (shot->onlyTarget && shot->target && shot->target->id != bloon->id) return;
  if (bloon->statusFlags & shot->passes) return;
  float radius = shot->GetRadius();
  if (CirclesTouch(shot->GetPosition(), radius, bloon->GetPosition(), bloon->GetRadius()) ||
      RayTouches(shot->GetPosition(), back, bloon->GetPosition(), bloon->GetRadius())) {
    if (shot->hitMode == kHitsMOABsOnce && bloon->WasHitBy(*(const Projectile *)shot)) return;
    shot->Hit(bloon);
    if (bloon->GetTypeFlag() < 0x1000 && shot->hitMode == kHitsMOABsOnce) bloon->hitBy.Add(shot->hitId);
  }
}

void CBloonManager::Collide(CProjectile *shot) {
  if (shot->done || shot->hitMode == kHitsOnArrival) return;
  GridCells c = GetCells(shot->GetRadius(), shot->GetPosition(), cell);
  int x1 = c.x1, y1 = c.y1;
  Vec2 back = shot->GetLast() - shot->GetPosition();
  for (int x = c.x0; x <= x1; ++x) {
    for (int y = c.y0; y <= y1; ++y) {
      ByDistance &l = byDistance[x][y];
      for (ByDistance::iterator i = l.begin(); i != l.end(); ++i) {
        if (shot->done || shot->pierce == 0) return;
        TryHit(this, &*i, shot, back);
      }
    }
  }
  for (ByDistance::iterator i = bigByDistance.begin(); i != bigByDistance.end(); ++i) {
    if (shot->done || shot->pierce == 0) return;
    TryHit(this, &*i, shot, back);
  }
}
