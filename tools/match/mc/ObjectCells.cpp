// What stands on the cells of the city map, and how paths and fences join. CBasePositionableObject and CBuildingData
// MATCH 0x8f511c _Z11RejoinPathsRK9GridPointP12CCityManagerP9CityState
// MATCH 0x8f3eb8 _Z13TurnFromIndexj
// MATCH 0x8f460c _ZNK12CObjectCells4FindERK9GridPointS2_jj
// MATCH 0x8f488c _Z12FindObjectOfRKNSt6__ndk16vectorIP10CityObjectNS_9allocatorIS2_EEEEPK8Building
// MATCH 0x8f4d74 _ZNK12CObjectCells17FindSolidBuildingERK9GridPointS2_PP8Building
// MATCH 0x8f4f80 _ZNK12CObjectCells14HasFenceInsideERK9GridPointS2_
// are in the binary, the other names are ours. The functions come from Game/Objects/ObjectFactory.cpp and its neighbours.
// MATCH 0x8f3e18 _Z11TurnToIndexRK9GridPoint
// MATCH 0x8f4c3c _Z11BuildingsOfRKNSt6__ndk16vectorIP10CityObjectNS_9allocatorIS2_EEEE
// MATCH 0x8f4e44 _ZNK12CObjectCells8HasFenceERK9GridPointS2_S2_
// MATCH 0x8f5330 _Z17PathConfigurationRK9GridPointRK12CObjectCells
// MATCH 0x8f63ac _Z12SetPathFrameP15CCompoundSpritet
// MATCH 0x73f3ec _ZNSt6__ndk16vectorIP8BuildingNS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
// SYM 0x15f0840 g_neighbours
// SYM 0x15f0a60 g_turns
#include "buildings.h"
#include "sprite.h"

extern const GridPoint g_neighbours[8];
extern const GridPoint g_turns[5];

int TurnToIndex(const GridPoint &turn) {
  for (int i = 0; i < 5; ++i)
    if (g_turns[i] == turn) return i;
  return 0;
}

const GridPoint TurnFromIndex(unsigned index) { return g_turns[index]; }

CityObject *CObjectCells::Find(const GridPoint &cell, const GridPoint &size, unsigned any, unsigned none) const {
  for (int y = cell.y; y < cell.y + size.y; ++y)
    for (int x = cell.x; x < cell.x + size.x; ++x) {
      std::vector<CityObject *>::const_iterator it = cells[width * y + x].begin();
      for (; it != cells[width * y + x].end(); ++it)
        if (*it && (any == 0 || ((*it)->flags & any)) && !((*it)->flags & none)) return *it;
    }
  return 0;
}

CityObject *FindObjectOf(const std::vector<CityObject *> &objects, const Building *b) {
  for (std::vector<CityObject *>::const_iterator it = objects.begin(); it != objects.end(); ++it)
    if (*it && (*it)->type == kObjectBuilding && (*it)->building == b) return *it;
  return 0;
}

// The buildings of a cell, and the decorations that are props.
std::vector<Building *> BuildingsOf(const std::vector<CityObject *> &objects) {
  std::vector<Building *> found;
  for (std::vector<CityObject *>::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    if (!*it) continue;
    switch ((*it)->type) {
      case kObjectBuilding: {
        Building *b = (*it)->building;
        if (b->def->decorationCategory != 4) found.push_back(b);
        break;
      }
      case kObjectProp:
        if ((*it)->state == 3) {
          Building *b = (*it)->building;
          if (b && b->def->decorationCategory == 4) found.push_back(b);
        }
        break;
    }
  }
  return found;
}

bool CObjectCells::FindSolidBuilding(const GridPoint &cell, const GridPoint &size, Building **found) const {
  for (int y = cell.y; y < cell.y + size.y; ++y)
    for (int x = cell.x; x < cell.x + size.x; ++x) {
      std::vector<CityObject *>::const_iterator it = cells[width * y + x].begin();
      for (; it != cells[width * y + x].end(); ++it)
        if (*it && (*it)->type == kObjectBuilding && ((*it)->flags & 4)) {
          *found = (*it)->building;
          return true;
        }
    }
  return false;
}

