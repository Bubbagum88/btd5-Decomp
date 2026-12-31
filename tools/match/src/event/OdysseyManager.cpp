// The Odyssey: its paths, maps, lives and prizes.
// MATCH 0x422440 _GLOBAL__sub_I_OdysseyManager.cpp
// MATCH 0x422e18 _ZN15COdysseyManagerC2Ev
// MATCH 0x422f3c _ZN14SOdysseyRewardD2Ev
// MATCH 0x422f60 _ZN15COdysseyManager10SetSystemsEP19CGameSystemPointers
// MATCH 0x422f70 _ZNK15COdysseyManager11CountEventsEv
// MATCH 0x423070 _ZN15COdysseyManager4LoadEv
// NEAR  0x423160 _ZN15COdysseyManager8GenerateEj
// MATCH 0x423d18 _ZN15COdysseyManager8SetEventEPN14CSpecialEvents12SpecialEventE
// NEAR  0x423e04 _ZN15COdysseyManager10SortTracksERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x42439c _ZN15COdysseyManager19ReadOdysseyFromJSONENSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN11json_spirit10Value_implINS8_10Config_mapIS7_EEEENS0_4lessIS7_EENS5_INS0_4pairIKS7_SC_EEEEEES7_
// MATCH 0x425878 _ZN15COdysseyManager17LoadActiveOdysseyEv
// MATCH 0x425a80 _ZNK15COdysseyManager17GetRewardPicturesEv
// MATCH 0x426020 _ZNK15COdysseyManager5IsNewEv
// MATCH 0x426154 _ZNK15COdysseyManager14IsEventRunningEv
// MATCH 0x426284 _ZN15COdysseyManager24HasCurrentOdysseyExpiredEv
// MATCH 0x42641c _ZN15COdysseyManager5StartEv
// MATCH 0x4264e8 _ZN15COdysseyManager15GenerateForWeekEv
// MATCH 0x4265ac _ZN15COdysseyManager4SaveEv
// MATCH 0x426d84 _ZN15COdysseyManager15CreateThumbnailERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x426f70 _ZN15COdysseyManager12LoadProgressEv
// MATCH 0x427040 _ZN15COdysseyManager11UpdateLivesEv
// MATCH 0x42745c _ZN15COdysseyManager5TrackENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// NEAR  0x427a78 _ZN15COdysseyManager12AddUpRewardsEv
// MATCH 0x427cc0 _ZN15COdysseyManager7SetPathEi
// MATCH 0x427cf8 _ZN15COdysseyManager8OnMapWonEv
// MATCH 0x427d74 _ZNK15COdysseyManager9IsLastMapEv
// MATCH 0x427db8 _ZN15COdysseyManager15BuildGamePacketEv
// MATCH 0x427e08 _ZN15COdysseyManager17PrepareGamePacketEv
// MATCH 0x428398 _ZN17SGameScreenPacketaSERKS_
// MATCH 0x42859c _ZN15COdysseyManager5ResetEv
// MATCH 0x428728 _ZN15COdysseyManager7ReadMapE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x4288fc _ZN15COdysseyManager10CheckTrackERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEiRKNS0_6vectorIS6_NS4_IS6_EEEE
// MATCH 0x428bdc _ZN15COdysseyManager10ReadRewardE19JSON_PropertyReaderNSt6__ndk13mapINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN11json_spirit10Value_implINS9_10Config_mapIS8_EEEENS1_4lessIS8_EENS6_INS1_4pairIKS8_SD_EEEEEE
// MATCH 0x42976c _ZN15COdysseyManager15AddRewardsOfMapERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE15eGameDifficultyS9_bbb
// MATCH 0x429cc0 _ZN15COdysseyManager11GiveRewardsEv
// MATCH 0x429fd4 _ZNK15COdysseyManager11GetTimeTextEv
// MATCH 0x42a12c _ZNK15COdysseyManager12IsEndingSoonEv
// MATCH 0x42a224 _ZNK15COdysseyManager12GetHoursTextEv
// MATCH 0x42a33c _ZN14CTokensUpdatedD0Ev
// MATCH 0x42a340 _ZNSt6__ndk16vectorI11SOdysseyMapNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x42a4dc _ZNSt6__ndk114__split_bufferI11SOdysseyMapRNS_9allocatorIS1_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "../constants/easing_names.h"
#include "../constants/social_urls.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <algorithm>
#include <ctime>
#define SOURCE "Game/Managers/OdysseyManager.cpp"
#define FILE_NAME "$BUILD/JSON_Read.h"  // see BUILD in match.py
#include "odyssey_manager.h"
#include "../ability/base_factory.h"
#include "../ability/logger.h"
#include "../ability/sprite.h"
#include "../ability/tower_manager.h"
#include "analytics.h"

