// City buildings and CCityManager. Class name from the binary, offsets from the
// disassembly, member names ours.
#pragma once
#include <string>
#include <vector>
#include <map>
#include <array>
#include <algorithm>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/unordered_map.hpp>
#include <boost/weak_ptr.hpp>
#include "attack_context.h"
#include "bloon_research.h"
#include "definition_factory.h"
#include "game_event.h"
#include "special_terrain.h"
#include "targeting_filter.h"
#include "tile_grid.h"
#include "tower_modifiers.h"
#include "tower_research.h"

typedef unsigned BuildingId;   // FNV-1a hash of the building's name
typedef BuildingId tBuildingType;   // the binary's name
typedef int int32;

enum eBuildingCategory {
  kBuildingNoCategory = -1,
  kBuildingTower, kBuildingUpgrade, kBuildingSpecial, kBuildingPVP, kBuildingResource, kBuildingDecorations,
  kBuildingCategoryCount
};
enum eDecorationCategory { kNoDecoration = -1, kDecorationCategoryCount = 5 };
eBuildingCategory BuildingCategoryFromString(std::string name);      // 0x7877b8
eDecorationCategory DecorationCategoryFromString(std::string name);  // 0x787be4
std::string BuildingCategoryName(eBuildingCategory category);        // 0x787ad8
std::string DecorationCategoryName(eDecorationCategory category);    // 0x788074

// One building of BuildingData*.json. The class name is in the binary.
struct CBuildingDefinition {
  CBuildingDefinition();                        // 0x786304
  int RequirementCount() const;                 // 0x787520
  std::string GetRequirement(int i) const;      // 0x78753c
  bool AllowsTile(const CTile *tile) const;     // 0x786c44
  bool HasTerrain(const CTile *tile, boost::shared_ptr<struct MonkeyCityWorld> grid) const;  // 0x786f60, stands on or near a terrain of the list; false for an empty list
  int TowerNameCount() const;                   // 0x7873f4
  std::string GetTowerName(int i) const;        // 0x787410
  int TerrainCount() const;                     // 0x78764c
  std::string GetTerrain(int i) const;          // 0x787668
  int ResearchLevel(const GameSystems &systems) const;  // 0x713f74
  BuildingId id;
  std::string name;              // +0x8
  unsigned long kind;            // +0x20, one bit per kind; the tower type for tower buildings
  std::string spawnMonkey;       // +0x28
  std::string aircraft;          // +0x40, flies around the building
  bool aircraftParticles;        // +0x58
  float aircraftSpeed;           // +0x5c
  ObfuscatedInt cash;            // +0x60
  ObfuscatedInt bloonstones;     // +0x70
  std::string productId;         // +0x80, only for sale in the store
  std::string requiredEvent;     // +0x98
  ObfuscatedInt repairMinutes;   // +0xb0, also the time to build
  ObfuscatedInt minLevel;        // +0xc0
  ObfuscatedInt maxCount;        // +0xd0, negative = no limit
  ObfuscatedInt levelsPerExtra;  // +0xe0
  ObfuscatedInt power;           // +0xf0
  ObfuscatedInt xp;              // +0x100
  ObfuscatedInt towers;          // +0x110, how many towers it gives in battles
  CVec2 footprint;                // +0x120, cells
  std::vector<std::string> terrain;          // +0x128, must be near
  std::vector<std::string> disallowTerrain;  // +0x140
  std::vector<std::string> requirements;     // +0x158, buildings
  std::vector<std::string> towerNames;       // +0x170, for category 1
  std::vector<std::string> buildingUpgrades;  // +0x188
  std::vector<eSpecialTerrainType> specialItems;  // +0x1a0, a tile with each of these special terrains
  eBuildingCategory category;    // +0x1b8, 0 = gives towers, 1 = towers are researched here
  eBuildingCategory displayCategory;// +0x1bc
  eDecorationCategory decorationCategory; // +0x1c0
  std::string graphic;           // +0x1c8, a format with the level
  std::string sound;             // +0x1e0
  bool canBuild, canStore, isPath;  // +0x1f8
  int forcedConfiguration;       // +0x1fc
  bool forceNoFlip, isFence, isWall, canBeStackedOn, canStackOn, hasRiverConfig;  // +0x200
  unsigned char orientations;    // +0x206, bits
  std::string particles;         // +0x208
  bool priority;                 // +0x220
};

