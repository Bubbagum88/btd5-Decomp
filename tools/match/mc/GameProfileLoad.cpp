// Reads a battle that was left: Game.save.
// NEAR  0x7efdd4 _ZN12CGameProfile4LoadEb
// MATCH 0x7f4d18 _ZNSt6__ndk16vectorI13SavedCooldownNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x7f4e7c _ZNSt6__ndk16vectorI12SavedCreeperNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
// MATCH 0x79b088 _Z16DifficultyByNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERi
// MATCH 0x7eecac _Z10ModeByNameRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEERi
#include <algorithm>
#define kGameProfile "Game/Objects/Profile/GameProfile.cpp"
#define FILE_NAME "Utilities/JSON/JSON_PropertyReader/JSON_Read.h"
#include "json_read.h"
#include "json_wrapper.h"
#include "weapon_task.h"
#include "logger.h"
#include "game_profile.h"
#include "game_screen.h"
#include "map.h"
#include "status_effect.h"
#include "tower_manager.h"

bool ModeByName(const std::string &name, int &mode) {
  static const char *const names[] = {"Standard", "Apopolypse", "Deflation", "Sandbox"};
  for (int i = 0; i < 4; ++i) {
    if (name == names[i]) {
      mode = i;
      return true;
    }
  }
  return false;
}
bool DifficultyByName(const std::string &name, int &difficulty) {
  static const char *const names[] = {"Trivial", "Easy", "Medium", "Hard", "VeryHard"};
  for (int i = 0; i < 5; ++i) {
    if (name == names[i]) {
      difficulty = i;
      return true;
    }
  }
  return false;
}

inline bool GameTypeByName(const std::string &name, int &type) {
  static const char *const names[] = {"Standard", "Random", "Special"};
  for (int i = 0; i < 3; ++i) {
    if (name == names[i]) {
      type = i;
      return true;
    }
  }
  return false;
}

// A creeper of the Bloonberry Bush.
struct SavedCreeper {
  SavedCreeper(CVec2 p, float a, int l) : at(p), angle(a), persists(l) {}
  CVec2 at;
  float angle;
  int persists;                       // the pierce that is left
};
struct SavedCooldown {
  SavedCooldown(int s, float l) : slot(s), left(l) {}
  int slot;
  float left;
};

