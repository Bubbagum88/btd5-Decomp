// The factories that the game makes when it starts, with the names of the things that the JSON files use. The numbers and flags of
// weapons, tasks, bloons and effects come from the order of the names here. Class names and the texts are in the binary.
#pragma once
#include "base_factory.h"
#include "flag_string_convertor.h"

struct SUpgradeInfo { int unknown0; };  // much bigger, see src/loaders/UpgradeFactory.cpp
typedef std::map<std::string, SUpgradeInfo> Upgrades;
struct SWeaponInfo; class CWeapon; struct SBloonInfo; class CBloon; class CSpecialtyInfo; struct SLabInfo; struct SBloonAbilityInfo;

class CWeaponFactory : public CBaseFactory<SWeaponInfo, CWeapon>, public CFlagStringConvertor {
public:
  CWeaponFactory(DataPtr shared) : CBaseFactory<SWeaponInfo, CWeapon>(shared), unknownc0(0) {  // 0x387eb0
    SetFolder("Assets/JSON/WeaponDefinitions/");
    std::string names0[] = {
        "TestWeapon", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey", "BombTower", "IceTower",
        "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage", "BananaFarm",
        "MortarTower", "DartlingGun", "SpikeFactory", "RoadSpikes", "HeliPilot", "ExplodingPineapple", "MeerkatSpy", "MeerkatSpyPro",
        "MeerkatSpyBlaster", "MeerkatSpyProAddBase", "PortableLake", "PortableLakePro", "ReleaseSeaMonster", "SeaMonster", "Pontoon",
        "PontoonPro", "BloonsdayDevice", "BloonsdayDevicePro", "SuperMonkeyStorm", "SuperMonkeyStormPro", "Radadactyl",
        "RadadactylPlane", "RadadactylPlaneResetPops", "RadadactylPlaneRestoreAmmo", "RadadactylPro", "RadderdactylPlane",
        "RadderdactylPlaneResetPops", "RadderdactylPlaneWhirlwind", "RadderdactylPlaneRestoreAmmo", "WizardLord",
        "WizardLordChainLightning", "WizardLordDragonbreath", "WizardLordFireball", "WizardLordSummonPhoenix", "SuperPhoenixPlane",
        "WizardLordWhirlwind", "BananaFarmer", "BananaFarmerPro", "BananaSkinCannon", "BananaSkinCannonShutOff", "NailGun",
        "Bloonchipper", "MonkeySub", "GlueOnTrack", "SpikeOPult", "Juggernaut", "TripleDarts", "SuperMonkeyFanClub", "RingOfFire",
        "BladeMaelstrom", "SupplyDrop", "GlaiveRiccochet", "GlaiveLord", "TurboCharge", "SupplyDropPlane", "DoubleShot", "FlashBomb",
        "SabotageSupplyLines", "ClusterBombs", "MOABMauler", "MOABAssassin", "DoubleRange", "IceShards", "ViralFrost", "ArcticWind",
        "AbsoluteZero", "GlueStrike", "AircraftCarrier", "GrapeShot", "CannonShip", "CrowsNest", "MOABTakedown", "SpectreBomb",
        "SpectreDart", "PineapplePresent", "GroundZero", "MonkeyAceStrafe", "SunGod", "Temple", "RoboMonkeyLeft", "RoboMonkeyRight",
        "TechTerrorLeft", "TechTerrorRight", "BloonAnnihilation", "ChainLightning", "Whirlwind", "Fireball", "SeekingBolt",
        "Dragonbreath", "SummonPhoenix", "PhoenixPlane", "CallToArms", "MonkeyBank", "PopAndAwe", "RayOfDoom", "HydraRocketPods",
        "BloonAreaDenialSystem", "RocketStorm", "RocketStormRockets", "SpikeStorm", "SpikeBall", "SpikeMines", "MOABSHREDR",
        "DartStorm", "EnergyBeacon", "TempleSacrifice", "templeExplosion1", "templeExplosion2", "templeExplosion3",
        "templeExplosion4", "templeExplosion5", "templeFreeze1", "templeFreeze2", "templeFreeze3", "templeFreeze4", "templeFreeze5",
        "templeGlue1", "templeGlue2", "templeGlue3", "templeGlue4", "templeGlue5", "templeSharp1", "templeSharp2", "templeSharp3",
        "templeSharp4", "templeSharp5", "templeWind1", "templeWind2", "templeWind3", "templeWind4", "templeWind5",
        "MonkeyBuccaneerAircraft", "AircraftCarrierStrafe", "TribalTurtleCoconut", "TribalTurtleSpear", "TribalTurtleCoconutPro",
        "TribalTurtleSpearPro", "NinjaKiwiPushback", "NinjaKiwiPushbackPro", "AngrySquirrel", "AngrySquirrelAngry",
        "AngrySquirrelPro", "AngrySquirrelAngryPro", "BeeKeeper", "ShadowDouble", "BeeKeeperPro", "Swarm", "BloonberryBush",
        "BloonberryBushPro", "BloonberryBushCreepers", "MachineGun", "RocketArrayFirst", "RocketArrayLast", "RocketArrayClosest",
        "RocketArrayStrongest", "RazorRotors", "Downdraft", "Redeploy", "VitalSupplies", "EvilTemple", "FanClubDart", "SpawnTurret",
        "SpawnTurretTier4", "SentryGun", "SentryLegs", "CleansingFoam", "Overclock", "SentryGunTier4", "BloonTrap",
        "BloonchipperCollect", "BloonchipperLead", "BloonchipperMoab", "BloonchipperSupaVac", "MonkeySubBallistic",
        "MonkeySubFirstStrike", "MonkeySubPulse", "MonkeySubSupport", "MonkeySubRadioactive", "MonkeySubSubmerge", "BloonScrambler",
        "TowerBoost", "CrucibleBoost", "GenericCrucibleBoost", "BloonHuntDrop", "AgentDrop", "BossBane", "BossChill", "BossBlast",
        "BossWeaken"};
    std::string names2[] = {
        "Projectile", "MultiFire", "Damage", "StatusEffect", "RemoveStatusEffect", "AreaOfEffect", "RandomFire", "TimerFire",
        "Effect", "TextEffect", "BloonSpawnedEvent", "RayIntersect", "ChainTasks", "Collectable", "LaunchAircraft", "TowerModifier",
        "Harpoon", "Sacrifice", "AddChildSprite", "ChangeTerrain", "CreateTower", "ResetPopCount", "EnableNextWeaponSlot",
        "EnableWeaponSlot", "ResetCooldown", "RedeployTower", "ChangeSubtaskEnabled", "CollectCollectables", "RestoreAmmo",
        "FireTaskAtLocation", "OverclockTask", "RBEProjectile", "TrapBloon", "DamageSpread", "TowerBoost"};
    std::string names1[] = {
        "Piercing", "Fire", "Explosive", "Plasma", "Juggernaut", "MOABMauler", "Ice", "Foam"};
    std::string names3[] = {
        "Once", "Continual", "None"};
    std::string names4[] = {
        "SelectByLocation", "SelectByType", "Adjust", "Replace"};
    std::string names5[] = {
        "Forward", "RotateAroundTower", "GoToTarget", "Target", "MotionCurve", "ReturnToSender", "MoveToTouch", "BeeMovement",
        "BeeSwarmMovement"};
    std::string names6[] = {
        "UnderTowers", "Ground", "FullScreen", "Text"};
    std::string names7[] = {
        "BlockTower", "PathTower", "Water"};
    std::string names8[] = {
        "FireOnApply", "FireOnPop", "FireOnRemove", "FireNormal", "FireOnCommand", "FireOnLastPop", "RemoveOnLastApply"};
    RegisterCategory(0, names0, 204, kNumbers);
    RegisterCategory(2, names2, 35, kNumbers);
    RegisterCategory(1, names1, 8, kFlags);
    RegisterCategory(5, names5, 9, kFlags);
    RegisterCategory(6, names6, 4, kFlags);
    RegisterCategory(7, names7, 3, kFlags);
    RegisterCategory(3, names3, 3, kFlags);
    RegisterCategory(4, names4, 4, kFlags);
    RegisterCategory(8, names8, 7, kFlags);
    unknowna0 = false;
  }
  virtual SWeaponInfo *Create(const json_spirit::mObject &object);
  virtual CWeapon *Instantiate(SWeaponInfo *info, int id);
  bool unknowna0;
  std::map<unsigned long, SWeaponInfo *> unknowna8;  // the types are a guess
  void *unknownc0;
};