// Why a building can't be placed. Zero = it can.
enum BuildBlocker {
  kNeedsSpecialItem = 1, kNeedsLevel = 2, kNeedsBuilding = 4, kLimitReached = 8,
  kNeedsCash = 0x10, kNeedsBloonstones = 0x20, kNeedsPower = 0x40,
};

BuildingId HashBuildingId(const std::string &name);   // 0x788180
const std::string &BuildingNameFromId(const BuildingId &id);      // 0x788234

// Points packed in a building. The compiler's code needs fields like these; the types are ours.
struct ShortPoint { short x, y; };
struct BytePoint { signed char x, y; };
struct BitPoint { unsigned x : 16, y : 16; };
struct WidePoint {
  WidePoint() {}
  WidePoint(int x_, int y_) : x(x_), y(y_) {}
  bool operator==(const CVec2i &o) const { return x == o.x && y == o.y; }
  operator const CVec2i &() const { return reinterpret_cast<const CVec2i &>(*this); }
  long x : 32, y : 32;
};
inline WidePoint Unpack(const ShortPoint &p) {
  const BitPoint &bits = reinterpret_cast<const BitPoint &>(p);
  WidePoint v;
  v.x = (short)bits.x;
  v.y = (short)bits.y;
  return v;
}
struct ByteBits { unsigned short x : 8, y : 8; };
inline WidePoint Unpack(const BytePoint &p) {
  const ByteBits &bits = reinterpret_cast<const ByteBits &>(p);
  WidePoint v;
  v.x = (signed char)bits.x;
  v.y = (signed char)bits.y;
  return v;
}

struct CBuildingData {
  enum eResearchType { kNoResearch = 0, kTowerResearch = 8, kBloonResearch = 0x10 };
  CBuildingData(const CVec2i &at, CBuildingDefinition *def, tBuildingType id, int level, time_t start, time_t end);   // 0x786240
  CBuildingDefinition *def;
  unsigned long lastCollected;   // +0x8, seconds
  unsigned long start, end;       // +0x10, seconds
  BuildingId id;                 // +0x20
  ShortPoint cell;               // +0x24
  BytePoint turn;                // +0x28, one of g_turns
  signed char configuration;     // +0x2a, how a path joins its neighbours
  signed char level;             // +0x2b
  struct { unsigned char path : 4, tier : 4; } research;  // +0x2c
  enum { kBuilt = 1, kDamaged = 2, kImproving = 4, kResearching = 8, kUpgrading = 0x10, kAbducted = 0x20 };
  union {
    struct {
      unsigned char built : 1, damaged : 1, improving : 1, researching : 1, upgrading : 1, abducted : 1;
    };
    unsigned char flags;         // +0x2d
  };
  unsigned number;               // +0x30, for its timers in saved files; improving = a resource upgrade runs, abducted = Monkeys from Space
  bool unknown34;
  void SetFlag(unsigned char flag, bool on) {
    if (on)
      flags |= flag;
    else
      flags &= ~flag;
  }
  void SetBuilt(bool on) { SetFlag(kBuilt, on); }
  void SetDamaged(bool on) { SetFlag(kDamaged, on); }
  void SetImproving(bool on) { SetFlag(kImproving, on); }
  void SetResearch(eResearchType type) {
    switch (type) {
    case kBloonResearch:
      researching = 0;
      upgrading = 1;
      break;
    case kTowerResearch:
      researching = 1;
      upgrading = 0;
      break;
    default:
      researching = 0;
      upgrading = 0;
      break;
    }
  }
};

class CBuildingTimer {
public:
  long GetRemaining() const;
  bool IsDone() const;                                  // 0x89e330, never while the Monkeys are abducted
  void Reset(int elapsed, int length);
  char pad0[0x108];
  CBuildingData *building;            // +0x108
  char pad110[0x10];
  unsigned long endTime;         // +0x120, seconds
  int duration;                  // +0x128
};

struct TimerEntry {
  boost::shared_ptr<CBuildingTimer> timer;
  boost::function<void()> onDone;  // +0x10
};

// Which tiles of the city map can be seen. The name is ours.
class CFogOfWar {
public:
  int Visibility(const int &x, const int &y) const;    // 0x85ac84, 0 = hidden
  void Set(const int &x, const int &y, const int &visibility);   // 0x85ab24
  void UpdateTexture();                                // 0x85ac48
};

