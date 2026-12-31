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
  char pad0[0x28];
  unsigned long rank;                               // +0x28
  char pad30[0x548 - 0x30];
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
