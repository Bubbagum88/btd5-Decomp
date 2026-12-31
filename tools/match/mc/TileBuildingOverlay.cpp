// The overlay that places a building in the city: may it stand here? CTileBuildingOverlay is the binary's name,
// the member names are ours.
// MATCH 0xacb318 _Z12SetTreeAlphaP23CBasePositionableObjectf
// MATCH 0xac8e84 _ZN20CTileBuildingOverlay9SnapFenceEv
// MATCH 0xac5020 _ZN20CTileBuildingOverlay14UpdateCanPlaceEv
// MATCH 0xac8870 _ZN20CTileBuildingOverlay10NextStoredEv
// SYM 0x73dacc _ZNK15BuildingStorage4FindENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// SYM 0x73d9e8 _ZN15BuildingStorage4TakeEP13CBuildingData
// MATCH 0xac8668 _ZN20CTileBuildingOverlay6AcceptEv
// NEAR  0xac83c0 _Z11ClosestSideRK6CVec2ihPK15MonkeyCityWorld
// MATCH 0xacab98 _ZN20CTileBuildingOverlay12CanPlaceHereEv
// NEAR  0xacad58 _ZN20CTileBuildingOverlay9IsBlockedERK6CVec2iPK19CBuildingDefinition
// MATCH 0xacb0ac _ZN20CTileBuildingOverlay10TilesAllowERK6CVec2iPK19CBuildingDefinition
// MATCH 0xacbcac _ZN24CCityPlacedBuildingEventD0Ev
// ClosestSide: the original masks half the cell size to 16 bits before it makes it a float (1 instruction more).
// IsBlocked: the test of `moving` is made into a flag two instructions earlier.
#include <vector>
#include "event_manager.h"
#include "buildings.h"
#include "game_event.h"
#include "sprite.h"

// What is under the pointer: something with a sprite as its second base.
struct MarkerHead { virtual void head(); char pad[0x100]; };
struct Marker : MarkerHead, CSprite {};

class CCityPlacedBuildingEvent : public IEvent {
public:
  CCityPlacedBuildingEvent(tBuildingType type, bool joins, bool isNew, CVec2 at)
      : id(type), unknownC(true), joinsPaths(joins), unknownE(true), isNew(isNew), position(at) {}
  tBuildingType id;          // +8
  bool unknownC, joinsPaths, unknownE, isNew;
  CVec2 position;            // +0x10
};

// The buildings put away, at GameSystems +0x130. What class it is isn't traced.
class BuildingStorage {
public:
  std::vector<CBuildingData *> Find(std::string name) const;   // 0x73dacc
  void Take(CBuildingData *b);                                 // 0x73d9e8
};

class CTileBuildingOverlay {
public:
  void UpdateCanPlace();                                                  // 0xac5020
  void SnapFence();                                                       // 0xac8e84
  void Accept();                                                          // 0xac8668
  void NextStored();                                                      // 0xac8870
  void Cycle(int unknown, int unknown2);                                  // 0xac5da4
  bool CanPlaceHere();                                                    // 0xacab98
  bool IsBlocked(const CVec2i &position, const CBuildingDefinition *def);     // 0xacad58
  bool TilesAllow(const CVec2i &position, const CBuildingDefinition *def);    // 0xacb0ac
  char pad0[0x158];
  GameSystems *systems;                         // +0x158
  char pad160[0xf8];
  boost::shared_ptr<MonkeyCityWorld> world;     // +0x258
  char pad268[0x10];
  bool unknown278;                              // +0x278
  char pad279[0xe];
  bool moving;                                  // +0x287, an existing building is moved
  char pad288[0x20];
  Marker *marker;                               // +0x2a8, the picture under the pointer
  char unknown2b0;
  bool markerOk;                                // +0x2b1
  char pad2b2[0x26];
  tBuildingType chosen;                         // +0x2d8
  char pad2dc[4];
  bool joinsPaths;                              // +0x2e0
  char pad2e1[2];
  bool canPlace;                                // +0x2e3
  char pad2e4[4];
  CBuildingDefinition *def;                     // +0x2e8
  CBuildingData *existing;                      // +0x2f0
  char pad2f8[0x10];
  CVec2 position;                               // +0x308, pixels on the map
  int startX, startY;                           // +0x310
  char pad318[0x29];
  bool anySize;                                 // +0x341
};

