// The overlay that places a building in the city: may it stand here? CTileBuildingOverlay is the binary's name,
// the member names are ours.
// NEAR  0xac83c0 _Z11ClosestSideRK6CVec2ihPK15MonkeyCityWorld
// MATCH 0xacab98 _ZN20CTileBuildingOverlay12CanPlaceHereEv
// NEAR  0xacad58 _ZN20CTileBuildingOverlay9IsBlockedERK6CVec2iPK19CBuildingDefinition
// MATCH 0xacb0ac _ZN20CTileBuildingOverlay10TilesAllowERK6CVec2iPK19CBuildingDefinition
// ClosestSide: the original masks half the cell size to 16 bits before it makes it a float (1 instruction more).
// IsBlocked: the test of `moving` is made into a flag two instructions earlier.
#include <vector>
#include "buildings.h"
#include "game_event.h"

class CTileBuildingOverlay {
public:
  bool CanPlaceHere();                                                    // 0xacab98
  bool IsBlocked(const CVec2i &position, const CBuildingDefinition *def);     // 0xacad58
  bool TilesAllow(const CVec2i &position, const CBuildingDefinition *def);    // 0xacb0ac
  char pad0[0x158];
  GameSystems *systems;                         // +0x158
  char pad160[0xf8];
  boost::shared_ptr<MonkeyCityWorld> world;     // +0x258
  char pad268[0x1f];
  bool moving;                                  // +0x287, an existing building is moved
  char pad288[0x58];
  bool joinsPaths;                              // +0x2e0
  CBuildingDefinition *def;                     // +0x2e8
  char pad2f0[0x18];
  CVec2 position;                               // +0x308, pixels on the map
  char pad310[0x31];
  bool anySize;                                 // +0x341
};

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