enum BuildingFilter {   // our names, for MonkeyCityWorld::FindBuilding
  kNotBuilt, kDamaged, kWorking, kImproving, kWorking2, kBuilt
};

// Something that stands on a cell of the map: one per cell of a building. The class name is in the binary, the
// members are ours. An ActorObject starts with the same fields.
enum CityObjectType { kObjectProp = 1, kObjectBuilding = 2, kObjectOther = 4 };
enum {   // BuildingObject::flags
  kObjectPlain = 1, kObjectFenceSide = 2, kObjectSolid = 4, kObjectFence = 8, kObjectStackedOn = 0x20, kObjectStacks = 0x40,
  kObjectWall = 0x80, kObjectRoad = 0x200, kObjectLarge = 0x400, kObjectActor = 0x800
};
struct BuildingObject {
  CVec2 offset;                  // pixels on the map
  char pad8[8];
  boost::shared_ptr<CBasePositionableObject> sprite;   // +0x10, only the last cell of a building has one
  unsigned short flags;          // +0x20
  unsigned char type;            // +0x22
  CBuildingData *building;       // +0x28
  float frame;                   // +0x30, which picture of a wall, river, port or turned building
  char pad34[4];
  CBasePositionableObject *badge;  // +0x38, the sign of a building that isn't working
  CVec2 spriteOffset;            // +0x40
  CVec2 badgeOffset;             // +0x48
  char pad50[4];
  int state;                     // +0x54, for props: 3 = a decoration
  char pad58[8];
};

// Which objects stand on each cell of the map, four cells to a tile. The name is ours.
class CObjectCells {
public:
  // The first object in the area with one of the flags of any (0 = no test) and none of the flags of none.
  BuildingObject *Find(const CVec2i &cell, const CVec2i &size, unsigned any, unsigned none) const;   // 0x8f460c
  bool FindSolidBuilding(const CVec2i &cell, const CVec2i &size, CBuildingData **found) const;       // 0x8f4d74
  bool HasFence(const CVec2i &cell, const CVec2i &size, const CVec2i &turn) const;           // 0x8f4e44
  bool HasFenceInside(const CVec2i &cell, const CVec2i &size) const;                            // 0x8f4f80
  std::vector<std::vector<BuildingObject *> > cells;
  unsigned short width, height;                        // +0x18, cells
  unsigned short cellSize;                             // +0x1c, pixels
};
BuildingObject *FindObjectOf(const std::vector<BuildingObject *> &objects, const CBuildingData *b);   // 0x8f488c
std::vector<CBuildingData *> BuildingsOf(const std::vector<BuildingObject *> &objects);           // 0x8f4c3c
unsigned short PathConfiguration(const CVec2i &cell, const CObjectCells &cells);      // 0x8f5330
void RejoinPaths(const CVec2i &cell, class CCityManager *manager, struct MonkeyCityWorld *city);   // 0x8f511c
int TurnToIndex(const CVec2i &turn);                                                  // 0x8f3e18
const CVec2i TurnFromIndex(unsigned index);                                           // 0x8f3eb8

struct Vec2FromPoint : CVec2 {
  Vec2FromPoint(const WidePoint &p);   // 0xca6230
};

struct PointFromVec2 : CVec2i {
  PointFromVec2(const CVec2 &v);        // 0xca6214, cuts the fractions off
};

struct ViewBounds { float left, right, top, bottom; };

// Turns positions on the map into positions on the screen and back. The name is ours.
class CCityCamera {
public:
  ViewBounds Bounds() const;                           // 0x8740d0
  CVec2 ToScreen(const CVec2 &world) const;              // 0x874c00
  CVec2 ToWorld(const CVec2 &screen) const;              // 0x874c8c
  float Zoom() const { return zoom + extraZoom; }

  char pad0[4];
  CVec2 center;                                         // +0x4
  char padc[0x10];
  float zoom, extraZoom;                               // +0x1c
};

struct SpanTimer {
  char pad0[8];
  unsigned long end, start;      // +0x8, seconds
};

