// Puts the buildings of a new or a saved city on its map. Names are ours.
// MATCH 0x7b7ba0 _Z22PlaceStartingBuildingsPK9CityThemeP12CCityManagerP15MonkeyCityWorldRK6CVec2iS8_
// MATCH 0x7b8308 _ZNK9SavedCity5BuildEP15MonkeyCityWorldP12CCityManagerPK9CityTheme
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
  bool Build(MonkeyCityWorld *city, CCityManager *manager, const CityTheme *theme) const;
  std::vector<int> ownedTiles;
  std::vector<Placed> buildings;       // +0x18
  std::vector<Collected> collected;    // +0x30
  std::vector<Timed> constructions;    // +0x48
  std::vector<Timed> repairs;          // +0x60
  std::vector<Timed> upgrades;         // +0x78
  std::vector<Timed> others;           // +0x90
  std::vector<Researched> research;    // +0xa8
};

CVec2i SizeForTurn(unsigned char turn);                                    // 0x8f3eb8, a table
void PlaceThemeBuilding(CCityManager *manager, BuildingId id, MonkeyCityWorld *city);  // 0x8f643c


void PlaceStartingBuildings(const CityTheme *theme, CCityManager *manager, MonkeyCityWorld *city, const CVec2i &corner, const CVec2i &size) {
  create_building(manager, *city, HashBuildingId("Windmill"), corner + CVec2i(0, 0), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  create_building(manager, *city, HashBuildingId("MonkeyDartHall"), corner + CVec2i(4, 0), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  create_building(manager, *city, HashBuildingId("MonkeyDartHall"), corner + CVec2i(8, 0), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  create_building(manager, *city, HashBuildingId("MonkeyTownHall"), corner + CVec2i(0, 4), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  create_building(manager, *city, HashBuildingId("MonkeyBank"), corner + CVec2i(0, 8), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  CBuildingData *farm = create_building(manager, *city, HashBuildingId("BananaFarm"), corner + CVec2i(4, 4), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  boost::shared_ptr<CCollectionTimer> timer = city->FindCollectionTimer(farm);
  timer->SetRemainder(timer->factoryLimit.Get() * 0.5f);
  for (int y = corner.y; y < corner.y + size.y; ++y)
    for (int x = corner.x; x < corner.x + size.x; ++x)
      if (!city->objects.Find(CVec2i(x, y), CVec2i(1, 1), true, false))
        create_building(manager, *city, HashBuildingId("DirtPath"), CVec2i(x, y), CVec2i(0, 0), false, true, false, false, CBuildingData::kNoResearch, 0, 0, 1, 0, false);
  PlaceThemeBuilding(manager, HashBuildingId(std::string(theme->building)), city);
}

bool SavedCity::Build(MonkeyCityWorld *city, CCityManager *manager, const CityTheme *theme) const {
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
    CVec2i cell(b->cell % city->objects.width, b->cell / city->objects.width);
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
    CBuildingData *made = create_building(manager, *city, b->id, cell, SizeForTurn(b->turn), false, finished, upgrading, repairing, other ? CBuildingData::kBloonResearch : CBuildingData::kNoResearch, start, end,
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
