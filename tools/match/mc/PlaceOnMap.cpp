// NEAR  0x8ec278 _Z15create_buildingP12CCityManagerR15MonkeyCityWorldjRK6CVec2iS5_bbbbN13CBuildingData13eResearchTypeElliPS6_b
// MATCH 0x8ed55c _ZN5boost11make_sharedI14BuildingObjectJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// NEAR  0x8ed8f8 _Z11SetUpObjectP14BuildingObjectP12CCityManagerP15MonkeyCityWorld
// MATCH 0x8edf58 _Z12SpawnMonkeysRNSt6__ndk16vectorIN5boost10shared_ptrI13MonkeySpawnerEENS_9allocatorIS4_EEEEP13CBuildingDataffibibb6CVec2iSB_
// MATCH 0x8ee168 _Z14NeighbourTilesPK9CTileGridRK6CVec2iRK13NeighbourTestRKi
// NEAR  0x8edd9c _Z13UpdateCornersP15MonkeyCityWorldP5CTile
// NEAR  0x8ee5bc _Z13RemoveFromMapP12CCityManagerP15MonkeyCityWorldP13CBuildingDatabPv
// MATCH 0x8eed6c _ZNSt6__ndk16vectorIN5boost10shared_ptrI14BuildingObjectEENS_9allocatorIS4_EEE5eraseENS_11__wrap_iterIPKS4_EESB_
// MATCH 0x8eeeb0 _ZNSt6__ndk19remove_ifINS_11__wrap_iterIPN5boost10shared_ptrI14BuildingObjectEEEE8IsObjectEET_S9_S9_T0_
// MATCH 0x8ef924 _ZN5boost11make_sharedI13MonkeySpawnerJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8f0c94 _ZNSt6__ndk16vectorIN5boost10shared_ptrI13MonkeySpawnerEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// MATCH 0x8ed654 _ZNSt6__ndk16vectorIP14BuildingObjectNS_9allocatorIS2_EEE6insertENS_11__wrap_iterIPKS2_EEOS2_
// MATCH 0x8efddc _ZN5boost11make_sharedI13CBuildingDataJR6CVec2iRP19CBuildingDefinitionRjRiRmRlEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8eff6c _ZN5boost11make_sharedI13CBuildingDataJR6CVec2iRP19CBuildingDefinitionRjRiRlS9_EEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8f0530 _ZNSt6__ndk16vectorIN5boost10shared_ptrI14BuildingObjectEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// MATCH 0x752f24 _ZNSt6__ndk16vectorIN5boost10shared_ptrI13CBuildingDataEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// MATCH 0x781130 _ZNSt6__ndk16vectorIP14BuildingObjectNS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// MATCH 0x8f03a0 _ZNSt6__ndk114__split_bufferIP14BuildingObjectRNS_9allocatorIS2_EEE9push_backEOS2_
// MATCH 0x8f01d0 _ZN5boost6detail18sp_counted_impl_pdIP14BuildingObjectNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x8f0264 _ZN5boost6detail18sp_counted_impl_pdIP14BuildingObjectNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x8f02f8 _ZN5boost6detail18sp_counted_impl_pdIP14BuildingObjectNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x8f037c _ZN5boost6detail18sp_counted_impl_pdIP14BuildingObjectNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x8f0398 _ZN5boost6detail18sp_counted_impl_pdIP14BuildingObjectNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x8f0b18 _ZN5boost6detail18sp_counted_impl_pdIP13MonkeySpawnerNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x8f0b90 _ZN5boost6detail18sp_counted_impl_pdIP13MonkeySpawnerNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x8f0c08 _ZN5boost6detail18sp_counted_impl_pdIP13MonkeySpawnerNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x8f0c70 _ZN5boost6detail18sp_counted_impl_pdIP13MonkeySpawnerNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x8f0c8c _ZN5boost6detail18sp_counted_impl_pdIP13MonkeySpawnerNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// create_building: same blocks and calls as the original and 36 bytes shorter; the registers the manager and the
// picture store live in differ, and with them where the clean-up code sits.
// SetUpObject: all but the choice of the picture of a port on a lake is the same; there the tests are grouped differently.
// Puts buildings on the city map and takes them off. From Game/Objects/ObjectFactory.cpp; BuildingObject and ActorObject
// are the binary's names, the others are ours.
#include <algorithm>
#include <cstdlib>
#include <boost/make_shared.hpp>
#include "buildings.h"
#include "city_tiles.h"
#include "city_actors.h"
#include "sprite.h"
#include "events.h"
#include "report.h"
#include "resource_upgrades.h"
#include "string_helper.h"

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