struct MonkeyCityWorld : CTileGrid {
  int CountFinishedTimers() const;                     // 0x713e14
  std::vector<CBuildingData *> FindBuildings(BuildingId id) const;                 // 0x713568
  CBuildingData *FindBuilding(BuildingId id, int level, BuildingFilter filter) const;     // 0x71375c, level 0 = any
  boost::shared_ptr<CBuildingTimer> FindTimer(const CBuildingData *b) const;
  CBuildingData *FindBuildingById(BuildingId id) const;
  void RemoveTimer(const CBuildingData *b);
  boost::shared_ptr<class CCollectionTimer> FindCollectionTimer(const CBuildingData *b) const;   // 0x77f074
  void UpdateGraphic(class CCityManager *manager, CBuildingData *b);                             // 0x8f5458
  void RemoveBuilding(const CBuildingData *b);              // 0x71b6d8
  void RemoveCollectionTimer(const CBuildingData *b);       // 0x77ee44
  void AddCollectionTimer(boost::shared_ptr<class CCollectionTimer> timer) { collections.push_back(timer); }
  // Both show the tiles up to four away: the ones next to it and those with a chest or a special terrain fully (2),
  // the others dimmed (1).
  void RevealAround(const std::vector<int> &ids);      // 0x8f3974
  void RevealAround(const CTile *tile);                // 0x8f3c3c
  CTile *TileInView() const;                           // 0x8f3304
  CTile *MiddleTile() const;                           // 0x8f33c0
  CTile *TileOnScreen(CVec2 screen) const;              // 0x8f33fc
  CVec2 ScreenPosition(const CTile *tile) const;        // 0x8f3480
  CVec2 ScreenPosition(const CVec2i &cell, const CBuildingDefinition *def) const;   // 0x8f34ec
  void FadeBuildings(float alpha);                     // 0x8f36cc
  void FadeResources(float alpha);                     // 0x8f3820
  CObjectCells objects;                                // +0x90
  std::vector<boost::shared_ptr<struct ActorObject> > actorObjects;   // +0xb0, the Monkeys that walk around
  std::vector<boost::shared_ptr<struct MonkeySpawner> > actors;  // +0xc8, one per building that sends Monkeys out
  std::vector<CBuildingData *> particles;                   // +0xe0, buildings with an effect
  std::vector<CBuildingData *> priorityParticles;           // +0xf8
  std::vector<boost::shared_ptr<CBuildingData> > buildings; // +0x110
  std::vector<boost::shared_ptr<CBuildingData> > resources; // +0x128
  std::vector<boost::shared_ptr<class CCollectionTimer> > collections;  // +0x140
  std::vector<boost::shared_ptr<BuildingObject> > buildingObjects;   // +0x158
  std::vector<boost::shared_ptr<BuildingObject> > resourceObjects;   // +0x170
  std::vector<boost::shared_ptr<BuildingObject> > stackedObjects;    // +0x188, walls
  char pad1a0[0x18];
  std::vector<TimerEntry> timers;                      // +0x1b8
  char pad1d0[0x18];
  struct SpanTimer *shieldTimer;                       // +0x1e8, which is which is a guess
  char pad1f0[8];
  struct SpanTimer *boostTimer;                        // +0x1f8
  char pad200[8];
  class CCityCamera *camera;                           // +0x208
  char pad210[0x28];
  class CTileSprites *sprites;                         // +0x238
  char pad240[8];
  CFogOfWar *fog;                                      // +0x248
};

enum {  // for GetSpecialBuildingId
  kBananaFarm, kBloonInflationFactory, kBloonResearchLab, kWallPicketLarge, kMicroAgriculture, kMonkeyBank, kMonkeyTownHall,
  kWatermill, kWindmill, kAceAirport, kMonkeyBlimp
};

// The class name is in the binary.
class CBuildingDefinitionFactory : public CDefinitionFactory<unsigned, CBuildingDefinition> {
public:
  CBuildingDefinitionFactory(BattleSystems *systems);  // 0x6c4e20
  virtual void Load(const std::string &file);          // 0x6c4ebc
  const CBuildingDefinition *Find(BuildingId id) const {
    boost::unordered_map<BuildingId, CBuildingDefinition>::const_iterator it = infos.find(id);
    return it == infos.end() ? 0 : &it->second;
  }
  std::vector<BuildingId> buyable;                     // +0x40
};

const BuildingId &GetSpecialBuildingId(const int &which);     // 0x7881b4

// Timers of the current city. The complete functions run when a timer has ended.
void BreakBuilding(GameSystems &systems, CBuildingData *b);              // 0x77e580
// Makes a building (or takes `existing`) and puts it on the map. `isNew` starts its construction now; `dataOnly` leaves the map alone.
CBuildingData *create_building(CCityManager *const manager, MonkeyCityWorld &world, const tBuildingType type, const CVec2i &cell, const CVec2i &turn,
                               const bool isNew, const bool built, const bool damaged, const bool improving,
                               const CBuildingData::eResearchType research, const time_t start, const time_t end, const int32 level,
                               CBuildingData *const existing, bool dataOnly);  // 0x8ec278
