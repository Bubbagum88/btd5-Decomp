// The Odyssey: a few maps in a row with the same lives, on one of three paths, with a prize at the end
// (Game/Managers/OdysseyManager.cpp). COdysseyManager and the methods with a comment "in the binary" have their original names.
#pragma once
#include "../ability/file_system.h"
#include "../ability/game_rules.h"
#include "../ability/json_reader.h"
#include "../boss/game_packet.h"
#include "../boss/systems.h"

class CTrackList;
class CSprite;
// The engine's random numbers: minstd.
class MinStd {
public:
  MinStd(unsigned s = 1) { Seed(s); }
  void Seed(unsigned s) {
    state = s % 2147483647;
    if (state == 0) state = 1;
  }
  unsigned Next() { return state = state * 48271ul % 2147483647; }
  unsigned state;
};
const eGameDifficulty kOdysseyAny = (eGameDifficulty)4;
struct SOdysseyMap {
  std::string track;
  eGameDifficulty difficulty;                       // +0x18, kOdysseyAny = the path's
};
struct SOdysseyPath {
  SOdysseyPath() : difficulty(kOdysseyAny), lives(-1) {}
  void Add(SOdysseyMap map) { maps.push_back(map); }
  void SetExtraRules(json_spirit::mObject rules) { extraRules = rules; }
  void SetDefaults();
  eGameDifficulty difficulty;
  int lives;                                        // -1 = by difficulty
  std::vector<SOdysseyMap> maps;                    // +0x8
  json_spirit::mObject extraRules;                  // +0x20
};
struct SOdysseyReward {
  SOdysseyReward()
      : monkeyMoney(0), monkeyMoneyMultiplier(1), xp(0), xpMultiplier(1), tokens(0), tokensMultiplier(1),
        monkeyMoneyIgnoresMaps(true), xpIgnoresMaps(true), tokensIgnoreMaps(false) {}
  unsigned monkeyMoney, monkeyMoneyMultiplier;
  unsigned xp, xpMultiplier;                        // +0x8
  unsigned tokens, tokensMultiplier;                // +0x10
  bool monkeyMoneyIgnoresMaps, xpIgnoresMaps, tokensIgnoreMaps;  // +0x18, the prizes of the maps aren't added
  std::map<unsigned long, unsigned> agents, towers;  // +0x20
};
enum { kOdysseyNotStarted, kOdysseyRunning, kOdysseyWon, kOdysseyRewarded };

class COdysseyManager {
public:
  enum { kPaths = 3 };
  static const std::string kLayouts[kPaths];        // no code here reads them
  COdysseyManager();                                // 0x422e18
  void SetSystems(CGameSystemPointers *s);          // 0x422f60
  int CountEvents() const;                          // 0x422f70
  bool LoadSaved();
  bool Load();                                      // 0x423070, the one that the profile names
  void Generate(unsigned seed);                     // 0x423160, for when the server has none
  bool SetEvent(CSpecialEvents::SpecialEvent *event);  // 0x423d18
  void SortTracks(const std::string &id);           // 0x423e04
  bool ReadOdysseyFromJSON(json_spirit::mObject json, std::string id);  // in the binary
  bool LoadActiveOdyssey();                         // in the binary
  std::vector<std::string> GetRewardPictures() const;  // 0x425a80, layout files and numbers
  bool IsNew() const;                               // 0x426020
  bool IsEventRunning() const;                      // 0x426154
  bool HasCurrentOdysseyExpired();                  // in the binary
  void Start();                                     // 0x42641c
  void GenerateForWeek();                           // 0x4264e8
  void Save();                                      // 0x4265ac
  void Clear();                                     // 0x4266f8
  const std::string PickTrack(int difficulty, std::vector<std::string> used);  // 0x4268d0
  CSprite *CreateThumbnail(const std::string &track);  // 0x426d84
  void LoadProgress();                              // 0x426f70
  void UpdateLives();                               // 0x427040
  void Track(std::string name);                     // 0x42745c
  void AddUpRewards();                              // 0x427a78
  void SetPath(int index);                          // 0x427cc0
  void OnMapWon();                                  // 0x427cf8
  bool IsLastMap() const;                           // 0x427d74
  SGameScreenPacket *BuildGamePacket();             // 0x427db8
  void PrepareGamePacket();                         // 0x427e08
  void Reset();                                     // 0x42859c
  SOdysseyMap ReadMap(JSON_PropertyReader reader, json_spirit::mObject json);  // 0x428728
  void CheckTrack(std::string &track, int difficulty, const std::vector<std::string> &used);  // 0x4288fc
  SOdysseyReward ReadReward(JSON_PropertyReader reader, json_spirit::mObject json);  // 0x428bdc
  void AddRewardsOfMap(const std::string &track, eGameDifficulty difficulty, eGameDifficulty pathDifficulty, bool noMonkeyMoney, bool noTokens, bool noXP);  // 0x42976c
  unsigned long GetAgent(unsigned long type) const;
  void GiveRewards();                               // 0x429cc0
  std::string GetTimeText() const;                  // 0x429fd4
  bool IsEndingSoon() const;                        // 0x42a12c
  std::string GetHoursText() const;                 // 0x42a224

  bool HasEnded() const { return end < ServerClock::Get()->Now(); }
  unsigned long GetTimeLeft() const {
    unsigned long now = ServerClock::Get()->Now();
    return end - now;
  }
  const std::string GetTrack() const { return paths[path].maps[progress[path]].track; }
  json_spirit::mObject GetExtraRules() const { return paths[path].extraRules; }
  void Forget() {
    state = kOdysseyNotStarted;
    chosen = false;
    id = "";
    path = 0;
    seed = 0;
    lives = 0;
    for (int i = 0; i < kPaths; ++i) progress[i] = 0;
    Clear();
  }

  int rankRequired;
  int state;                                        // +0x4
  bool chosen, loaded;                              // +0x8
  unsigned long end;                                // +0x10, milliseconds
  bool generated;                                   // +0x18
  std::string id;                                   // +0x20
  int path;                                         // +0x38
  int startLives, lives;                            // +0x3c
  int progress[kPaths];                             // +0x44, maps won
  unsigned monkeyMoney, tokens, xp, agents, towers;  // +0x50, the prizes of the path
  MinStd random;                                    // +0x64
  unsigned seed;                                    // +0x68
  std::vector<std::string> tracks[5];               // +0x70, by difficulty
  SOdysseyPath paths[kPaths];                       // +0xe8
  SOdysseyReward rewards[kPaths];                   // +0x190
  CGameSystemPointers *systems;                     // +0x280
  CTrackList *trackList;                            // +0x288
  SGameScreenPacket *packet;                        // +0x290
  bool unknown298, unknown299;
  std::string eventId;                              // +0x2a0
  unsigned long started;                            // +0x2b8, seconds
  int sessions;                                     // +0x2c0
};
