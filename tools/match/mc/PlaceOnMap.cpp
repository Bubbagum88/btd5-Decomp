// MATCH 0x8ee168 _Z14NeighbourTilesPK9CTileGridRK6CVec2iRK13NeighbourTestRKi
// NEAR  0x8edd9c _Z13UpdateCornersP15MonkeyCityWorldP5CTile
// NEAR  0x8ee5bc _Z13RemoveFromMapP12CCityManagerP15MonkeyCityWorldP13CBuildingDatabPv
// MATCH 0x8eed6c _ZNSt6__ndk16vectorIN5boost10shared_ptrI14BuildingObjectEENS_9allocatorIS4_EEE5eraseENS_11__wrap_iterIPKS4_EESB_
// MATCH 0x8eeeb0 _ZNSt6__ndk19remove_ifINS_11__wrap_iterIPN5boost10shared_ptrI14BuildingObjectEEEE8IsObjectEET_S9_S9_T0_
// Puts buildings on the city map and takes them off. From Game/Objects/ObjectFactory.cpp; BuildingObject and ActorObject
// are the binary's names, the others are ours.
#include <algorithm>
#include "buildings.h"
#include "city_tiles.h"
#include "sprite.h"

// A river or a coast picture needs to know which of the eight tiles around are the same.
enum NeighbourTest { kNeighbourOwned, kNeighbourLake };
const int kNeighbourBits[8] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80};

// Bits: north, east, south, west, north-east, south-east, south-west, north-west. The point is in cells.
int NeighbourTiles(const CTileGrid *grid, const CVec2i &cell, const NeighbourTest &test, const int &distance) {
  const CTile *here = grid->GetTile(cell * 0.25f);
  const CTile *north = grid->GetTile((cell + CVec2i(0, -distance)) * 0.25f);
  const CTile *east = grid->GetTile((cell + CVec2i(distance, 0)) * 0.25f);
  const CTile *south = grid->GetTile((cell + CVec2i(0, distance)) * 0.25f);
  const CTile *west = grid->GetTile((cell + CVec2i(-distance, 0)) * 0.25f);
  const CTile *northEast = grid->GetTile((cell + CVec2i(distance, -distance)) * 0.25f);
  const CTile *southEast = grid->GetTile((cell + CVec2i(distance, distance)) * 0.25f);
  const CTile *southWest = grid->GetTile((cell + CVec2i(-distance, distance)) * 0.25f);
  const CTile *northWest = grid->GetTile((cell + CVec2i(-distance, -distance)) * 0.25f);
  const CTile *around[8] = {north, east, south, west, northEast, southEast, southWest, northWest};
  int bits = 0;
  for (int i = 0; i < 8; ++i)
    if (around[i] && around[i] != here)
      if ((test == kNeighbourOwned && around[i]->owned) || (test == kNeighbourLake && around[i]->Terrain() == 11))
        bits |= kNeighbourBits[i];
  return bits;
}

// The corners of a tile get the trodden picture when a building stands on both tiles at that corner.
void UpdateCorners(MonkeyCityWorld *city, CTile *tile) {
  const CVec2i sides[4][3] = {
    {CVec2i(-1, 0), CVec2i(0, -1), CVec2i(0, 0)},
    {CVec2i(1, 0), CVec2i(0, 1), CVec2i(0, 0)},
    {CVec2i(-1, 0), CVec2i(0, 1), CVec2i(0, 0)},
    {CVec2i(1, 0), CVec2i(0, -1), CVec2i(0, 0)},
  };
  for (int corner = 0; corner < 4; ++corner) {
    bool both = true, found = true;
    for (size_t i = 0; i < 2 && found; ++i) {
      const CVec2i own(tile->Position());
      const CTile *next = city->GetTile(own + sides[corner][i]);
      if (next) {
        found = city->objects.Find(next->Position() * 4.f, PointFromVec2(CVec2(4, 4)), 1, 0x80) != 0;
        both &= found;
      } else {
        both = found = false;
      }
    }
    CTileSprite *sprite = both ? city->sprites->Overlay2(tile->GetOverlayOrder(corner), corner)
                               : city->sprites->Overlay(tile->GetOverlayOrder(corner), corner);
    tile->SetOverlay(corner, sprite, tile->GetOverlayOrder(corner));
  }
}