void AddBuildingTimer(GameSystems &systems, CBuildingData *b);                  // 0x77f904, nothing for a finished building
void AddCollectionTimer(GameSystems *systems, const CBuildingData *b, int limit);     // 0x77f180, only farms and Bloontonium factories
void CompleteTimer(GameSystems &systems, CBuildingData *b);        // 0x77c630
void StartTowerResearch(GameSystems &systems, CBuildingData *b, int path, int tier,
                        unsigned long start, unsigned long end);    // 0x77fffc
void AddTimer(GameSystems &systems, CBuildingData *b, unsigned long start, unsigned long end, bool show);  // 0x77e638
void CompleteConstruction(GameSystems &systems, const CBuildingData *b);   // 0x77c6a8
void CompleteRepair(GameSystems &systems, const CBuildingData *b);         // 0x77c904
void CompleteUpgrade(GameSystems &systems, const CBuildingData *b);        // 0x77cbf8
void CompleteMove(GameSystems &systems, const CBuildingData *b);           // 0x77cf2c
void CompleteTowerResearch(GameSystems &systems, CBuildingData *b);        // 0x77d248
void SaveBuildingTimer(GameSystems &systems, CBuildingData *b, MonkeyCityWorld *city, int why);  // 0x77d770

// What a special item does to some of the towers.
struct ItemModifier {
  ItemModifier(const TowerModifier &m, const CTowerTargetingFilter &f) : modifier(m), filter(f) {}
  TowerModifier modifier;
  CTowerTargetingFilter filter;                        // +0x1b0
};
// What it does to the city.
struct ItemEffect {
  ItemEffect() : amount(0), detail("") {}              // 0x76bfa0
  std::string bonus;                                   // what it changes
  ObfuscatedFloat amount;                              // +0x18
  std::string detail;                                  // +0x28, a building, or empty
};
// A special item. One bit per item in CCityProfile::items.
struct SpecialItem {
  SpecialItem() : textType(0), start(0) {}
  unsigned bit;
  std::string name;                                    // +0x8
  int textType;                                        // +0x20
  int weight;                                          // +0x24, chance to be in a chest, -1 = never
  int start;                                           // +0x28, sum of the weights before it
  int lastCity;                                        // +0x2c, not in later cities
  bool hideUntilOwned;                                 // +0x30
  ItemEffect effect;                                   // +0x38
  std::string rules;                                   // +0x78, JSON members for Rules
  std::string setup;                                   // +0x90, and for Setup
  std::vector<ItemModifier> towers;                    // +0xa8
};
unsigned SpecialItemFromName(const std::string &name);  // 0x861cd4, 0 = unknown

class CSpecialMissionDefinitionFactory;
struct SSpecialMissionDefinition;

struct CSpecialItemManager {
  std::vector<SpecialItem *> GetItems() const { return items; }
  SpecialItem *Find(unsigned bit) const {
    for (size_t i = 0; i < items.size(); ++i)
      if (items[i]->bit == bit) return items[i];
    return 0;
  }
  SpecialItem *PickRandomItem(int chest);              // 0x76bab8
  CSpecialItemManager(GameSystems *systems);           // 0x76a05c
  ~CSpecialItemManager();                              // 0x76a44c
  SpecialItem *GetItem(unsigned bit) const;            // 0x76ba74
  void LoadDefinitionData();                           // 0x76a4d0
  struct ChestItem {
    ChestItem(int i, int n) : item(i), count(n) {}
    int item, count;
  };
  std::vector<ChestItem> chestItems;                    // item and a count, use not traced
  std::vector<SpecialItem *> items;                    // +0x18
  GameSystems *systems;                                // +0x30
  float Get(const std::string &name, const std::string &detail) const;  // 0x76bd94
};


