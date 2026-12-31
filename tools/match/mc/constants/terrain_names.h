#pragma once
// Grounds, terrains, special terrains and special items, and the tiles around a tile.
#include <string>

static const std::string kGrounds[] = {"SnowGround", "GrassGround", "DesertGround", "WaterGround"};
static const std::string kTerrains[] = {
    "GrassTerrain", "ForestTerrain", "HeavyForestTerrain", "HillsTerrain", "MountainTerrain", "VolcanoTerrain", "SnowTerrain",
    "DesertTerrain", "RiverTerrain", "JungleTerrain", "RuinsTerrain", "LakeTerrain", "EdgeTerrain"};
static const std::string kSpecialTerrains[] = {
    "WattleTrees", "TranquilGlade", "Glacier", "Shipwreck", "PhaseCrystal", "StickySapPlant", "ConsecratedGround", "MOABGraveyard",
    "Caves", "HeliCrash", "BloonchipperBlueprint", "SubmarineAlliance", "EngineerRescue", "ForgottenGarden", "EventMission"};
static const std::string kSpecialItems[] = {
    "Invalid", "CityCash", "MagicBananaBag", "BlessedDart", "BananaReplicator", "RevengeStick", "PortableDartMonkey", "MagicCoinPurse",
    "EpicMagicCoinPurse", "LogisticalBoots", "MagicSpanner", "DarkTempleIdol", "BottleRocket", "PortalArtifact1", "PortalArtifact2",
    "PortalArtifact3", "PortalArtifact4", "PortalArtifact5", "BloonsdayDevice", "EnchantedBoomerang", "NinjaScrolls", "ShardOfEverfrost",
    "ExtraStickySubstance", "DragonKing", "EggScrambler", "HeartFruit", "GoldenEggScrambler"};
// The eight tiles around a tile, clockwise from the one above.
struct TileOffset {
  TileOffset(int x, int y) : x(x), y(y) {}
  int x, y;
};
static const TileOffset kNeighbours[] = {TileOffset(0, -1), TileOffset(1, -1), TileOffset(1, 0), TileOffset(1, 1),
                                         TileOffset(0, 1), TileOffset(-1, 1), TileOffset(-1, 0), TileOffset(-1, -1)};