class CBloonFactory : public CBaseFactory<SBloonInfo, CBloon>, public CFlagStringConvertor {
public:
  CBloonFactory() : CBaseFactory<SBloonInfo, CBloon>(DataPtr()) {  // 0x38b75c
    SetFolder("Assets/JSON/BloonDefinitions/");
    std::string names0[] = {
        "TestBloon", "Red", "Blue", "Green", "Yellow", "Pink", "Black", "White", "Lead", "Zebra", "Rainbow", "Ceramic", "Golden",
        "MOAB", "BFB", "ZOMG", "Bloonarius", "Blastapopoulos", "Vortex", "Dreadbloon"};
    std::string names1[] = {
        "Ice", "Glue", "GlueOnTrack", "Napalm", "MoveToPath", "Stun", "CrippleMOAB", "ViralFrost", "IceShards", "Regen", "Camo",
        "MultiLayerDamage", "Permafrost", "Slow", "Sabotage", "SignalFlare", "BeeTarget", "BeeSting", "AbsoluteZero",
        "AbsoluteZeroPermafrost", "Foam", "ShredBloon", "MoveOnCurve", "DazeEffect", "VacStatus", "Freeplay", "BloonChipperSuck",
        "DamageOverTime", "DamageMultiplier"};
    std::string names2[] = {
        "Type", "StatusEffect", "StatusImmunity", "DamageImmunity"};
    std::string names3[] = {
        "Ground", "OverMidlay", "Air"};
    std::string names4[] = {
        "BloonariusAbility", "StunTowersAbility", "SlowTowersAbility", "ShieldAbility"};
    RegisterCategory(0, names0, 20, kFlags);
    RegisterCategory(1, names1, 29, kFlags);
    RegisterCategory(2, names2, 4, kFlags);
    RegisterCategory(3, names3, 3, kFlags);
    RegisterCategory(4, names4, 4, kFlags);
  }
  virtual SBloonInfo *Create(const json_spirit::mObject &object);
  virtual CBloon *Instantiate(SBloonInfo *info, int id);
};