__attribute__((always_inline)) static inline void UpdateCornersAround(MonkeyCityWorld *city, const CBuildingDefinition *def, const CVec2i &from, const CVec2i &size) {
  if (def->isWall) return;
  int h = size.y + 1;
  for (int x = from.x; x <= from.x + size.x; ++x)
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
inline void ActorObject::Stop() { building = 0; time = duration - 1.f; }
struct IsActorOf {
  IsActorOf(const CBuildingData *b) : building(b) {}
  bool operator()(const boost::shared_ptr<MonkeySpawner> &a) const { return a->building == building; }
  const CBuildingData *building;
};

void RestartSpawner(std::vector<boost::shared_ptr<MonkeySpawner> > &spawners, const CObjectCells &cells, CBuildingData *b);   // 0xb1c2ec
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
  UpdateCornersAround(city, b->def, from, size);
  city->RemoveCollectionTimer(b);
  city->RemoveTimer(b);
  if (!b->def->spawnMonkey.empty()) {
    std::vector<boost::shared_ptr<MonkeySpawner> >::iterator it =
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

// Sends a Monkey out of the building every now and then.
void SpawnMonkeys(std::vector<boost::shared_ptr<MonkeySpawner> > &spawners, CBuildingData *building, float unknown, float interval, int duration,
                  bool startNow, int limit, bool unknown61, bool vehicle, CVec2i from, CVec2i to) {
  boost::shared_ptr<MonkeySpawner> spawner = boost::make_shared<MonkeySpawner>();
  spawner->unknown0 = unknown;
  spawner->interval = interval;
  spawner->kind = vehicle ? 3 : 0;
  spawner->actorName = "monkey_basic";
  spawner->unknown5c = 15;
  spawner->building = building;
  spawner->duration = duration;
  spawner->unknown61 = unknown61;
  spawner->hasBuilding = building != 0;
  spawner->fromX = from.x;
  spawner->fromY = from.y;
  spawner->toX = to.x;
  spawner->toY = to.y;
  spawner->time = startNow ? (float)duration : 0;
  spawner->startNow = startNow;
  spawner->limit = limit;
  spawners.push_back(spawner);
}

extern const float kPortFrames[8] __attribute__((visibility("hidden")));   // 0xf80e30

// Picks the picture of an object that depends on what is around it: walls, bridges, turned buildings and ports.
void SetUpObject(BuildingObject *object, CCityManager *manager, MonkeyCityWorld *world) {
  CBuildingData *b = object->building;
  const CBuildingDefinition *def = b->def;
  const WidePoint cell = Unpack(b->cell);
  const WidePoint turn = Unpack(b->turn);
  const CVec2i tileAt = static_cast<const CVec2i &>(cell) * 0.25f;
  CTile *tile = world->GetTile(tileAt);
  if (def->isWall) {
    int neighbours = NeighbourTiles(world, cell, kNeighbourOwned, 1);
    int frame = manager->Graphics()->WallFrame(neighbours);
    object->frame = frame;
  }
  if (tile && def->hasRiverConfig && tile->Terrain() == kRiverTerrain) object->frame = tile->words.bits.picture;
  if (def->orientations) object->frame = manager->Graphics()->TurnFrame(turn);
  if (def->id == HashBuildingId("Port") && tile) {
    switch (tile->Terrain()) {
    case 8:
      if (b->built && !b->damaged) object->frame = kPortFrames[tile->words.bits.picture];
      break;
    case 11: {
      int lake = NeighbourTiles(world, cell, kNeighbourLake, 4);
      bool north = lake & 1, east = lake & 2, south = lake & 4, west = lake & 8;
      if (north && east)
        object->frame = 0;
      else if (north && !east && !south && !west)
        object->frame = 0;
      else if (!west && !east && !south && !north)
        object->frame = 0;
      else if (west && north)
        object->frame = 1;
      else if (!south && !east && west && !north)
        object->frame = 1;
      else if (south && west)
        object->frame = 2;
      else if (!north && south && !west && !east)
        object->frame = 2;
      else if (east && south)
        object->frame = 3;
      else if (!north && east && !south && !west)
        object->frame = 3;
      break;
    }
    }
  }
}

static inline const char *ResearchName(CBuildingData::eResearchType research) {
  switch (research) {
    case CBuildingData::kTowerResearch: return "tower_research";
    case CBuildingData::kBloonResearch: return "bloon_research";
    default: return "unknown";
  }
}

// The record of a building, added to the city. A new building starts its construction now.
static inline boost::shared_ptr<CBuildingData> CreateData(CCityManager *manager, MonkeyCityWorld &world, CVec2i at, tBuildingType id,
                                                          CBuildingDefinition *def, time_t start, time_t end, int32 level, bool isNew, bool built,
                                                          bool damaged, bool improving, CBuildingData::eResearchType research) {
  boost::shared_ptr<CBuildingData> data;
  if (isNew) {
    unsigned long now = g_clock.Seconds();
    time_t done = now + def->repairMinutes.Get() * 60;
    data = boost::make_shared<CBuildingData>(at, def, id, level, now, done);
    built = def->repairMinutes.Get() == 0;
    data->SetBuilt(built);
  } else {
    const time_t now = g_clock.Seconds();
    if (start > now + 432000) {
      // A timer that starts five days or more from now: the clock of the device was wrong when it was saved.
      const time_t ahead = start - now;
      end = end - start + now;
      start = now;
      Reporter::Get()->Send(ReportEvent("brokenBuildingTime")
                                .With("state", !built ? "building"
                                               : damaged ? "damaged"
                                               : improving ? "upgrading"
                                               : ResearchName(research))
                                .Add("aheadByDays", (int)(ahead / 86400))
                                .With("buildingType", def->name),
                            1, 0, 2);
    }
    data = boost::make_shared<CBuildingData>(at, def, id, level, start, end);
    data->SetBuilt(built);
    data->SetDamaged(damaged);
    data->SetImproving(improving);
    data->SetResearch(research);
  }
  if (data->def->category == kBuildingDecorations)
    world.resources.push_back(data);
  else
    world.buildings.push_back(data);
  manager->AddPowerUsed(*data);
  if (built) manager->AddBuildingEffects(data.get());
  return data;
}

CBuildingData *create_building(CCityManager *const manager, MonkeyCityWorld &world, const tBuildingType type, const CVec2i &cell, const CVec2i &turn,
                               const bool isNew, const bool built, const bool damaged, const bool improving,
                               const CBuildingData::eResearchType research, const time_t start, const time_t end, const int32 level,
                               CBuildingData *const existing, bool dataOnly) {
  CBuildingDefinition *def = const_cast<CBuildingDefinition *>(manager->FindDefinition(type));
  boost::shared_ptr<CBuildingGraphicStore> graphics = manager->Graphics();
  if (!def) {
    LogProblem(0, StringHelper::Format("Unknown building type %u", type).c_str(), "Game/Objects/ObjectFactory.cpp",
               "CBuildingData *create_building(CCityManager *const, MonkeyCityWorld &, const tBuildingType, const CVec2i &, const CVec2i &, const bool, "
               "const bool, const bool, const bool, const CBuildingData::eResearchType, const time_t, const time_t, const int32, CBuildingData *const, bool)",
               0x134);
    return 0;
  }
  const CVec2 footprint = def->footprint;
  const int width = footprint.x, height = footprint.y;
  CBuildingData *b = existing;
  if (!existing) {
    b = CreateData(manager, world, cell, type, def, start, end, level, isNew, built, damaged, improving, research).get();
    if (dataOnly) return b;
  } else {
    existing->cell.x = cell.x;
    existing->cell.y = cell.y;
  }
  AddBuildingTimer(*manager->systems, b);
  const CResourceBuildingUpgradeDefinition *upgrade = manager->FindResourceUpgrade(b->id);
  AddCollectionTimer(manager->systems, b, upgrade ? upgrade->FindTier(b->level)->value.Get() : 0);
  b->turn.x = turn.x;
  b->turn.y = turn.y;
  CObjectCells &grid = world.objects;
  const int left = grid.cellSize * cell.x, top = grid.cellSize * cell.y;
  for (int x = cell.x; x < cell.x + width; ++x) {
    if (def->isWall) continue;
    for (int y = cell.y; y < cell.y + height; ++y) {
      CTile *tile = world.GetTile(CVec2i(x, y) * 0.25f);
      tile->ground = world.sprites->Ground(tile->Terrain(), tile->Ground(), CVec2i(tile->Position()));
    }
  }
  for (int j = 0; j < height; ++j)
    for (int i = 0; i < width; ++i) {
      const int x = cell.x + i, y = cell.y + j;
      boost::shared_ptr<BuildingObject> object = boost::make_shared<BuildingObject>();
      const bool large = width > 1 || height > 1;
      object->offset = CVec2(left + i * (float)grid.cellSize, top + j * (float)grid.cellSize);
      object->type = kObjectBuilding;
      object->building = b;
      if (def->decorationCategory != 4) object->flags = kObjectPlain;
      if (def->decorationCategory == 4) object->flags |= kObjectRoad;
      if (def->decorationCategory == kNoDecoration || def->decorationCategory == 3 || large) object->flags |= kObjectLarge;
      if (def->isPath) object->flags |= kObjectSolid;
      if (def->isFence) object->flags |= kObjectFence | kObjectFenceSide;
      if (def->canBeStackedOn) object->flags |= kObjectStackedOn;
      if (def->canStackOn) object->flags |= kObjectStacks;
      if (def->isWall) object->flags |= kObjectWall;
      if (j == height - 1 && i == width - 1 && def->decorationCategory != 4) {
        int configuration = 0;
        if (def->isPath) configuration = CBuildingGraphicStore::IndexOf(PathConfiguration(cell, grid));
        object->spriteOffset = CVec2((-width * 0.5f + 1.f) * grid.cellSize, grid.cellSize);
        b->configuration = configuration;
        boost::shared_ptr<CBasePositionableObject> sprite = graphics->Get(type, b->level, configuration, -1);
        object->sprite = sprite;
      }
      std::vector<BuildingObject *> &here = grid.cells[x + grid.width * y];
      if (def->canBeStackedOn)
        here.insert(here.begin(), object.get());
      else
        here.push_back(object.get());
      if (def->isWall)
        world.stackedObjects.push_back(object);
      else if (def->category == kBuildingDecorations)
        world.resourceObjects.push_back(object);
      else
        world.buildingObjects.push_back(object);
      if (def->isPath) RejoinPaths(cell, manager, &world);
      SetUpObject(object.get(), manager, &world);
    }
  const CVec2i size = CVec2i(width, height) * 0.25f;
  const CVec2i from = cell * 0.25f;
  UpdateCornersAround(&world, def, from, size);
  if (!def->spawnMonkey.empty()) {
    if (def->decorationCategory == 4)
      SpawnMonkeys(world.actors, b, 10, rand() % 30 + 60, rand() % 20 + 100, true, -1, true, true, CVec2i(0, 0), CVec2i(0, 0));
    else
      SpawnMonkeys(world.actors, b, 10, rand() % 30 + 60, rand() % 20 + 100, true, -1, false, false, CVec2i(0, 0), CVec2i(0, 0));
  } else if (!def->spawnMonkey.empty() && def->decorationCategory == 4) {
    RestartSpawner(world.actors, grid, b);
  }
  if (!def->particles.empty()) world.particles.push_back(b);
  world.UpdateGraphic(manager, b);
  return b;
}