// Whether a fence with this turn stands in the area. An area over the edge has none.
bool CObjectCells::HasFence(const GridPoint &cell, const GridPoint &size, const GridPoint &turn) const {
  if (turn == GridPoint(0, 0)) return false;
  for (int y = cell.y; y < cell.y + size.y; ++y)
    for (int x = cell.x; x < cell.x + size.x; ++x) {
      if (x < 0 || y < 0 || x > width || y > height) return false;
      const std::vector<CityObject *> &here = cells[width * y + x];
      for (std::vector<CityObject *>::const_iterator it = here.begin(); it != here.end(); ++it)
        if (*it && (*it)->type == kObjectBuilding) {
          const Building *b = (*it)->building;
          if (b && b->def->isFence && Unpack(b->turn) == turn) return true;
        }
    }
  return false;
}

// Whether a fence runs through the area, between two of its cells.
bool CObjectCells::HasFenceInside(const GridPoint &cell, const GridPoint &size) const {
  for (int y = cell.y; y < cell.y + size.y; ++y)
    for (int x = cell.x; x < cell.x + size.x - 1; ++x) {
      if (HasFence(GridPoint(x, y), GridPoint(1, 1), GridPoint(1, 0))) return true;
      if (HasFence(GridPoint(x + 1, y), GridPoint(1, 1), GridPoint(-1, 0))) return true;
    }
  for (int x = cell.x; x < cell.x + size.x; ++x)
    for (int y = cell.y; y < cell.y + size.y - 1; ++y) {
      if (HasFence(GridPoint(x, y), GridPoint(1, 1), GridPoint(0, 1))) return true;
      if (HasFence(GridPoint(x, y + 1), GridPoint(1, 1), GridPoint(0, -1))) return true;
    }
  return false;
}

// The four sides first (north, east, south, west: the bits 1 to 8), then the corners.
const int kNeighbourOrder[8] = {0, 2, 4, 6, 1, 3, 5, 7};

// A corner only counts when both of its sides are joined.
inline void DropLooseCorners(unsigned short &joined) {
  if ((joined & 3) != 3) joined &= ~0x10;
  if ((joined & 9) != 9) joined &= ~0x80;
  if ((joined & 6) != 6) joined &= ~0x20;
  if ((joined & 0xc) != 0xc) joined &= ~0x40;
}

unsigned short PathConfiguration(const GridPoint &cell, const CObjectCells &cells) {
  unsigned short joined = 0;
  for (size_t i = 0; i < 8; ++i) {
    unsigned short which = kNeighbourOrder[i];
    GridPoint at = cell + g_neighbours[which];
    unsigned index = cells.width * at.y + at.x;
    if (index != 0 && index < cells.cells.size()) {
      const std::vector<CityObject *> &here = cells.cells[index];
      for (std::vector<CityObject *>::const_iterator it = here.begin(); it != here.end(); ++it)
        if (*it && (*it)->type == kObjectBuilding && (*it)->building && (*it)->building->def &&
            (*it)->building->def->isPath)
          joined |= 1 << i;
    }
  }
  DropLooseCorners(joined);
  return joined;
}

void SetPathFrame(CCompoundSprite *sprite, unsigned short joined) {
  if (!sprite) return;
  DropLooseCorners(joined);
  sprite->SetTime(joined * 0.1f);
}

// After a path is placed or removed: the paths in the nine cells around get the picture that joins them.
void RejoinPaths(const GridPoint &cell, CCityManager *manager, CityState *city) {
  for (int y = cell.y - 1; y <= cell.y + 1; ++y) {
    if (y < 0 || y >= city->objects.height) continue;
    for (int x = cell.x - 1; x <= cell.x + 1; ++x) {
      if (x < 0 || x >= city->objects.width) continue;
      const std::vector<CityObject *> &here = city->objects.cells[city->objects.width * y + x];
      for (std::vector<CityObject *>::const_iterator it = here.begin(); it != here.end(); ++it)
        if (*it && (*it)->type == kObjectBuilding && ((*it)->flags & 4)) {
          Building *b = (*it)->building;
          if (b && b->def && b->def->isPath) {
            unsigned joined = PathConfiguration(GridPoint(x, y), city->objects);
            b->configuration = manager->Graphics()->IndexOf(joined);
            city->UpdateGraphic(manager, b);
            break;
          }
        }
    }
  }
}