#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)
extern const char *const kOdysseyEvent __attribute__((visibility("default")));     // "btd5_od"
unsigned Hash(const char *text);                                                   // 0x83d450
unsigned long ReadDifficulty(const std::string &name, eGameDifficulty &out);              // 0x45eb6c

struct STrack {
  int difficulty;
  std::string id;                                 // +0x8
  std::string name;                               // +0x20
  int unlockRequirement, rankRequirement;         // +0x38
  bool hasWater, isNew, unknown42;                // +0x40
  std::vector<std::string> unknown48;
};
class CTrackList {
public:
  std::vector<STrack> GetTracks();                // 0x444660
};
class CMultipliers {
public:
  static CMultipliers *Get();                     // 0x435530
  float Find(int kind) const;                     // 0x43594c, 0x65 = Monkey Money
};
struct LabLevel {
  json_spirit::mObject factoryData;               // added to the files that factories read
  char pad18[0x148 - 0x18];
};
struct SLabInfo {
  std::string name, description, levelDescription, icon;
  std::vector<unsigned> levelGateway;             // +0x60
  std::vector<LabLevel> levels;                   // +0x78
  unsigned GetLevel(unsigned value) const {
    for (unsigned i = 0; i < levelGateway.size(); ++i)
      if (levelGateway[i] > value) return i;
    return levelGateway.size();
  }
};
class CLabFactory : public CBaseFactory<SLabInfo, SLabInfo> {
public:
  virtual SLabInfo *Create(const json_spirit::mObject &object);
  virtual SLabInfo *Instantiate(SLabInfo *info, int id);
};
struct PlacedTower {
  std::string type;
  std::vector<double> position;
  std::vector<int> upgrades;
};
struct SGameSetup {
  SGameSetup() : health(0), money(0.f), startRound(0) {}
  int health;
  float money;
  int startRound;
  std::vector<std::string> roundFiles;            // +0x10
  std::vector<std::pair<unsigned long, unsigned long>> inventory;  // +0x28
  std::vector<PlacedTower> towers;         // +0x40
  ~SGameSetup();                                  // 0x3c4374
};
class CGameSetupFactory : public CBaseFactory<SGameSetup, SGameSetup> {
public:
  CGameSetupFactory();                            // 0x3c1b98
  SGameSetup *ApplyAdjustment(const json_spirit::mObject &object);  // 0x3c1de4
  virtual SGameSetup *Create(const json_spirit::mObject &object);
  virtual SGameSetup *Instantiate(SGameSetup *info, int id);
  SGameSetup *base;                               // +0x80, a setup to change instead of a new one
  bool copiesBase, adjusting;
};
struct SGameRulesInfo;
class CGameRuleFactory : public CBaseFactory<SGameRulesInfo, CGameRules> {
public:
  CGameRuleFactory();                             // 0x3bbf40
  virtual SGameRulesInfo *Create(const json_spirit::mObject &object);
  virtual CGameRules *Instantiate(SGameRulesInfo *info, int id);
  SGameRulesInfo *base;                           // +0x80, rules to change instead of new ones
  bool copiesBase, adjusting;
};
template <class I, class P> void CBaseFactory<I, P>::SetSystems(CGameSystemPointers *s) {
  systems = s;
  json.files = s->files;
  textures = s->textures;
}
class CMonkeyMoneyUpdated : public IEvent {
public:
  CMonkeyMoneyUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;
};
class CTokensUpdated : public IEvent {
public:
  CTokensUpdated(const unsigned long &n) : amount(n) {}
  unsigned long amount;
};

