// Constructors of the factories, with the names that their JSON files use. The place of a name in its list is its flag or number.
#pragma once
#include "status_effect.h"
#include "tower_manager.h"
#include "weapon_task.h"

inline CBloonFactory::CBloonFactory() {
  SetFolder("Assets/JSON/BloonDefinitions/");
  const std::string types[] = {"TestBloon", "Red", "Blue", "Green", "Yellow", "Pink", "Black", "White", "Zebra", "Lead",
      "Rainbow", "Ceramic", "MOAB", "BFB", "ZOMG", "DDT", "Bloonarius", "Blastapopoulos", "Vortex", "Dreadbloon"};
  const std::string statuses[] = {"Ice", "Glue", "GlueOnTrack", "Napalm", "MoveToPath", "Stun", "CrippleMOAB", "ViralFrost",
      "IceShards", "Regen", "Camo", "MultiLayerDamage", "Permafrost", "Slow", "Sabotage", "SignalFlare", "BeeTarget",
      "BeeSting", "AbsoluteZero", "AbsoluteZeroPermafrost", "Foam", "ShredBloon", "MoveOnCurve", "DazeEffect", "VacStatus",
      "Freeplay", "BloonChipperSuck", "DamageOverTime", "ContestedTerritory", "DamageMultiplier"};
  const std::string keys[] = {"Type", "StatusEffect", "StatusImmunity", "DamageImmunity"};
  const std::string layers[] = {"Ground", "OverMidlay", "Air"};
  const std::string abilities[] = {"BloonariusAbility", "StunTowersAbility", "SlowTowersAbility", "ShieldAbility"};
  RegisterCategory(0, types, 20, kFlags);
  RegisterCategory(1, statuses, 30, kFlags);
  RegisterCategory(2, keys, 4, kFlags);
  RegisterCategory(3, layers, 3, kFlags);
  RegisterCategory(4, abilities, 4, kFlags);
}

inline CBloonAbilityFactory::CBloonAbilityFactory() {
  SetFolder("Assets/JSON/BloonAbilities/");
  const std::string types[] = {"TestBloon", "Red", "Blue", "Green", "Yellow", "Pink", "Black", "White", "Zebra", "Lead",
      "Rainbow", "Ceramic", "MOAB", "BFB", "ZOMG", "DDT", "Bloonarius", "Blastapopoulos", "Vortex", "Dreadbloon"};
  const std::string abilities[] = {"BloonariusAbility", "StunTowersAbility", "SlowTowersAbility", "ShieldAbility"};
  RegisterCategory(0, types, 20, kFlags);
  RegisterCategory(4, abilities, 4, kFlags);
}

inline CTowerFactory::CTowerFactory() : unknownc0(""), side(0), keepsShared(false), unknown119(false) {
  SetFolder("Assets/JSON/TowerDefinitions/");
  const std::string types[] = {"TestTower", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey",
      "BombTower", "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
      "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "HeliPilot", "RoadSpikes", "ExplodingPineapple",
      "MonkeyEngineer", "Bloonchipper", "MonkeySub", "Whirlpool", "StickySapPlant", "PhaseCrystal", "AcePlane",
      "AircraftCarrier", "PhoenixPlane", "SupplyDropPlane", "HeliPilotAircraft", "MonkeyEngineerSentry",
      "MonkeyEngineerSentryTier4", "SupplyCrate", "SupplyCratePlane", "DamagedHelicopter", "DamagedSubmarine",
      "MonkeyEngineerCage", "RedHotSpikes", "MeerkatSpy", "MeerkatSpyPro", "TribalTurtle", "TribalTurtlePro", "PortableLake",
      "PortableLakePro", "Pontoon", "PontoonPro", "BloonsdayDevice", "BloonsdayDevicePro", "AngrySquirrel", "AngrySquirrelPro",
      "SuperMonkeyStorm", "SuperMonkeyStormPro", "BeeKeeper", "BeeKeeperPro", "BloonberryBush", "BloonberryBushPro",
      "Radadactyl", "RadadactylPro", "RadadactylPlane", "RadderdactylPlane", "SuperPhoenixPlane", "BananaFarmer"};
  const std::string proVersions[] = {"NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA",
      "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA", "NA",
      "NA", "NA", "NA", "NA", "NA", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro",
      "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NonPro", "Pro", "NA", "NA", "NA", "NA"};
  const std::string swapped[] = {"TestTower", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey",
      "BombTower", "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
      "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "HeliPilot", "RoadSpikes", "ExplodingPineapple",
      "MonkeyEngineer", "Bloonchipper", "MonkeySub", "Whirlpool", "StickSapPlant", "PhaseCrystal", "AcePlane",
      "AircraftCarrier", "PhoenixPlane", "SupplyDropPlane", "HeliPilotAircraft", "MonkeyEngineerSentry",
      "MonkeyEngineerSentryTier4", "SupplyCrate", "SupplyCratePlane", "DamagedHelicopter", "DamagedSubmarine",
      "MonkeyEngineerCage", "RedHotSpikes", "MeerkatSpyPro", "MeerkatSpy", "TribalTurtlePro", "TribalTurtle", "PortableLakePro",
      "PortableLake", "PontoonPro", "Pontoon", "BloonsdayDevicePro", "BloonsdayDevice", "AngrySquirrelPro", "AngrySquirrel",
      "SuperMonkeyStormPro", "SuperMonkeyStorm", "BeeKeeperPro", "BeeKeeper", "BloonberryBushPro", "BloonberryBush",
      "RadadactylPro", "Radadactyl", "RadadactylPlane", "RadderdactylPlane", "SuperPhoenixPlane", "BananaFarmer"};
  const std::string targetModes[] = {"First", "Last", "Close", "Strong", "AnyInRange", "Any", "ManualActive", "ManualPassive",
      "Arc", "None", "Submerge"};
  const std::string keys[] = {"Type"};
  const std::string flightModes[] = {"FollowPath", "Patrol", "FollowPlayer", "LockInPlace", "RedeployTower", "Pursuit"};
  RegisterCategory(0, types, 64, kFlags);
  RegisterCategory(1, targetModes, 11, kFlags);
  RegisterCategory(2, keys, 1, kFlags);
  RegisterCategory(3, flightModes, 6, kFlags);
  RegisterCategory(4, proVersions, 64, kFlags);
  RegisterCategory(5, swapped, 64, kFlags);
}