class CUpgradeFactory : public CBaseFactory<Upgrades, Upgrades> {
public:
  CUpgradeFactory() : CBaseFactory<Upgrades, Upgrades>(DataPtr()) {  // 0x38cb9c
    SetFolder("Assets/JSON/UpgradeDefinitions/");
  }
  virtual Upgrades *Create(const json_spirit::mObject &object);
  virtual Upgrades *Instantiate(Upgrades *info, int id);
};

class CSpecialtyFactory : public CBaseFactory<CSpecialtyInfo, CSpecialtyInfo> {
public:
  CSpecialtyFactory() : CBaseFactory<CSpecialtyInfo, CSpecialtyInfo>(DataPtr()) {  // 0x38cc9c
    SetFolder("Assets/JSON/SpecialtyDefinitions/");
  }
  virtual CSpecialtyInfo *Create(const json_spirit::mObject &object);
  virtual CSpecialtyInfo *Instantiate(CSpecialtyInfo *info, int id);
};

class CLabFactory : public CBaseFactory<SLabInfo, SLabInfo> {
public:
  CLabFactory() : CBaseFactory<SLabInfo, SLabInfo>(DataPtr()) {  // 0x38cd98
    SetFolder("Assets/JSON/LabDefinitions/");
  }
  virtual SLabInfo *Create(const json_spirit::mObject &object);
  virtual SLabInfo *Instantiate(SLabInfo *info, int id);
};

class CBloonAbilityFactory : public CBaseFactory<SBloonAbilityInfo, SBloonAbilityInfo>, public CFlagStringConvertor {
public:
  CBloonAbilityFactory() : CBaseFactory<SBloonAbilityInfo, SBloonAbilityInfo>(DataPtr()) {  // 0x38ce98
    SetFolder("Assets/JSON/BloonAbilities/");
    std::string names0[] = {
        "TestBloon", "Red", "Blue", "Green", "Yellow", "Pink", "Black", "White", "Lead", "Zebra", "Rainbow", "Ceramic", "Golden",
        "MOAB", "BFB", "ZOMG", "Bloonarius", "Blastapopoulos", "Vortex", "Dreadbloon"};
    std::string names4[] = {
        "BloonariusAbility", "StunTowersAbility", "SlowTowersAbility", "ShieldAbility"};
    RegisterCategory(0, names0, 20, kFlags);
    RegisterCategory(4, names4, 4, kFlags);
  }
  virtual SBloonAbilityInfo *Create(const json_spirit::mObject &object);
  virtual SBloonAbilityInfo *Instantiate(SBloonAbilityInfo *info, int id);
};

// The towers, as far as the constructor goes.
template <class T> class ObjectManager {
public:
  ObjectManager() : systems(0) {}
  virtual ~ObjectManager();  // 0x392af4
  virtual void Add(T object);
  std::vector<T> objects;        // +0x8
  CGameSystemPointers *systems;  // +0x20
};
class CTargetingFilter {
public:
  CTargetingFilter();
  virtual unsigned long Get(const void *target, int property) const = 0;
  char pad8[0x38 - 0x8];
};
class CTowerTargetingFilter : public CTargetingFilter {
public:
  virtual unsigned long Get(const void *target, int property) const;
};
class CBaseTower;
struct TowerToCome;
class CTowerManager : public ObjectManager<CBaseTower *> {
public:
  CTowerManager() : showsTimers(true), changed(false), touched(0), unknownd8(0) {}  // 0x387dac
  virtual ~CTowerManager();
  virtual void Add(CBaseTower *t);
  std::vector<CBaseTower *> passive;   // +0x28, only drawn
  std::vector<CBaseTower *> later;     // +0x40
  std::vector<TowerToCome *> toCome;   // +0x58, the elements are bigger
  bool showsTimers;                    // +0x70
  bool sortsAlways;                    // +0x71
  std::vector<CBaseTower *> all;       // +0x78
  CTowerTargetingFilter filter;        // +0x90, for the searches
  bool changed;                        // +0xc8
  CBaseTower *touched;                 // +0xd0
  int unknownd8;
  char paddc[0xf0 - 0xdc];
};