// The pictures of the buildings. The class name is in the binary.
class CBuildingGraphicStore {
public:
  typedef boost::shared_ptr<CBuildingDefinitionFactory> Buildings;
  typedef boost::shared_ptr<class CResourceBuildingUpgradeDefinitionFactory> Resources;
  typedef boost::shared_ptr<class CTowerBuildingUpgradeDefinitionFactory> Towers;
  CBuildingGraphicStore(GameSystems *systems, Buildings buildings, Resources resources, Towers towers);
  virtual ~CBuildingGraphicStore();
  void Reload(Buildings buildings, Resources resources, Towers towers);  // 0x78a6d4
  static int IndexOf(unsigned joined);                 // 0x78e5f4, -1 for a combination without a picture
  // The picture of a building: level from 1, configuration = how a path joins, variant 0 to 4 or more for a random one.
  // A level or configuration past the end gives the last one.
  boost::shared_ptr<CBasePositionableObject> Get(const tBuildingType &type, unsigned level, unsigned configuration, unsigned variant);  // 0x78de4c
  static unsigned WallFrame(int neighbours);                // 0x78a514
  float TurnFrame(const CVec2i &turn) const;           // 0x78e65c
  boost::shared_ptr<class CCompoundSprite> GetBadge(int which) const;   // 0x78e574
  CBasePositionableObject *GetBadgeAnchor(int which) const;             // 0x78e62c
  void SetFarmProgress(float part);                    // 0x78efc8
  static void SetClock(class CCompoundSprite *sprite, time_t now);     // 0x78dcac
  void MarkUsed(class CSprite *picture) {
    if (picture && std::find(used.begin(), used.end(), picture) == used.end()) used.push_back(picture);
  }
  typedef std::array<boost::shared_ptr<class CSprite>, 5> Variants;
  char pad8[0x18];
  GameSystems *systems;                                // +0x20
  boost::unordered_map<tBuildingType, std::vector<std::vector<Variants> > > pictures;   // +0x28, by level and configuration
  std::vector<class CSprite *> used;                   // +0x58, handed out since the last frame
  std::vector<boost::shared_ptr<class CCompoundSprite> > badges;   // +0x70
  std::vector<CBasePositionableObject *> badgeAnchors;             // +0x88
  char pada0[0x70];
};

class CCityManager {
public:
  CCityManager();                                       // 0x7141ec
  ~CCityManager();                                     // 0x714b54
  bool OwnsTile(int id) const;
  void AddOwnedTile(int id);
  int CountBuiltBuildings(BuildingId id) const;
  int CountBuildings(BuildingId id) const;
  void CountBananaBarns();
  int MaxAllowed(BuildingId id, int cityLevel) const;
  unsigned GetBuildBlockers(const BuildingId &id) const;
  int CountMissionTiles(eSpecialTerrainType special) const;            // 0x715b3c
  int CountRealBuildings() const;                      // 0x71cb54
  int CountCategory(eBuildingCategory category) const;  // 0x71cca8
  int LevelOfNext(BuildingId id) const;                // 0x71ced4
  int CountTowerBuildings() const;                     // 0x71d010
  std::map<unsigned long, int> CountByTower() const;   // 0x71d2a4
  std::map<BuildingId, std::vector<unsigned long> > TowersByBuilding() const;  // 0x71db34
  std::map<BuildingId, unsigned long> TowerOfBuilding() const;                 // 0x71e0e8
  unsigned CountOwnedTiles() const;                    // 0x71e248
  int CountOwnedSpecials() const;                      // 0x71e6c0
  int CountOwnedAtTier(int tier) const;                // 0x71e9a0
  int CountOwnedWithBloon(int bloon) const;            // 0x71ecf0
  int CountBuildingsAtLevel(BuildingId id, int level) const;                 // 0x71f0cc
  bool SeesChest() const;                              // 0x71f3a4
  bool SeesSpecial() const;                            // 0x71f558
  bool CanReachSpecial(int special) const;             // 0x71f70c
  int HonorFor(int unknown, unsigned long honor, bool won) const;          // 0x71d004
  int CashLoss() const;                                // 0x7208d8
  std::vector<int> &GetOwnedTiles() const;            // 0x71506c, the same as OwnedTiles
  std::vector<BuildingId> &GetBuyable() const;        // 0x715e34
  void DrawBuildings(int pass);                        // 0x715e40
  void ResetTotals();                                  // 0x72137c, power, capacities and Banana Barns
  void SetUnknown260(void *value);                     // 0x7216e0
  const CBloonResearchData *FindBloonResearch(eBloonResearchType type) const;// 0x7211d8
  const CBloonResearchData *BloonResearchDue() const;               // 0x72126c
  int CountTerrainTiles(int terrain) const;            // 0x71e3c8
  const std::vector<CTile *> GetTilesAroundCity() const;     // 0x71bb4c
  const std::vector<CTile *> GetMapBorderTiles() const;      // 0x71c19c
  CTile *const GetTileForIncomingAttack(bool easiest) const;           // 0x71c3e0
  void RemoveBuildingEffects(const CBuildingData *b);       // 0x71894c
  void AddPowerUsed(const CBuildingData &b);
  int GetCashCapacity() const;
  const CTowerBuildingUpgradeDefinition *FindTower(const std::string &name) const;       // 0x714128
  const CBuildingDefinition *FindDefinition(BuildingId id) const;
  void SetBuildingLevel(BuildingId id, int level);     // 0x7180b0
  const class CResourceBuildingUpgradeDefinition *FindResourceUpgrade(BuildingId id) const;  // 0x719cd8
  struct SCompoundSpriteDef *LoadBuildingForLevel(BuildingId type, int level);              // 0x719ee0
  void PlaceBuilding(const CVec2i &cell, const CVec2i &size, BuildingId id, bool started, int level, CBuildingData *existing);  // 0x71a2d4
  void ForgetBuilding(CBuildingData *b);                    // 0x71ba30
  void RemoveBuilding(CBuildingData *b, bool onlyFromMap, bool unknown);                         // 0x71b444
  void BreakRandomBuildings(int count);                // 0x71b03c
  void BreakBuildings(int damage);                // 0x71ac10
  void ApplyCapacityItems();                            // 0x71f9d4
  void AddBuildingEffects(const CBuildingData *b);          // 0x719050
  void FinishResourceUpgrade(CBuildingData *b);             // 0x7194d0
  std::map<unsigned long, BuildingId> BuildingsByTower() const;

