// A kind of building: where it can stand, and the names of the categories.
// MATCH 0x2a2db8 _GLOBAL__sub_I_BuildingDefinition.cpp
// MATCH 0x787778 _Z20BuildingCategoryText17eBuildingCategory
// MATCH 0x787798 _Z22DecorationCategoryText19eDecorationCategory
// MATCH 0x788234 _Z18BuildingNameFromIdRKj
// MATCH 0x786c44 _ZNK19CBuildingDefinition10AllowsTileEPK5CTile
// MATCH 0x786f60 _ZNK19CBuildingDefinition10HasTerrainEPK5CTileN5boost10shared_ptrI15MonkeyCityWorldEE
// MATCH 0x786304 _ZN19CBuildingDefinitionC1Ev
// MATCH 0x7873f4 _ZNK19CBuildingDefinition14TowerNameCountEv
// MATCH 0x787520 _ZNK19CBuildingDefinition16RequirementCountEv
// MATCH 0x78753c _ZNK19CBuildingDefinition14GetRequirementEi
// MATCH 0x78764c _ZNK19CBuildingDefinition12TerrainCountEv
// MATCH 0x787668 _ZNK19CBuildingDefinition10GetTerrainEi
// MATCH 0x7877b8 _Z26BuildingCategoryFromStringNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x787ad8 _Z20BuildingCategoryName17eBuildingCategory
// MATCH 0x787be4 _Z28DecorationCategoryFromStringNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x788074 _Z22DecorationCategoryName19eDecorationCategory
// MATCH 0x7882b0 _Z14GetBuildingIdsv
#include <boost/system/error_code.hpp>
#include "constants/building_kinds.h"
#include "constants/log_channels.h"
#include "constants/terrain_names.h"
#include <algorithm>
#include "buildings.h"
#include "tile_grid.h"

std::string TerrainName(const int &terrain);         // 0x8619b4
std::string SpecialTerrainName(const int &special);  // 0x861bcc
extern std::map<std::string, BuildingId> g_buildingIds __attribute__((visibility("default")));

enum { kRiver = 8, kOcean = 11 };

CBuildingDefinition::CBuildingDefinition()
    : id(-1), aircraftParticles(false), aircraftSpeed(1), cash(0), bloonstones(0), repairMinutes(0), minLevel(0), maxCount(0),
      levelsPerExtra(0), power(0), xp(0), towers(0), category(kBuildingNoCategory), displayCategory(kBuildingNoCategory),
      decorationCategory(kNoDecoration), canBuild(true), canStore(false), isPath(false), forcedConfiguration(-1), forceNoFlip(false),
      isFence(false), isWall(false), canBeStackedOn(false), canStackOn(true), hasRiverConfig(false), orientations(0), priority(false) {}

bool CBuildingDefinition::AllowsTile(const CTile *tile) const {
  if (!tile) return true;
  if (disallowTerrain.empty()) return true;
  std::string name;
  if (tile->HasSpecial()) {
    name = SpecialTerrainName(tile->Special());
    if (std::find(disallowTerrain.begin(), disallowTerrain.end(), name) != disallowTerrain.end()) return false;
  }
  name = TerrainName(tile->Terrain());
  return std::find(disallowTerrain.begin(), disallowTerrain.end(), name) == disallowTerrain.end();
}

bool CBuildingDefinition::HasTerrain(const CTile *tile, boost::shared_ptr<MonkeyCityWorld> grid) const {
  if (!tile) return false;
  if (terrain.empty()) return false;
  if (std::find(terrain.begin(), terrain.end(), "WaterEdge") != terrain.end()) {
    if (tile->Terrain() != kRiver && tile->Terrain() != kOcean) {
      for (int x = -1; x < 2; ++x)
        for (int y = -1; y < 2; ++y) {
          if (x == 0 && y == 0) continue;
          CVec2i at = CVec2i(tile->Position()) + CVec2i(x, y);
          CTile *other = grid->GetTile(at);
          if (other->Terrain() == kRiver || other->Terrain() == kOcean) return true;
        }
    }
  }
  std::string name;
  if (tile->HasSpecial()) {
    name = SpecialTerrainName(tile->Special());
    if (std::find(terrain.begin(), terrain.end(), name) != terrain.end()) return true;
  }
  name = TerrainName(tile->Terrain());
  return std::find(terrain.begin(), terrain.end(), name) != terrain.end();
}

int CBuildingDefinition::TowerNameCount() const { return towerNames.size(); }

int CBuildingDefinition::RequirementCount() const { return requirements.size(); }

std::string CBuildingDefinition::GetRequirement(int i) const {
  if (i < 0 || i >= (int)requirements.size()) return "NONE";
  return requirements[i];
}

int CBuildingDefinition::TerrainCount() const { return terrain.size(); }

std::string CBuildingDefinition::GetTerrain(int i) const {
  if (i < 0 || i >= (int)terrain.size()) return "NONE";
  return terrain[i];
}

// Texts of the categories.
int BuildingCategoryText(eBuildingCategory category) {
  static const int kTexts[] = {2354, 2355, 2356, 2357, 2358, 2359};
  if (category >= 0 && category < kBuildingCategoryCount) return kTexts[category];
  return 0;
}

int DecorationCategoryText(eDecorationCategory category) {
  static const int kTexts[] = {2360, 2361, 2362, 2363, 2364};
  if (category >= 0 && category < kDecorationCategoryCount) return kTexts[category];
  return 0;
}

eBuildingCategory BuildingCategoryFromString(std::string name) {
  for (int i = 0; i < kBuildingCategoryCount; ++i)
    if (name == kBuildingKinds[i]) return (eBuildingCategory)i;
  return kBuildingCategoryCount;
}

std::string BuildingCategoryName(eBuildingCategory category) {
  if (category >= 0 && category < kBuildingCategoryCount) return kBuildingKinds[category];
  return "INVALID";
}

eDecorationCategory DecorationCategoryFromString(std::string name) {
  for (int i = 0; i < kDecorationCategoryCount; ++i)
    if (name == kPlacementKinds[i]) return (eDecorationCategory)i;
  return kNoDecoration;
}

std::string DecorationCategoryName(eDecorationCategory category) {
  if (category >= 0 && category < kDecorationCategoryCount) return kPlacementKinds[category];
  return "INVALID";
}

const std::string &BuildingNameFromId(const BuildingId &id) {
  for (std::map<std::string, BuildingId>::const_iterator it = g_buildingIds.begin(); it != g_buildingIds.end(); it++)
    if (it->second == id) return it->first;
  return kInvalidBuilding;
}

const std::map<std::string, BuildingId> &GetBuildingIds() { return g_buildingIds; }