// Fades an object and everything attached to it. The node of the list of children is 8 bytes into the child.
struct ChildNode { ChildNode *next, *prev; };

void SetTreeAlpha(CBasePositionableObject *object, float alpha) {
  if (CSprite *sprite = dynamic_cast<CSprite *>(object)) sprite->SetAlpha(alpha, 4);
  ChildNode *list = (ChildNode *)((char *)object + 0x28);
  for (ChildNode *node = list->next; node != list; node = node->next) SetTreeAlpha((CBasePositionableObject *)((char *)node - 8), alpha);
}

// The side of a cell, of the sides a building may face (bits: up, right, down, left), that is closest to a point.
CVec2i ClosestSide(const CVec2i &position, unsigned char sides, const MonkeyCityWorld *world) {
  const unsigned short cell = world->objects.cellSize;
  const CVec2i point = position;
  std::vector<CVec2i> turns;
  if (sides & 1) turns.push_back(CVec2i(0, -1));
  if (sides & 2) turns.push_back(CVec2i(1, 0));
  if (sides & 4) turns.push_back(CVec2i(0, 1));
  if (sides & 8) turns.push_back(CVec2i(-1, 0));
  if (turns.empty()) return CVec2i(0, -1);
  const float size = cell;
  const unsigned short half = cell >> 1;
  const CVec2i local = point - (point / size) * size - CVec2i(half, half);
  unsigned best = 0;
  float distance = (turns[0] * (float)half - local).LengthSquared();
  for (unsigned i = 1; i < turns.size(); ++i) {
    const float d = (turns[i] * (float)half - local).LengthSquared();
    if (d < distance) {
      distance = d;
      best = i;
    }
  }
  return turns[best];
}

void CTileBuildingOverlay::UpdateCanPlace() {
  const bool can = CanPlaceHere();
  canPlace = can;
  if (!systems->online130->flags.offline) {
    if (joinsPaths) {
      const CVec2i at = PointFromVec2(position);
      const float size = world->objects.cellSize;
      if (at / size == CVec2i(startX, startY) / size) canPlace = true;
    }
  } else if (marker) {
    if (can) {
      markerOk = true;
      marker->SetAlpha(1.0f, 4);
    } else {
      markerOk = false;
      if (!moving) marker->SetAlpha(0.5f, 4);
    }
  }
}

void CTileBuildingOverlay::SnapFence() {
  if (def->isFence) {
    const CVec2i pixel = PointFromVec2(position);
    const unsigned short size = world->objects.cellSize;
    const CVec2i cell = pixel / (float)size;
    const CVec2i turn = ClosestSide(PointFromVec2(position), def->orientations, world.get());
    const float tile = world->objects.cellSize;
    position = Vec2FromPoint(WidePoint(cell.x * tile, cell.y * tile));
    if (turn.x == 0 && turn.y == -1) position.y += (unsigned)(size >> 1);
  }
}

void CTileBuildingOverlay::Accept() {
  if ((def->isPath || def->isFence) && canPlace) {
    const CVec2i cell = PointFromVec2(position) / (float)world->objects.cellSize;
    const CVec2i turn = ClosestSide(PointFromVec2(position), def->orientations, world.get());
    CBuildingData *found = 0;
    if (world->objects.FindSolidBuilding(PointFromVec2(position) / (float)world->objects.cellSize, PointFromVec2(def->footprint), &found)) {
      const tBuildingType theirs = found->def->id, own = def->id;
      systems->cityManager->RemoveBuilding(found, false, false);
      if (theirs == own) return;
      systems->cityManager->RemoveBuilding(found, false, false);
    }
    if (existing) {
      systems->cityManager->PlaceBuilding(cell, turn, chosen, false, 1, existing);
      systems->bus->Send(new CCityPlacedBuildingEvent(chosen, joinsPaths, !unknown278, position));
    } else {
      joinsPaths = false;
      Cycle(0, 0);
    }
  }
}

void CTileBuildingOverlay::NextStored() {
  if (!existing) return;
  const std::vector<CBuildingData *> found = ((BuildingStorage *)systems->online130)->Find(BuildingNameFromId(existing->id));
  if (found.size() == 0) {
    existing = 0;
    joinsPaths = false;
    Cycle(0, 0);
  } else {
    for (size_t i = 0; i < found.size(); ++i)
      if (found[i] != existing) {
        existing = found[i];
        ((BuildingStorage *)systems->online130)->Take(existing);
        break;
      }
  }
  if (existing) def = existing->def;
}