  MonkeyCityWorld *State() const { return state.lock().get(); }
  std::vector<int> &OwnedTiles() const { return state.lock()->ownedTiles; }

  // The battle that was chosen on the map.
  void SetTrack(std::string name) { attack.track = name; }
  std::string GetTrack() const { return attack.track; }
  bool IsBossBattle() const {
    switch (attack.battleMode) {
      case 0x10000: case 0x20000: case 0x40000: case 0x80000: return true;
      default: return false;
    }
  }
  const SSpecialMissionDefinition *FindMission(int special) const;                // 0x71cac0

  void LoadData();                                     // 0x7163e8
  void LoadBuildingDefinitions();                      // 0x716a44
  void LoadResourceUpgrades();                         // 0x716e48
  void LoadTowerUpgrades();                            // 0x717050
  void LoadBloonResearch();                            // 0x717350
  void LoadSpecialMissions();                          // 0x71755c
  void CreateBuildingGraphics();                       // 0x7178a4
  void ReloadBuildingGraphics();                       // 0x717dcc

  boost::shared_ptr<CBuildingGraphicStore> Graphics() const { return graphics; }
  GameSystems *systems;
  CAttackContext attack;                               // +0x8
  boost::weak_ptr<MonkeyCityWorld> state;                    // +0x160
  boost::shared_ptr<class CBuildingGraphicStore> graphics;             // +0x170
  boost::shared_ptr<CBuildingDefinitionFactory> definitions;           // +0x180
  boost::shared_ptr<class CResourceBuildingUpgradeDefinitionFactory> resourceUpgrades;  // +0x190
  boost::shared_ptr<class CBloonResearchDataFactory> bloonResearch;    // +0x1a0
  boost::shared_ptr<class CTowerBuildingUpgradeDefinitionFactory> towerUpgrades;  // +0x1b0
  boost::shared_ptr<CSpecialMissionDefinitionFactory> missions;        // +0x1c0
  boost::shared_ptr<class CAvatarLibrary> avatars;     // +0x1d0
  boost::shared_ptr<class CAssetBag> assets;           // +0x1e0
  boost::shared_ptr<class NKMassUserLookup> users;     // +0x1f0
  void *unknown200, *unknown208;
  ObfuscatedInt powerUsed;                             // +0x210
  ObfuscatedInt powerCapacity;                         // +0x220
  ObfuscatedInt cashCapacity;                          // +0x230
  ObfuscatedInt bloontoniumCapacity;                   // +0x240
  ObfuscatedInt bananaBarns;                           // +0x250
  void *unknown260, *unknown268;
  std::string unknown270;
};