static inline void UpdateCornersAround(MonkeyCityWorld *city, const CBuildingData *b, const CVec2i &from, const CVec2i &size) {
  if (b->def->isWall) return;
  int h = size.y + 1;
  for (int x = from.x; x < from.x + (size.x + 1); ++x)
    for (int y = from.y; y < from.y + h; ++y) {
      CTile *tile;
      CVec2i at(0, 0);
      at = CVec2i(x + 1, y);
      if ((tile = city->GetTile(at))) UpdateCorners(city, tile);
      at = CVec2i(x, y + 1);
      if ((tile = city->GetTile(at))) UpdateCorners(city, tile);
      at = CVec2i(x - 1, y);
      if ((tile = city->GetTile(at))) UpdateCorners(city, tile);
      at = CVec2i(x, y - 1);
      if ((tile = city->GetTile(at))) UpdateCorners(city, tile);
    }
}

struct IsObject {
  IsObject(const BuildingObject *o) : object(o) {}
  bool operator()(boost::shared_ptr<BuildingObject> o) const { return o.get() == object; }
  const BuildingObject *object;
};
struct Spawner {
  char pad0[0x28];
  CBuildingData *building;                                  // +0x28
  char pad30[0x10];
  float duration;                                      // +0x40
  char pad44[8];
  float time;                                          // +0x4c
  void Stop();
};
inline void Spawner::Stop() { building = 0; time = duration - 1.f; }
struct ActorObject {
  void *unknown0;
  CBuildingData *building;                                  // +0x8
  boost::weak_ptr<Spawner> spawner;                    // +0x10
  Spawner *GetSpawner() const { return spawner.lock().get(); }
  void Stop() { if (boost::shared_ptr<Spawner> s = spawner.lock()) s->Stop(); }
};

struct IsActorOf {
  IsActorOf(const CBuildingData *b) : building(b) {}
  bool operator()(const boost::shared_ptr<ActorObject> &a) const { return a->building == building; }
  const CBuildingData *building;
};

void StopParticles(CBuildingData *b, void *world);          // 0xb1c608

void RemoveFromMap(CCityManager *manager, MonkeyCityWorld *city, CBuildingData *b, bool keepObjects, void *world) {
  const WidePoint cell = Unpack(b->cell);
  for (int y = 0; y < b->def->footprint.y; ++y)
    for (int x = 0; x < b->def->footprint.x; ++x) {
      int index = cell.x + x + (cell.y + y) * city->objects.width;
      BuildingObject *object = FindObjectOf(city->objects.cells[index], b);
      if (!object) continue;
      std::vector<BuildingObject *> &here = city->objects.cells[index];
      here.erase(std::remove(here.begin(), here.end(), object), city->objects.cells[index].end());
      if (keepObjects) continue;
      if (b->def->category == kBuildingDecorations) {
        if (b->def->isWall)
          city->stackedObjects.erase(std::remove_if(city->stackedObjects.begin(), city->stackedObjects.end(), IsObject(object)), city->stackedObjects.end());
        else
          city->resourceObjects.erase(std::remove_if(city->resourceObjects.begin(), city->resourceObjects.end(), IsObject(object)), city->resourceObjects.end());
      } else {
        city->buildingObjects.erase(std::remove_if(city->buildingObjects.begin(), city->buildingObjects.end(), IsObject(object)), city->buildingObjects.end());
      }
      if (b->def->isPath) RejoinPaths(cell, manager, city);
    }
  const CVec2i &at = cell;
  CVec2i from = at * 0.25f;
  CVec2i size = CVec2i(b->def->footprint.x, b->def->footprint.y) * 0.25f;
  int h = size.y + 1;
  for (int x = from.x; x < from.x + (size.x + 1); ++x)
    for (int y = from.y; y < from.y + h; ++y)
      if (!city->objects.Find(CVec2i(x, y) * 4.f, CVec2i(4, 4), 0, 0x80)) {
        CTile *tile = city->GetTile(CVec2i(x, y));
        if (tile) tile->ground = city->sprites->Ground(tile->terrain->ground, CVec2i(tile->Position()));
      }
  UpdateCornersAround(city, b, from, size);
  city->RemoveCollectionTimer(b);
  city->RemoveTimer(b);
  if (!b->def->spawnMonkey.empty()) {
    std::vector<boost::shared_ptr<ActorObject> >::iterator it =
        std::find_if(city->actors.begin(), city->actors.end(), IsActorOf(b));
    if (it != city->actors.end()) {
      if (*it) (*it)->Stop();
      city->actors.erase(it);
    }
  }
  if (!b->def->particles.empty()) {
    if (world) StopParticles(b, world);
    std::vector<CBuildingData *>::iterator it = std::find(city->particles.begin(), city->particles.end(), b);
    if (it != city->particles.end()) city->particles.erase(it);
    it = std::find(city->priorityParticles.begin(), city->priorityParticles.end(), b);
    if (it != city->priorityParticles.end()) city->priorityParticles.erase(it);
  }
}