bool CTileBuildingOverlay::CanPlaceHere() {
  if (position.x < 0 || position.y < 0 || position.x >= 3840 || position.y >= 3328) return false;
  if (!anySize) {
    const CVec2i size = PointFromVec2(def->footprint);
    unsigned tilesX = (unsigned)size.x >> 2;
    if (size.x & 3) ++tilesX;
    unsigned tilesY = (unsigned)size.y >> 2;
    if (size.y & 3) ++tilesY;
    const CVec2i first = PointFromVec2(position) / (float)world->tileSize;
    const CVec2i last = (PointFromVec2(position) + PointFromVec2(def->footprint - CVec2(1, 1)) * (float)world->objects.cellSize) / (float)world->tileSize;
    const CVec2i span = last - first;
    if (span.y >= (int)tilesY || span.x >= (int)tilesX || (span.x | span.y) < 0) return false;
  }
  if (IsBlocked(PointFromVec2(position), def)) return false;
  return TilesAllow(PointFromVec2(position), def);
}

bool CTileBuildingOverlay::IsBlocked(const CVec2i &position, const CBuildingDefinition *placed) {
  if (!placed) return false;
  if (def->decorationCategory == 4) return false;
  if (placed->isPath) {
    CBuildingData *found = 0;
    if (def->isPath) {
      const bool solid = world->objects.FindSolidBuilding(
          PointFromVec2(this->position) / (float)world->objects.cellSize, PointFromVec2(def->footprint), &found);
      if (moving && solid) return true;
      if (solid && found->def->id == def->id && joinsPaths && !moving) return true;
    }
    return false;
  }
  const CVec2i cell = position / (float)world->objects.cellSize;
  CVec2i turn(0, 0);
  if (placed->isFence) {
    turn = ClosestSide(position, placed->orientations, world.get());
    if (world->objects.HasFence(cell, PointFromVec2(placed->footprint), turn)) return true;
  }
  if (placed->decorationCategory == 4) {
    if (!world->objects.Find(cell + turn, PointFromVec2(placed->footprint), kObjectSolid, 0)) return true;
  }
  unsigned none = placed->canStackOn == false ? 0 : kObjectStackedOn;
  const bool stackedOn = placed->canBeStackedOn;
  if (world->objects.HasFenceInside(cell, PointFromVec2(placed->footprint))) return true;
  none = (placed->isFence == false && stackedOn == false) ? none : none | kObjectStacks;
  none |= kObjectFence | kObjectSolid;
  BuildingObject *here = world->objects.Find(cell, PointFromVec2(placed->footprint), kObjectPlain, none | kObjectFence | kObjectSolid);
  bool blocked = here != 0;
  if (placed->isFence && blocked) {
    BuildingObject *there = world->objects.Find(cell + turn, PointFromVec2(placed->footprint), kObjectPlain, none | kObjectFence | kObjectSolid);
    if (!there)
      blocked = false;
    else if (here->type == kObjectBuilding) {
      if (there->type == kObjectBuilding)
        blocked = here->building == there->building;
      else
        blocked = false;
    } else
      blocked = false;
  }
  return blocked;
}

bool CTileBuildingOverlay::TilesAllow(const CVec2i &position, const CBuildingDefinition *placed) {
  if (!placed) return false;
  bool near = placed->terrain.size() == 0;
  const CVec2i corner = position / (float)world->tileSize;
  for (int y = 0; y < placed->footprint.y; ++y)
    for (int x = 0; x < placed->footprint.x; ++x) {
      const int tileX = (int)(x * 0.25f) + corner.x;
      const int tileY = (int)(y * 0.25f) + corner.y;
      CTile *tile = world->GetTile(tileX + world->width * tileY);
      if (!tile) return false;
      if (!systems->cityManager->OwnsTile(tile->Position().x + world->width * tile->Position().y)) return false;
      const bool allowed = placed->AllowsTile(tile);
      if (allowed && !near)
        near = placed->HasTerrain(tile, world);
      else if (!allowed)
        return false;
    }
  return near;
}