static const char *const kDifficultyNames[] = {"Easy", "Medium", "Hard", "Impoppable"};
static const int kLives[] = {200, 150, 100, 1, 0};
static const unsigned long kWaterTower = 1 << 23;
static const int kMapCounts[] = {3, 4, 5};
static const int kMonkeyMoney[] = {1000, 2000, 4000};
static const int kXP[] = {20, 50, 100};
static const int kTokens[] = {2, 5, 10};

void SOdysseyPath::SetDefaults() {
  if (difficulty == kOdysseyAny) difficulty = (eGameDifficulty)0;
  if (lives < 0) lives = kLives[difficulty];
}

const std::string COdysseyManager::kLayouts[] = {"odyssey_bronze.json", "odyssey_silver.json", "odyssey_gold.json"};

COdysseyManager::COdysseyManager()
    : rankRequired(0), state(0), chosen(false), loaded(false), generated(false), id(""), path(0), startLives(0), lives(0), monkeyMoney(0),
      tokens(0), xp(0), agents(0), towers(0), seed(0), systems(0), trackList(0), packet(0), unknown298(false), unknown299(false),
      started(0), sessions(0) {
  for (int i = 0; i < kPaths; ++i) progress[i] = 0;
}
void COdysseyManager::SetSystems(CGameSystemPointers *s) {
  systems = s;
  trackList = s->tracks;
}
int COdysseyManager::CountEvents() const {
  std::vector<CSpecialEvents::SpecialEvent *> all = CSpecialEvents::Get()->AllOfType(kOdysseyEvent);
  return all.size();
}
inline __attribute__((always_inline)) bool COdysseyManager::LoadSaved() {
  if (!systems->profile->HasOdyssey()) return false;
  if (systems->profile->odysseyIsGenerated) {
    Generate(systems->profile->odysseySeed);
    return true;
  }
  std::string id = systems->profile->GetOdysseyId();
  CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindById(id);
  if (event) return SetEvent(event);
  return false;
}
bool COdysseyManager::Load() {
  loaded = LoadSaved();
  return loaded;
}
void COdysseyManager::Generate(unsigned number) {
  generated = true;
  random.Seed(number);
  std::vector<std::string> used;
  SortTracks(StringHelper::Format("created_%d", number));
  SOdysseyMap last;
  last.track = PickTrack(0, used);
  last.difficulty = (eGameDifficulty)0;
  for (int i = 0; i < kPaths; ++i) {
    used.clear();
    used.push_back(last.track);
    paths[i].maps.clear();
    paths[i].difficulty = (eGameDifficulty)i;
    paths[i].Add(last);
    for (int j = 0; j < kMapCounts[i] - 1; ++j) {
      SOdysseyMap map;
      std::string track = PickTrack(i, used);
      map.track = track;
      map.difficulty = (eGameDifficulty)0;
      used.push_back(track);
      paths[i].Add(map);
    }
    rewards[i].monkeyMoney = kMonkeyMoney[i];
    rewards[i].monkeyMoneyMultiplier = 1;
    rewards[i].xp = kXP[i];
    rewards[i].xpMultiplier = 1;
    rewards[i].tokens = kTokens[i];
    rewards[i].tokensMultiplier = 1;
    rewards[i].monkeyMoneyIgnoresMaps = true;
    rewards[i].xpIgnoresMaps = false;
    rewards[i].tokensIgnoreMaps = true;
    paths[i].SetDefaults();
  }
  id = StringHelper::Format("generated_%d", number);
  time_t now = ServerClock::Get()->Now() / 1000;
  int day = localtime(&now)->tm_wday;
  tm *time = localtime(&now);
  time->tm_sec = 0;
  time->tm_min = 0;
  time->tm_hour = 0;
  time->tm_mday += day <= 0 ? 2 : day == 1 ? 1 : 8 - day;
  end = mktime(time) * 1000;
}
bool COdysseyManager::SetEvent(CSpecialEvents::SpecialEvent *event) {
  id = event->id;
  end = event->end;
  SortTracks(event->id);
  loaded = ReadOdysseyFromJSON(event->metadata, id);
  bool ok = loaded;
  if (ok) eventId = event->id;
  return ok;
}
static int IndexOf(const std::vector<std::string> &in, std::string value) {
  std::vector<std::string>::const_iterator i = std::find(in.begin(), in.end(), value);
  return i == in.end() ? -1 : i - in.begin();
}
void COdysseyManager::SortTracks(const std::string &id) {
  Clear();
  for (int i = 0; i < 5; ++i) tracks[i].clear();
  std::vector<STrack> all = trackList->GetTracks();
  std::vector<std::string> allowed = systems->profile->GetOdysseyTracks(id);
  if (allowed.size() == 0) {
    for (const STrack &track : all) allowed.push_back(track.id);
    systems->profile->SetOdysseyTracks(id, allowed);
  }
  std::string text;
  for (const std::string &track : allowed) text += "\n" + track;
  for (const STrack &track : all) {
    if ((unsigned)track.difficulty < 5 && IndexOf(allowed, track.id) != -1) {
      if ((track.id == "ice_flow" || track.id == "challenger_deep") && !systems->profile->IsTowerUnlocked(kWaterTower)) continue;
      tracks[track.difficulty].push_back(track.id);
    }
  }
}
bool COdysseyManager::ReadOdysseyFromJSON(json_spirit::mObject json, std::string id) {
  try {
    random.Seed(Hash(id.c_str()));
    Clear();
    JSON_PropertyReader reader;
    reader.SetObject(json);
    int rank = 0;
    reader.TryRead(rank, "nk_rank_required");
    rankRequired = std::max(rank, 0);
    reader.SetObject(json);
    json_spirit::mObject rules;
    if (reader.TryRead(rules, "Rules")) {
      reader.SetObject(rules);
      reader.SetObject(json);
    }
    json_spirit::mObject first;
    reader.Read(first, "InitialMap");
    SOdysseyMap last = ReadMap(reader, first);
    reader.SetObject(json);
    std::vector<std::string> used;
    json_spirit::mArray list;
    reader.Read(list, "Paths");
    for (size_t i = 0; i < list.size(); ++i) {
      CheckTrack(last.track, i, used);
      used.push_back(last.track);
      paths[i].Add(last);
      json_spirit::mObject entry;
      reader.SetArray(list);
      reader.ReadElement(entry, i);
      reader.SetObject(entry);
      json_spirit::mObject info;
      if (reader.TryRead(info, "PathInfo")) {
        reader.SetObject(info);
        unsigned health = 0;
        reader.TryRead(health, "Health");
        paths[i].lives = health;
      }
      size_t count = 0;  // the game has some constant local here: only the place of a nop shows it
      json_spirit::mArray maps;
      paths[i].difficulty = (eGameDifficulty)i;
      reader.SetObject(entry);
      reader.Read(maps, "MapInfo");
      if (maps.size() == 0) LOG(0x484, "Odyssey PATH has no maps ODYSSEY ( %s)  PATH (%d)!!!!", id.c_str(), (int)i);
      for (size_t j = 0; j < maps.size(); ++j) {
        json_spirit::mObject object;
        reader.SetArray(maps);
        reader.ReadElement(object, j);
        SOdysseyMap map = ReadMap(reader, object);
        CheckTrack(map.track, i, used);
        used.push_back(map.track);
        paths[i].Add(map);
      }
      json_spirit::mObject reward;
      reader.SetObject(entry);
      if (reader.TryRead(reward, "CompletionReward")) rewards[i] = ReadReward(reader, reward);
      json_spirit::mObject extra;
      reader.SetObject(entry);
      if (reader.TryRead(extra, "AdditionalRules")) paths[i].SetExtraRules(extra);
      paths[i].SetDefaults();
    }
    return true;
  } catch (const JSON_PropertyException &e) {
    LOG(0x4b3, e.what());
    return false;
  }
}
bool COdysseyManager::LoadActiveOdyssey() {
  unsigned long now = ServerClock::Get()->Now();
  if (!CSpecialEvents::Get()->IsRunning(kOdysseyEvent, now)) {
    LOG(0x111, "No active odysseys were found in event list");
    return false;
  }
  CSpecialEvents::SpecialEvent *event = CSpecialEvents::Get()->FindRunning(kOdysseyEvent, now);
  return SetEvent(event);
}
std::vector<std::string> COdysseyManager::GetRewardPictures() const {
  std::vector<std::string> out;
  if (monkeyMoney) {
    if (monkeyMoney >= 1500) out.push_back("reward_hard_mm.json");
    else if (monkeyMoney >= 500) out.push_back("reward_medium_mm.json");
    else out.push_back("rewards_easy_mm.json");
    unsigned base = monkeyMoney;
    int money = CMultipliers::Get()->Find(0x65) * base;
    std::string text = StringHelper::Format("$%d", (unsigned)money);
    out.push_back(text);
  }
  if (tokens) {
    if (tokens >= 4) out.push_back("reward_hard_tokens.json");
    else if (tokens >= 2) out.push_back("reward_medium_tokens.json");
    else out.push_back("rewards_easy_tokens.json");
    std::string text = StringHelper::Format("%d", (unsigned)tokens);
    out.push_back(text);
  }
  if (agents) {
    if (agents >= 5) out.push_back("reward_hard_agents.json");
    else if (agents >= 3) out.push_back("reward_medium_agents.json");
    else out.push_back("rewards_easy_agents.json");
    std::string text = StringHelper::Format("x%d", (unsigned)agents);
    out.push_back(text);
  }
  return out;
}
bool COdysseyManager::IsNew() const {
  if (systems->profile->rank < 20) return false;
  if (!loaded) return true;
  return id != systems->profile->GetOdysseyId();
}
bool COdysseyManager::IsEventRunning() const {
  unsigned long now = ServerClock::Get()->Now();
  return CSpecialEvents::Get()->IsRunning(kOdysseyEvent, now);
}
bool COdysseyManager::HasCurrentOdysseyExpired() {
  if (!loaded) {
    LOG(0x1a5, "Checking odyssey expiry before its been loaded!!");
    return false;
  }
  if (systems->profile->HasOdyssey() && id != systems->profile->GetOdysseyId()) return true;
  return end < ServerClock::Get()->Now();
}
void COdysseyManager::Start() {
  Forget();
  if (!LoadActiveOdyssey()) GenerateForWeek();
  loaded = true;
  chosen = true;
  sessions = 1;
  started = ServerClock::Get()->Now() / 1000;
  Save();
}
void COdysseyManager::GenerateForWeek() {
  time_t now = ServerClock::Get()->Now() / 1000;
  tm *time = localtime(&now);
  seed = (time->tm_yday - time->tm_wday + 10) / 7 + time->tm_year;
  Generate(seed);
}
void COdysseyManager::Save() {
  systems->profile->SetOdysseyChosen(chosen);
  systems->profile->SetOdysseyId(id, kPaths);
  if (chosen) {
    systems->profile->odysseyState = state;
    systems->profile->SetOdysseyPath(path);
    systems->profile->odysseyIsGenerated = generated;
    systems->profile->odysseySeed = seed;
    for (int i = 0; i < kPaths; ++i) systems->profile->SetOdysseyProgress(i, progress[i]);
    systems->profile->SetOdysseyLives(lives);
  }
  systems->profile->odysseyStarted = started;
  systems->profile->odysseySessions = sessions;
  systems->profile->Save(systems->files, true, true);
}
void COdysseyManager::Clear() {
  for (int i = 0; i < kPaths; ++i) {
    paths[i].maps.clear();
    rewards[i] = SOdysseyReward();
  }
}
const std::string COdysseyManager::PickTrack(int difficulty, std::vector<std::string> used) {
  std::vector<std::string> from;
  switch (difficulty) {
    case 0:
      from = tracks[0];
      break;
    case 1:
      from = tracks[1];
      break;
    case 2:
      from.reserve(tracks[1].size() + tracks[2].size());
      from.insert(from.end(), tracks[1].begin(), tracks[1].end());
      from.insert(from.end(), tracks[2].begin(), tracks[2].end());
      break;
    case 3:
      from.reserve(tracks[2].size() + tracks[3].size());
      from.insert(from.end(), tracks[2].begin(), tracks[2].end());
      from.insert(from.end(), tracks[3].begin(), tracks[3].end());
      break;
    default:
      from = tracks[0];
  }
  for (size_t i = 0; i < used.size(); ++i) {
    std::string track = used[i];
    for (size_t j = 0; j < from.size(); ++j) from.erase(std::remove(from.begin(), from.end(), track), from.end());
  }
  return from[random.Next() % from.size()];
}
CSprite *COdysseyManager::CreateThumbnail(const std::string &track) {
  CSprite *sprite =
      new CSprite(0, 0, systems->textures->GetSpriteInfoPtr("random_mission_map_thumbs", "random_" + track + "_thumb"), false);
  sprite->SetScaleX(0.88f);
  sprite->SetScaleY(0.88f);
  return sprite;
}
void COdysseyManager::LoadProgress() {
  chosen = systems->profile->HasOdyssey();
  if (chosen) {
    state = systems->profile->odysseyState;
    path = systems->profile->GetOdysseyPath();
    generated = systems->profile->odysseyIsGenerated;
    seed = systems->profile->odysseySeed;
    for (int i = 0; i < kPaths; ++i) progress[i] = systems->profile->GetOdysseyProgress(i);
    lives = systems->profile->GetOdysseyLives();
    started = systems->profile->odysseyStarted;
    sessions = systems->profile->odysseySessions;
    UpdateLives();
  }
}
void COdysseyManager::UpdateLives() {
  if (path < 0) {
    startLives = 0;
    return;
  }
  int own = paths[path].lives, extra = 0;
  AddUpRewards();
  for (unsigned i = 0; i < systems->profile->labs.size(); ++i) {
    std::string lab = systems->profile->labs[i];
    if (lab == "StartingLives") {
      SLabInfo *info = systems->labs->GetInfo(lab + ".json");
      unsigned level = info->GetLevel(systems->profile->GetLabLevel(lab));
      if (level > 0) {
        CGameSetupFactory factory;
        factory.SetSystems(systems);
        SLabInfo *lives = systems->labs->GetInfo("StartingLives.json");
        SGameSetup setup;
        factory.base = &setup;
        factory.copiesBase = false;
        factory.ApplyAdjustment(lives->levels[level - 1].factoryData);
        extra = setup.health;
      }
    }
  }
  startLives = extra + own;
}
void COdysseyManager::Track(std::string name) {
  unsigned long now = ServerClock::Get()->Now() / 1000;
  CTracking::Get()->Send(CTrackingEvent(name) << "Odyssey" << id << "Path" << path << "Progress" << progress[path] << "LivesLeft"
                                              << lives << "StartTime" << started << "TimeNow" << now << "SessionCount" << sessions,
                         true, false, 2);
}
void COdysseyManager::AddUpRewards() {
  monkeyMoney = tokens = xp = agents = towers = 0;
  for (int i = 0; i < (int)paths[path].maps.size(); ++i)
  {
    std::string track = paths[path].maps[i].track;
    AddRewardsOfMap(track, paths[path].maps[i].difficulty, (eGameDifficulty)path, rewards[path].monkeyMoneyIgnoresMaps,
                    rewards[path].tokensIgnoreMaps, rewards[path].xpIgnoresMaps);
  }
  const SOdysseyReward &reward = rewards[path];
  monkeyMoney += reward.monkeyMoney;
  monkeyMoney *= reward.monkeyMoneyMultiplier;
  tokens += reward.tokens;
  tokens *= reward.tokensMultiplier;
  xp += reward.xp;
  xp *= reward.xpMultiplier;
  for (std::map<unsigned long, unsigned>::const_iterator i = reward.agents.begin(); i != reward.agents.end(); ++i)
    if (i->second) agents += i->second;
  for (std::map<unsigned long, unsigned>::const_iterator i = reward.towers.begin(); i != reward.towers.end(); ++i)
    if (i->second) towers += i->second;
}
void COdysseyManager::SetPath(int index) {
  path = index;
  UpdateLives();
  lives = startLives;
  if (path < 0) chosen = false;
  Save();
}
void COdysseyManager::OnMapWon() {
  if (state == kOdysseyNotStarted) {
    state = kOdysseyRunning;
  } else if (state == kOdysseyRunning && progress[path] == (int)paths[path].maps.size() - 1) {
    state = kOdysseyWon;
    ++progress[path];
  } else {
    ++progress[path];
  }
  Save();
}
bool COdysseyManager::IsLastMap() const { return state == kOdysseyRunning && progress[path] == (int)paths[path].maps.size() - 1; }
SGameScreenPacket *COdysseyManager::BuildGamePacket() {
  PrepareGamePacket();
  SGameScreenPacket *out = new SGameScreenPacket;
  *out = *packet;
  return out;
}
void COdysseyManager::PrepareGamePacket() {
  std::string name;
  eGameDifficulty difficulty = paths[path].maps[progress[path]].difficulty;
  if (difficulty == kOdysseyAny) difficulty = (eGameDifficulty)path;
  name = kDifficultyNames[difficulty];
  if (packet) {
    delete packet;
    packet = 0;
  }
  packet = new SGameScreenPacket;
  packet->modes.push_back("Default/Default.mode");
  packet->modes.push_back("Difficulty/" + name + ".mode");
  packet->modes.push_back("Maps/" + GetTrack() + ".mode");
  packet->modes.push_back("Modes/Odyssey.mode");
  packet->extraRules = GetExtraRules();
  packet->unknown40 = "None";
  packet->mode = 1;
  packet->unknown40 = "";
  packet->unknown58 = "";
  packet->difficulty = difficulty;
  packet->kind = 0;
  packet->track = GetTrack();
  bool saved = systems->files->Exists("Odyssey.save", systems->files->policy);
  packet->unknowna0 = !saved;
}
void COdysseyManager::Reset() {
  std::string save = "Odyssey.save";
  if (systems->files->Exists(save, systems->files->policy)) systems->files->FileDelete(save, systems->files->policy);
  systems->profile->SetOdysseyTracks("", std::vector<std::string>());
  Forget();
  Save();
}
SOdysseyMap COdysseyManager::ReadMap(JSON_PropertyReader reader, json_spirit::mObject json) {
  SOdysseyMap out;
  reader.SetObject(json);
  std::string track;
  reader.Read(track, "Map");
  std::string name = "";
  eGameDifficulty difficulty = kOdysseyAny;
  if (reader.TryRead(name, "Difficulty")) ReadDifficulty(name, difficulty);
  out.track = track;
  out.difficulty = difficulty;
  return out;
}
// Another map when the player doesn't have this one.
void COdysseyManager::CheckTrack(std::string &track, int difficulty, const std::vector<std::string> &used) {
  bool found = false;
  for (int i = 0; i < 5 && !found; ++i) {
    for (std::string own : tracks[i]) {
      if (own == track) {
        found = true;
        break;
      }
    }
  }
  if (!found) {
    std::string other = PickTrack(difficulty, used);
    track = other;
  }
}
SOdysseyReward COdysseyManager::ReadReward(JSON_PropertyReader reader, json_spirit::mObject json) {
  SOdysseyReward out;
  reader.SetObject(json);
  reader.TryRead(out.monkeyMoney, "MonkeyMoney");
  reader.TryRead(out.monkeyMoneyMultiplier, "MonkeyMoneyMultiplier");
  reader.TryRead(out.xp, "XP");
  reader.TryRead(out.xpMultiplier, "XPMultiplier");
  reader.TryRead(out.tokens, "Tokens");
  reader.TryRead(out.tokensMultiplier, "TokensMultiplier");
  reader.TryRead(out.monkeyMoneyIgnoresMaps, "MonkeyMoneyIgnoreMapRewards");
  reader.TryRead(out.xpIgnoresMaps, "XPIgnoreMapRewards");
  reader.TryRead(out.tokensIgnoreMaps, "TokensIgnoreMapRewards");
  json_spirit::mArray agents;
  if (reader.TryRead(agents, "Agents")) {
    for (size_t i = 0; i < agents.size(); ++i) {
      reader.SetArray(agents);
      json_spirit::mObject entry;
      reader.ReadElement(entry, i);
      reader.SetObject(entry);
      std::string type;
      unsigned amount = 0;
      reader.Read(type, "Type");
      reader.Read(amount, "Amount");
      unsigned long agent = systems->towerTypes->Find(0, type);
      std::map<unsigned long, unsigned>::iterator at = out.agents.find(agent);
      if (at == out.agents.end()) out.agents[agent] = amount;
      else at->second += amount;
    }
  }
  reader.SetObject(json);
  json_spirit::mArray towers;
  if (reader.TryRead(towers, "Towers")) {
    for (size_t i = 0; i < towers.size(); ++i) {
      reader.SetArray(towers);
      json_spirit::mObject entry;
      reader.ReadElement(entry, i);
      reader.SetObject(entry);
      std::string type;
      unsigned amount = 0;
      reader.Read(type, "Type");
      reader.Read(amount, "Amount");
      unsigned long tower = systems->towerTypes->Find(0, type);
      std::map<unsigned long, unsigned>::iterator at = out.towers.find(tower);
      if (at == out.towers.end()) out.towers[tower] = amount;
      else at->second += amount;
    }
  }
  return out;
}
void COdysseyManager::AddRewardsOfMap(const std::string &track, eGameDifficulty difficulty, eGameDifficulty pathDifficulty, bool noMonkeyMoney, bool noTokens,
                                      bool noXP) {
  if (difficulty == kOdysseyAny) difficulty = pathDifficulty;
  std::string name;
  name = kDifficultyNames[difficulty];
  CGameRuleFactory factory;
  factory.SetSystems(systems);
  SGameScreenPacket *game = new SGameScreenPacket;
  game->modes.push_back("Default/Default.mode");
  game->modes.push_back("Difficulty/" + name + ".mode");
  game->modes.push_back("Maps/" + track + ".mode");
  for (size_t i = 0; game->modes.size() > i; ++i) factory.base = factory.GetInfo(game->modes[i]);
  CGameRules *rules = factory.Make(game->modes.back(), 0);
  if (!noMonkeyMoney) {
    float base = rules->monkeyMoney, multiplier = rules->monkeyMoneyMultiplier, scale = rules->rewardScale;
    float modeMultiplier = rules->modeMonkeyMoneyMultiplier;
    unsigned money = multiplier * scale * modeMultiplier * base;
    monkeyMoney += (int)(CMultipliers::Get()->Find(0x65) * money);
  }
  if (!noTokens) tokens += rules->tokens;
  if (!noXP) xp += rules->xp;
  delete rules;
}
// The pro version, once the player's tower could have the upgrades for it.
inline unsigned long COdysseyManager::GetAgent(unsigned long type) const {
  unsigned have = systems->profile->GetTowerXP(type);
  unsigned needed = systems->towerTypes->GetInfoByType(type)->levels[0][0].xp;
  return have >= needed ? systems->towerTypes->GetProVersion(type) : type;
}
void COdysseyManager::GiveRewards() {
  if (state != kOdysseyWon) return;
  Track("OdysseyComplete");
  systems->profile->AddMonkeyMoney(monkeyMoney, true);
  systems->profile->AddTokens(tokens);
  systems->profile->AddXP(xp);
  systems->events->Send(new CMonkeyMoneyUpdated(systems->profile->monkeyMoney));
  systems->events->Send(new CTokensUpdated(systems->profile->tokens));
  for (std::map<unsigned long, unsigned>::iterator i = rewards[path].agents.begin(); i != rewards[path].agents.end(); ++i) {
    unsigned long agent = GetAgent(i->first);
    for (unsigned n = 0; n < i->second; ++n) systems->profile->AddAgent(agent);
  }
  for (std::map<unsigned long, unsigned>::iterator i = rewards[path].towers.begin(); i != rewards[path].towers.end(); ++i) {
    unsigned long type = i->first;
    for (unsigned n = 0; n < i->second; ++n) systems->profile->AddAgent(type);
  }
  state = kOdysseyRewarded;
  Save();
}
std::string COdysseyManager::GetTimeText() const {
  if (HasEnded()) return systems->loc->GetText("LOC_ODYSSEY_EXPIRED");
  unsigned long left = GetTimeLeft();
  return systems->loc->FormatTime(left / 1000);
}
bool COdysseyManager::IsEndingSoon() const {
  return loaded && chosen && state != kOdysseyNotStarted && state < kOdysseyWon && !HasEnded() &&
         GetTimeLeft() < 24 * 60 * 60 * 1000;
}
std::string COdysseyManager::GetHoursText() const {
  std::string text = "";
  int seconds = GetTimeLeft() / 1000;
  text = StringHelper::Format(systems->loc->GetText(0x148), (int)(seconds / 3600 + 1));
  return text;
}
