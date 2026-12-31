#pragma once
// Kinds of buildings and of things on the city map.
#include <string>

static const std::string kInvalidBuilding = "INVALID BUILDING";
static const std::string kBuildingKinds[] = {"Tower", "Upgrade", "Special", "PVP", "Resource", "Decorations"};
static const std::string kPlacementKinds[] = {"Path", "Decor", "Fence", "Buildings", "Monkeys"};