inline CWeaponFactory::CWeaponFactory() {
  SetFolder("Assets/JSON/WeaponDefinitions/");
  const std::string types[] = {"TestWeapon", "DartMonkey", "TackTower", "SniperMonkey", "BoomerangThrower", "NinjaMonkey",
      "BombTower", "IceTower", "GlueGunner", "MonkeyBuccaneer", "MonkeyAce", "SuperMonkey", "MonkeyApprentice", "MonkeyVillage",
      "BananaFarm", "MortarTower", "DartlingGun", "SpikeFactory", "RoadSpikes", "HeliPilot", "ExplodingPineapple", "MeerkatSpy",
      "MeerkatSpyPro", "MeerkatSpyBlaster", "MeerkatSpyProAddBase", "PortableLake", "PortableLakePro", "ReleaseSeaMonster",
      "SeaMonster", "Pontoon", "PontoonPro", "BloonsdayDevice", "BloonsdayDevicePro", "SuperMonkeyStorm", "SuperMonkeyStormPro",
      "Radadactyl", "RadadactylPlane", "RadadactylPlaneResetPops", "RadadactylPlaneRestoreAmmo", "RadadactylPro",
      "RadderdactylPlane", "RadderdactylPlaneResetPops", "RadderdactylPlaneWhirlwind", "RadderdactylPlaneRestoreAmmo",
      "PhaseCrystal", "StickySapPlant", "StickySapOnGround", "Whirlpool", "WhirlpoolEnable", "NailGun", "Bloonchipper",
      "MonkeySub", "BananaFarmer", "RedHotSpikes", "GlueOnTrack", "SpikeOPult", "Juggernaut", "TripleDarts",
      "SuperMonkeyFanClub", "RingOfFire", "BladeMaelstrom", "SupplyDrop", "GlaiveRiccochet", "GlaiveLord", "TurboCharge",
      "SupplyDropPlane", "DoubleShot", "FlashBomb", "SabotageSupplyLines", "ClusterBombs", "MOABMauler", "MOABAssassin",
      "DoubleRange", "IceShards", "ViralFrost", "ArcticWind", "AbsoluteZero", "GlueStrike", "AircraftCarrier", "GrapeShot",
      "CannonShip", "CrowsNest", "MOABTakedown", "SpectreBomb", "SpectreDart", "PineapplePresent", "GroundZero",
      "MonkeyAceStrafe", "SunGod", "Temple", "RoboMonkeyLeft", "RoboMonkeyRight", "TechTerrorLeft", "TechTerrorRight",
      "BloonAnnihilation", "ChainLightning", "Whirlwind", "Fireball", "SeekingBolt", "Dragonbreath", "SummonPhoenix",
      "PhoenixPlane", "CallToArms", "MonkeyBank", "PopAndAwe", "RayOfDoom", "HydraRocketPods", "BloonAreaDenialSystem",
      "RocketStorm", "RocketStormRockets", "SpikeStorm", "SpikeBall", "SpikeMines", "MOABSHREDR", "DartStorm", "EnergyBeacon",
      "TempleSacrifice", "templeExplosion1", "templeExplosion2", "templeExplosion3", "templeExplosion4", "templeExplosion5",
      "templeFreeze1", "templeFreeze2", "templeFreeze3", "templeFreeze4", "templeFreeze5", "templeGlue1", "templeGlue2",
      "templeGlue3", "templeGlue4", "templeGlue5", "templeSharp1", "templeSharp2", "templeSharp3", "templeSharp4",
      "templeSharp5", "templeWind1", "templeWind2", "templeWind3", "templeWind4", "templeWind5", "MonkeyBuccaneerAircraft",
      "AircraftCarrierStrafe", "TribalTurtleCoconut", "TribalTurtleSpear", "TribalTurtleCoconutPro", "TribalTurtleSpearPro",
      "AngrySquirrel", "AngrySquirrelAngry", "AngrySquirrelPro", "AngrySquirrelAngryPro", "BeeKeeper", "ShadowDouble",
      "BeeKeeperPro", "Swarm", "BloonberryBush", "BloonberryBushPro", "BloonberryBushCreepers", "MachineGun",
      "RocketArrayFirst", "RocketArrayLast", "RocketArrayClosest", "RocketArrayStrongest", "RazorRotors", "Downdraft",
      "Redeploy", "VitalSupplies", "EvilTemple", "FanClubDart", "SpawnTurret", "SentryGun", "SentryLegs", "CleansingFoam",
      "Overclock", "SentryGunTier4", "BloonTrap", "BloonchipperCollect", "BloonchipperLead", "BloonchipperMoab",
      "BloonchipperSupaVac", "MonkeySubBallistic", "MonkeySubFirstStrike", "MonkeySubPulse", "MonkeySubSupport",
      "MonkeySubRadioactive", "MonkeySubSubmerge", "SupplyCrate", "SupplyCratePlane", "RepairHeli", "RepairSub",
      "ReleaseEngineer", "EggScrambler", "TowerBoost", "BossBane", "BossChill", "BossBlast", "BossWeaken",
      "GoldenEggScrambler"};
  const std::string tasks[] = {"Projectile", "MultiFire", "Damage", "StatusEffect", "RemoveStatusEffect", "AreaOfEffect",
      "RandomFire", "TimerFire", "Effect", "TextEffect", "BloonSpawnedEvent", "RayIntersect", "ChainTasks", "Collectable",
      "LaunchAircraft", "TowerModifier", "Harpoon", "Sacrifice", "AddChildSprite", "ChangeTerrain", "CreateTower",
      "ResetPopCount", "EnableNextWeaponSlot", "EnableWeaponSlot", "ResetCooldown", "RedeployTower", "ChangeSubtaskEnabled",
      "CollectCollectables", "RestoreAmmo", "FireTaskAtLocation", "OverclockTask", "RBEProjectile", "TrapBloon", "DamageSpread",
      "TowerBoost"};
  const std::string damageTypes[] = {"Piercing", "Fire", "Explosive", "Plasma", "Juggernaut", "MOABMauler", "Ice", "Foam"};
  const std::string loops[] = {"Once", "Continual", "None"};
  const std::string targetChoices[] = {"SelectByLocation", "SelectByType", "Adjust", "Replace"};
  const std::string movements[] = {"Forward", "RotateAroundTower", "GoToTarget", "Target", "MotionCurve", "ReturnToSender",
      "MoveToTouch", "BeeMovement", "BeeSwarmMovement"};
  const std::string layers[] = {"UnderTowers", "Ground", "FullScreen", "Text", "LightEffects"};
  const std::string places[] = {"BlockTower", "PathTower", "Water"};
  const std::string moments[] = {"FireOnApply", "FireOnPop", "FireOnRemove", "FireNormal", "FireOnCommand", "FireOnLastPop",
      "RemoveOnLastApply"};
  RegisterCategory(0, types, 199, kNumbers);
  RegisterCategory(2, tasks, 35, kNumbers);
  RegisterCategory(1, damageTypes, 8, kFlags);
  RegisterCategory(5, movements, 9, kFlags);
  RegisterCategory(6, layers, 5, kFlags);
  RegisterCategory(7, places, 3, kFlags);
  RegisterCategory(3, loops, 3, kFlags);
  RegisterCategory(4, targetChoices, 4, kFlags);
  RegisterCategory(8, moments, 7, kFlags);
}

