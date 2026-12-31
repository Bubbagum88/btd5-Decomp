// Puts the buildings of a new or a saved city on its map. Names are ours.
// MATCH 0x7b7ba0 _Z22PlaceStartingBuildingsPK9CityThemeP12CCityManagerP9CityStateRK9GridPointS8_
// MATCH 0x7b8308 _ZNK9SavedCity5BuildEP9CityStateP12CCityManagerPK9CityTheme
#include "buildings.h"
#include "city_tiles.h"
#include "collection_timer.h"

// Not traced. A building stands beside the city.
struct CityTheme {
  char pad0[0x248];
  std::string building;                // +0x248
};

struct SavedCity {
  struct Placed {
    int key;
    unsigned short cell;
    unsigned char turn;                // +0x6
    unsigned char unknown7;
    int id;                            // +0x8, -1 = none
  };
  struct Collected { int key, time; };
  struct Timed { int key, start, end; };
  struct Researched {
    int key;
    unsigned start, end;
    unsigned char path, tier;
  };
  bool Build(CityState *city, CCityManager *manager, const CityTheme *theme) const;
  std::vector<int> ownedTiles;
  std::vector<Placed> buildings;       // +0x18
  std::vector<Collected> collected;    // +0x30
  std::vector<Timed> constructions;    // +0x48
  std::vector<Timed> repairs;          // +0x60
  std::vector<Timed> upgrades;         // +0x78
  std::vector<Timed> others;           // +0x90
  std::vector<Researched> research;    // +0xa8
};

GridPoint SizeForTurn(unsigned char turn);                                    // 0x8f3eb8, a table
void PlaceThemeBuilding(CCityManager *manager, BuildingId id, CityState *city);  // 0x8f643c


void PlaceStartingBuildings(const CityTheme *theme, CCityManager *manager, CityState *city, const GridPoint &corner, const GridPoint &size) {
  CreateBuilding(manager, city, HashBuildingId("Windmill"), corner + GridPoint(0, 0), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  CreateBuilding(manager, city, HashBuildingId("MonkeyDartHall"), corner + GridPoint(4, 0), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  CreateBuilding(manager, city, HashBuildingId("MonkeyDartHall"), corner + GridPoint(8, 0), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  CreateBuilding(manager, city, HashBuildingId("MonkeyTownHall"), corner + GridPoint(0, 4), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  CreateBuilding(manager, city, HashBuildingId("MonkeyBank"), corner + GridPoint(0, 8), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  Building *farm = CreateBuilding(manager, city, HashBuildingId("BananaFarm"), corner + GridPoint(4, 4), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  boost::shared_ptr<CCollectionTimer> timer = city->FindCollectionTimer(farm);
  timer->SetRemainder(timer->factoryLimit.Get() * 0.5f);
  for (int y = corner.y; y < corner.y + size.y; ++y)
    for (int x = corner.x; x < corner.x + size.x; ++x)
      if (!city->objects.Find(GridPoint(x, y), GridPoint(1, 1), true, false))
        CreateBuilding(manager, city, HashBuildingId("DirtPath"), GridPoint(x, y), GridPoint(0, 0), false, true, 0, false, 0, 0, 0, 1, 0, false);
  PlaceThemeBuilding(manager, HashBuildingId(std::string(theme->building)), city);
}

bool SavedCity::Build(CityState *city, CCityManager *manager, const CityTheme *theme) const {
  if (buildings.empty()) return false;
  for (std::vector<int>::const_iterator it = ownedTiles.begin(); it != ownedTiles.end(); ++it) {
    CTile *tile = city->GetTile(*it);
    if (!tile) continue;
    tile->owned = true;
    if (tile->HasSpecial()) tile->top = city->sprites->Special2(tile->Special(), tile->Picture());
  }
  manager->ResetTotals();
  for (std::vector<Placed>::const_iterator b = buildings.begin(); b != buildings.end(); ++b) {
    if (b->id == -1) continue;
    const CBuildingDefinition *def = manager->FindDefinition(b->id);
    if (def && def->isWall) continue;
    GridPoint cell(b->cell % city->objects.width, b->cell / city->objects.width);
    bool finished = true, upgrading = false, repairing = false, other = false;
    int start = 0, end = 0;
    for (std::vector<Timed>::const_iterator t = constructions.begin(); t != constructions.end(); ++t)
      if (t->key == b->key) {
        start = t->start;
        end = t->end;
        finished = false;
        break;
      }
    for (std::vector<Timed>::const_iterator t = upgrades.begin(); t != upgrades.end(); ++t)
      if (t->key == b->key) {
        start = t->start;
        end = t->end;
        upgrading = true;
        break;
      }
    if (finished) {
      for (std::vector<Timed>::const_iterator t = repairs.begin(); t != repairs.end(); ++t)
        if (t->key == b->key) {
          start = t->start;
          end = t->end;
          repairing = true;
          break;
        }
      if (!repairing)
        for (std::vector<Timed>::const_iterator t = others.begin(); t != others.end(); ++t)
          if (t->key == b->key) {
            start = t->start;
            end = t->end;
            other = true;
            break;
          }
    }
    Building *made = CreateBuilding(manager, city, b->id, cell, SizeForTurn(b->turn), false, finished, upgrading, repairing, other ? 0x10 : 0, start, end,
                                    b->unknown7, 0, false);
    if (!made) continue;
    for (std::vector<Collected>::const_iterator c = collected.begin(); c != collected.end(); ++c)
      if (c->key == b->key) {
        made->lastCollected = c->time;
        break;
      }
    for (std::vector<Researched>::const_iterator r = research.begin(); r != research.end(); ++r)
      if (r->key == b->key) {
        StartTowerResearch(*manager->systems, made, r->path, r->tier, r->start, r->end);
        break;
      }
    city->UpdateGraphic(manager, made);
  }
  PlaceThemeBuilding(manager, HashBuildingId(std::string(theme->building)), city);
  return true;
}
