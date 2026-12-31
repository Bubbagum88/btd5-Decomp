// The player's profile, the server's clock and the texts, as far as the boss event uses them. Class names are in the binary,
// member names are ours.
#pragma once
#include <string>
#include <vector>

struct SLanguage;
class CFileSystem;
// The server's time, milliseconds.
class ServerClock {
public:
  ServerClock();                                    // 0x7f6700
  unsigned long Now() const;                        // 0x7f6cf0
  static ServerClock *Get() {
    if (!s_instance) s_instance = new ServerClock;
    return s_instance;
  }
  char pad0[0x90];
  static ServerClock *s_instance __attribute__((visibility("default")));                   // 0xbf9e20
};
class CLoc {
public:
  std::string GetText(const std::string &key, const SLanguage *language = 0) const;  // 0x7d56e8
  std::string GetText(unsigned id, const SLanguage *language = 0) const;  // 0x7d5b10
  bool HasText(const std::string &key) const;       // 0x7d5e10
  std::string FormatTime(unsigned long seconds) const;  // 0x7d5ecc
};

class CPlayerProfile {
public:
  void ClearMixNMatchEvent();                       // 0x4891c0
  void SetMixNMatchEvent(std::string id) { mixNMatchEvent = id; }
  std::string GetMixNMatchEvent() const { return mixNMatchEvent; }
  void ClearCrucibleEvent();                        // 0x489180
  void SetCrucibleEvent(std::string id) { crucibleEvent = id; }
  std::string GetCrucibleEvent() const { return crucibleEvent; }
  void ClearBossEvent();                            // 0x48913c
  void Save(CFileSystem *files, bool now, bool upload);  // 0x48ab5c, meaning of the two flags not traced
  void SetBossEvent(std::string id) { bossEvent = id; }
  std::string GetBossEvent() const { return bossEvent; }
  void StartBloonvasionDay();                       // 0x489168
  void ClearBloonvasionEvent();                     // 0x489200
  void SetBloonvasionEvent(std::string id) { bloonvasionEvent = id; }
  std::string GetBloonvasionEvent() const { return bloonvasionEvent; }
  void SetBloonvasionPrizes(std::vector<std::string> prizes) { bloonvasionPrizes = prizes; }
  std::vector<std::string> GetBloonvasionPrizes() const { return bloonvasionPrizes; }  // 0x409604
  bool HasOdyssey() const;                          // 0x4a8108
  std::string GetOdysseyId() const;                 // 0x4a8128
  int GetOdysseyPath() const;                       // 0x4a8134
  int GetOdysseyProgress(int path) const;           // 0x4a813c
  int GetOdysseyLives() const;                      // 0x4a816c
  void SetOdysseyChosen(bool chosen);               // 0x4a8174
  void SetOdysseyId(std::string id, int paths);     // 0x4a8184
  void SetOdysseyPath(int path);                    // 0x4a8364
  void SetOdysseyProgress(int path, int maps);      // 0x4a836c
  void SetOdysseyTracks(const std::string &id, const std::vector<std::string> &tracks);  // 0x4a8378
  std::vector<std::string> GetOdysseyTracks(const std::string &id) const;  // 0x4a83b8, empty for another Odyssey
  void SetOdysseyLives(int lives);                  // 0x4a8588
  void AddMonkeyMoney(unsigned amount, bool announce);  // 0x4a5898
  void AddTokens(unsigned amount);                  // 0x4a5910
  bool AddXP(const float &amount);                  // 0x477b94
  void AddAgent(unsigned long type);                // 0x4778ac
  const float &GetTowerXP(const unsigned long &type) const;  // 0x475828
  const float &GetLabLevel(const std::string &name) const;   // 0x4756a4
  void ClearQuests();                               // 0x4a6fd4
  void RemoveQuest(std::string id);                 // 0x4a6fe0
  void SetQuest(std::string id, bool rewarded, int startDay, int progress);  // 0x4897c0
  struct SQuestProgress *GetQuest(std::string id) const;  // 0x4a70d8
  int GetSpecialtyLevel(const std::string &file) const;      // 0x4a762c, 0 to 4
  bool IsTowerUnlocked(const unsigned long &type) const;     // 0x48a834
  char pad0[0x28];
  unsigned long rank;                               // +0x28
  char pad30[0x228 - 0x30];
  unsigned long monkeyMoney, tokens;                // +0x228
  char pad238[0x300 - 0x238];
  std::vector<std::string> labs;                    // +0x300, what was bought in the lab
  char pad318[0x464 - 0x318];
  bool odysseyChosen;                               // +0x464, the player chose a path
  bool unknown465;                                  // cleared when another Odyssey starts
  int odysseyState;                                 // +0x468
  std::string odysseyId;                            // +0x470
  int odysseyPath;                                  // +0x488, -1 = none
  int odysseyLives;                                 // +0x48c
  std::vector<int> odysseyProgress;                 // +0x490, by path
  bool odysseyIsGenerated;                          // +0x4a8
  unsigned odysseySeed;                             // +0x4ac
  unsigned long odysseyStarted;                     // +0x4b0, seconds
  int odysseySessions;                              // +0x4b8
  std::string odysseyTracksId;                      // +0x4c0, the Odyssey that the next list is for
  std::vector<std::string> odysseyTracks;           // +0x4d8
  char pad4f0[0x548 - 0x4f0];
  std::string bossEvent;                            // +0x548
  unsigned long nextBossTime;                       // +0x560
  unsigned long bossStarted;                        // +0x568
  unsigned bossTries;                                   // +0x570
  unsigned bossAttack;                                  // +0x574
  std::vector<std::string> bloonvasionPrizes;       // +0x578, of the day that was played last
  std::string bloonvasionEvent;                     // +0x590
  unsigned long bloonvasionPlayed;                  // +0x5a8, when
  int bloonvasionDay;                               // +0x5b0, only cleared here
  int unused5b4;                                    // -1 when a day starts
  int bloonvasionPaid, bloonvasionRounds;           // +0x5b8, the rounds that prizes were given for, and those reached
  std::string crucibleEvent;                        // +0x5c0
  std::string unknown5d8;
  char pad5f0[8];
  std::string mixNMatchEvent;                       // +0x5f8
};