bool CGameProfile::Load(bool withTowers) {
  paused = false;
  std::string name("Game.save");
  CJSONWrapper files(systems->files);
  json_spirit::mObject root = files.ReadObject(name.c_str(), true);
  try {
  JSON_PropertyReader reader;
  reader.SetObject(root);

  json_spirit::mObject misc;
  reader.Read(misc, "Misc");
  reader.SetObject(misc);
  reader.Read(time, "TimePlayed");
  json_spirit::mObject versionObject;
  reader.Read(versionObject, "Version");
  reader.SetObject(versionObject);
  GameVersion saved(0);
  reader.TryRead(saved.major, "Major");
  reader.TryRead(saved.minor, "Minor");
  reader.TryRead(saved.patch, "Revision");
  reader.SetObject(misc);
  reader.SetObject(root);

  json_spirit::mObject level;
  reader.Read(level, "Level");
  reader.SetObject(level);
  reader.Read(unknown28, "MissionID");
  reader.TryRead(unknown40, "MissionLocId");
  reader.Read(unknown58, "Level");
  std::string mode, difficulty, gameType;
  reader.Read(mode, "Mode");
  if (!ModeByName(mode, kind)) kind = 4;
  reader.Read(difficulty, "Difficulty");
  if (!DifficultyByName(difficulty, unknown78)) unknown78 = 6;
  reader.Read(gameType, "GameType");
  if (!GameTypeByName(gameType, unknown70)) unknown70 = 0;
  reader.SetObject(root);

  json_spirit::mObject player;
  reader.Read(player, "Player");
  reader.SetObject(player);
  int lives;
  reader.Read(lives, "Health");
  health.Set(lives);
  double cash;
  reader.Read(cash, "Money");
  money.Set(cash);
  int round;
  reader.Read(round, "CurrentRound");
  startRound.Set(round);
  reader.TryRead(unknown198, "FastTrackEnabled");
  reader.TryRead(unknown199, "ReverseEnabled");
  json_spirit::mArray inventory;
  reader.Read(inventory, "Inventory");
  for (size_t i = 0; i < inventory.size(); ++i) {
    reader.SetArray(inventory);
    json_spirit::mObject item;
    reader.ReadElement(item, i);
    reader.SetObject(item);
    std::string typeName;
    int amount = 0;
    if (!reader.TryRead(typeName, "Type")) continue;
    if (!reader.TryRead(amount, "Amount")) continue;
    {
      unsigned long type = GetAllowedType(typeName);
      std::map<unsigned long, ObfuscatedUInt>::iterator it = freeTowers.find(type);
      if (it != freeTowers.end())
        it->second += amount;
      else
        freeTowers.insert(std::pair<const unsigned long, ObfuscatedUInt>(type, ObfuscatedUInt(amount)));
    }
  }
  reader.SetObject(player);

  if (withTowers) {
    json_spirit::mArray towers;
    reader.Read(towers, "Towers");
    for (size_t i = 0; i < towers.size(); ++i) {
      reader.SetArray(towers);
      json_spirit::mObject tower;
      reader.ReadElement(tower, i);
      reader.SetObject(tower);
      std::string type;
      json_spirit::mArray position;
      json_spirit::mArray targetPosition;
      unsigned pops = 0;
      unsigned target = 0;
      unsigned upgradesA = 0;
      unsigned upgradesB = 0;
      unsigned spent = 0;
      unsigned age = 0;
      unsigned banked = 0;
      unsigned templeDamage = 0;
      int bushPersists = -1;
      int roundsWaited = 0;
      std::vector<SavedCreeper> creepers;
      int birds = 0;
      json_spirit::mArray heliPosition;
      CVec2 heliAt(0, 0);
      json_spirit::mArray heliTargetPosition;
      CVec2 heliTarget(0, 0);
      json_spirit::mArray heliPatrolA;
      json_spirit::mArray heliPatrolB;
      CVec2 patrolA(0, 0);
      CVec2 patrolB(0, 0);
      unsigned patrolTo = 0;
      unsigned heliMode;
      int acePath = 0;
      float aceAlong = 0;
      bool canUpgrade = true;
      bool limited = false;
      float timeLeft = 0;
      unsigned colour = CColour(255, 255, 255, 255);
      std::vector<SavedCooldown> cooldowns;
      bool canBeSold = true;
      if (!reader.TryRead(type, "Type")) continue;
      if (!reader.TryRead(position, "Position") || position.size() != 2) continue;
      if (!reader.TryRead(pops, "PopCount")) continue;
      if (!reader.TryRead(target, "Target")) continue;
              reader.TryRead(upgradesA, "UpgradePathA");
              reader.TryRead(upgradesB, "UpgradePathB");
              reader.TryRead(targetPosition, "TargetPosition");
              reader.TryRead(spent, "MoneySpent");
              reader.TryRead(acePath, "AceFlightPath");
              reader.TryRead(aceAlong, "AceFlightPathDistanceTravelled");
              reader.TryRead(birds, "BirdCount");
              reader.TryRead(banked, "BankedMoney");
              reader.TryRead(templeDamage, "TempleBonusDamage");
              reader.TryRead(canUpgrade, "CanUpgradeInMenu");
              if (reader.TryRead(limited, "TowerHasLimitedTime")) reader.TryRead(timeLeft, "TowerLimitedTimeRemaining");
              reader.TryRead(age, "Age");
              reader.TryRead(canBeSold, "CanBeSold");
              reader.TryRead(colour, "TowerColour");
              bool hasHeliAt = false, hasHeliTarget = false, hasPatrol = false;
              if (reader.TryRead(heliMode, "HeliFlightMode")) {
                hasHeliAt = reader.TryRead(heliPosition, "HeliPosition");
                hasHeliTarget = reader.TryRead(heliTargetPosition, "HeliTargetPosition");
                hasPatrol = reader.TryRead(heliPatrolA, "HeliPatrolPointA") && reader.TryRead(heliPatrolB, "HeliPatrolPointB") &&
                            reader.TryRead(patrolTo, "HeliTargetPatrolState");
                if (!hasHeliAt) {
                } else {
                  reader.SetArray(heliPosition);
                  reader.ReadElement(heliAt.x, 0);
                  reader.ReadElement(heliAt.y, 1);
                }
                if (hasHeliTarget) {
                  reader.SetArray(heliTargetPosition);
                  reader.ReadElement(heliTarget.x, 0);
                  reader.ReadElement(heliTarget.y, 1);
                }
                if (hasPatrol) {
                  reader.SetArray(heliPatrolA);
                  reader.ReadElement(patrolA.x, 0);
                  reader.ReadElement(patrolA.y, 1);
                  reader.SetArray(heliPatrolB);
                  reader.ReadElement(patrolB.x, 0);
                  reader.ReadElement(patrolB.y, 1);
                }
              }
              reader.SetObject(tower);
              json_spirit::mArray savedCooldowns;
              if (reader.TryRead(savedCooldowns, "WeaponCooldowns")) {
                for (unsigned k = 0; k < savedCooldowns.size(); ++k) {
                  reader.SetArray(savedCooldowns);
                  json_spirit::mArray both;
                  reader.ReadElement(both, k);
                  int slot = 0;
                  float left = 0;
                  reader.SetArray(both);
                  reader.ReadElement(slot, 0);
                  reader.ReadElement(left, 1);
                  cooldowns.push_back(SavedCooldown(slot, left));
                }
              }
              reader.SetObject(tower);
              reader.TryRead(bushPersists, "BushPersists");
              reader.TryRead(roundsWaited, "RoundsSinceLastCreeperShot");
              json_spirit::mArray savedCreepers;
              if (reader.TryRead(savedCreepers, "Creepers")) {
                for (unsigned k = 0; k < savedCreepers.size(); ++k) {
                  reader.SetArray(savedCreepers);
                  json_spirit::mObject creeper;
                  reader.ReadElement(creeper, k);
                  reader.SetObject(creeper);
                  int persists = 0;
                  float angle = 0;
                  reader.Read(persists, "Persists");
                  reader.Read(angle, "Angle");
                  std::vector<double> at;
                  reader.Read(at, "Position");
                  creepers.push_back(SavedCreeper(CVec2(at[0], at[1]), angle, persists));
                }
              }

              CVec2 at(0, 0);
              reader.SetArray(position);
              reader.ReadElement(at.x, 0);
              reader.ReadElement(at.y, 1);
              if (GameSettings::Get()->unknown40 == 1 && saved.major < 2) at += systems->map->GetOrigin();
              systems->towerTypes->side = 0;
              CBaseTower *t = systems->towerTypes->Make(type + ".tower");
              std::string file = type + ".tower";
              STowerInfo *info = systems->towerTypes->GetInfo(file);
              unsigned seed = rand();
              t->random.seed(seed);
              t->seed = seed;
              t->MoveTo(at);
              t->SetTargetMode(target, true);
              t->SetPops(pops);
              t->SetShadow(CColour(0, 0, 0, 0x40));
              t->worth = spent;
              t->unknown127 = canUpgrade;
              t->unknown125 = canBeSold;
              t->roundsLived = age;
              if (limited) t->duration = timeLeft;
              if (colour != CColour(255, 255, 255, 255)) t->SetColour(CColour(colour));
              if ((t->targetMode == 0x80 || t->targetMode == 0x40) && !targetPosition.empty()) {
                CVec2 aim(0, 0);
                reader.SetArray(targetPosition);
                reader.ReadElement(aim.x, 0);
                reader.ReadElement(aim.y, 1);
                t->SetAim(aim);
              }
              if (!info->targetModes.empty()) {
                if (std::find(info->targetModes.begin(), info->targetModes.end(), target) == info->targetModes.end()) {
                  target = info->targetModes[0];
                  t->SetTargetMode(target, true);
                  if (target == 0x80 || target == 0x40) t->SetAim(t->GetPosition());
                }
              }
              if (t->type == 0x800 && upgradesA == 4) t->unknown138 = false;
              for (unsigned k = 0; k < upgradesA; ++k) systems->towers->Upgrade(t, 0, false);
              for (unsigned k = 0; k < upgradesB; ++k) systems->towers->Upgrade(t, 1, false);
              systems->towers->Add(t);
              systems->towers->ClearPassive();
              systems->towers->HideRanges();
              systems->towers->PlayUpgradeSound();

              if (t->type == 0x800 && upgradesA == 4) {
                json_spirit::mArray slots;
                reader.SetObject(tower);
                if (reader.TryRead(slots, "EnabledWeaponSlots")) {
                  size_t n = slots.size();
                  reader.SetArray(slots);
                  for (size_t k = 0; k < n; ++k) {
                    bool on;
                    reader.ReadElement(on, k);
                    t->weapons[k]->SetEnabled(on);
                  }
                  if (t->weapons[7]->IsEnabled()) {
                    if (CWeapon *w = t->weapons[7]->GetWeapon()) {
                      TowerModifier m;
                      m.damage.scale = 1;
                      m.damage.add = templeDamage;
                      w->AddModifier(1, m);
                      w->tiers = templeDamage;
                    }
                  }
                }
              }

              if (!t->made.empty()) systems->aircraft->AddMade();
              systems->aircraft->ClearPassive();
              t->PlaceMade();
              for (std::vector<CBaseTower *>::iterator m = t->made.begin(); m != t->made.end(); ++m) {
                CAircraft *a = static_cast<CAircraft *>(*m);
                if (a->type == 0x80000000) {
                  a->SetMode(heliMode);
                  if (hasHeliAt) a->MoveTo(heliAt);
                  if (hasHeliTarget) a->SetHome(heliTarget);
                  if (hasPatrol) a->SetPatrol(patrolA, patrolB, patrolTo);
                } else if (a->type == 0x8000000) {
                  a->SetPath(acePath, true);
                  a->along = aceAlong;
                  a->Fly(0);
                }
              }
              if (t->type == 0x4000) {
                for (std::vector<CWeaponSlot *>::iterator s = t->weapons.begin(); s != t->weapons.end(); ++s) {
                  if (*s) {
                    CWeapon *w = (*s)->GetWeapon();
                    if (w && w->type == 0x67) w->AddToBank(banked);
                  }
                }
              }
              if (t->type == 0x800000000000000 || t->type == 0x400000000000000) {
                int slot = 0;
                for (int k = 0; k < birds; ++k) {
                  if (t->weapons[slot]) {
                    CWeapon *w = t->weapons[slot]->GetWeapon();
                    if (w) w->CanFire(0);
                  }
                  slot = (slot + 1) % t->weapons.size();
                }
              }
              if ((t->type == 0x100000000000000 || t->type == 0x200000000000000) && bushPersists >= 0) {
                for (unsigned k = 0; k < t->weapons.size(); ++k) {
                  if (t->weapons[k]) {
                    CWeapon *w = t->weapons[k]->GetWeapon();
                    if (w && w->type == (t->type == 0x100000000000000 ? 0x9c : 0x9d)) {
                      std::vector<CWeaponTask *> tasks;
                      w->GetTasks(0, tasks);
                      if (tasks.empty())
                        Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x2c1,
                                          "****** ERROR: trying to save bloonberry bush that has no projectiles *********");
                      bool found = false;
                      size_t n = tasks.size();
                    for (unsigned j = 0; j < n; ++j) {
                        CProjectile *p = tasks[j]->kind == 0 ? static_cast<CProjectile *>(tasks[j]) : 0;
                        if (p) {
                          p->pierce = bushPersists;
                          found = true;
                          break;
                        }
                      }
                      if (found) break;
                    }
                  }
                }
                if (t->type == 0x200000000000000) {
                  CWeapon *weapon = 0;
                  int slot = -1;
                  for (unsigned k = 0; k < t->weapons.size(); ++k) {
                    if (t->weapons[k]) {
                      CWeapon *w = t->weapons[k]->GetWeapon();
                      if (w && w->type == 0x9e) {
                        weapon = w;
                        slot = k;
                        break;
                      }
                    }
                  }
                  if (!weapon)
                    Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x2ec,
                                      "*************** Failed to find bloonberry bush pro creeper weapon ************");
                  if (roundsWaited >= 0) weapon->roundsWaited = roundsWaited;
                  CWeaponTask::Source source;
                  source.type.tower = 0x200000000000000;
                  source.type.weapon = 0x9e;
                  source.type.slot = slot;
                  SubtaskPath path;
                  path.weapon = 0x9e;
                  path.indices.push_back(0);
                  path.indices.push_back(0);
                  path.indices.push_back(0);
                  for (unsigned k = 0; k < creepers.size(); ++k) {
                    std::vector<CWeaponTask *> tasks;
                    systems->weapons->GetTasks(source, path, tasks, 0);
                    bool found = false;
                    size_t n = tasks.size();
                    for (unsigned j = 0; j < n; ++j) {
                      CProjectile *p = static_cast<CProjectile *>(tasks[j]);
                      if (p && p->kind == 0) {
                        p->SetWeapon(weapon);
                        p->SetTower(t);
                        p->modifiers = t->modifiers;
                        p->modifiers.Prepare();
                        p->canTargetCamo = p->CWeaponTask::modifiers.CanTargetCamo(p->canTargetCamo);
                        systems->tasks->Add(p);
                        p->Fire(0, creepers[k].at, CVec2(1, 0));
                        if (creepers[k].persists >= 0) {
                          if (p->sprite) p->sprite->SetAngle(creepers[k].angle);
                          p->pierce = creepers[k].persists;
                        }
                        found = true;
                        break;
                      }
                    }
                    if (!found)
                      Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x321, "******* Failed to find creeper projectile ***********");
                  }
                }
              }
              for (unsigned k = 0; k < cooldowns.size(); ++k) {
                int slot = cooldowns[k].slot;
                if (slot < 0 || slot >= (int)t->weapons.size()) {
                  Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x32c, "********** weapon cooldown slot (%lu) does not exists *********",
                                    slot);
                } else if (t->weapons[slot]) {
                  CWeapon *w = t->weapons[slot]->GetWeapon();
                  if (w) {
                    w->ResetCooldown();
                    w->activeTime = w->GetCooldown() - cooldowns[k].left;
                  }
                }
              }
    }
  }
  reader.SetObject(root);
  } catch (std::runtime_error &e) {
    Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x345, e.what());
    return false;
  } catch (...) {
    Logger::Get().Log(kGameProfile, __PRETTY_FUNCTION__, 0x34a, "GameProfile Loading error");
    return false;
  }
  loaded = true;
  return true;
}
