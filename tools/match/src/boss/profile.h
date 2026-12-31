// The player's profile, the server's clock and the texts, as far as the boss event uses them. Class names are in the binary,
// member names are ours.
#pragma once
#include <string>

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
  void ClearBossEvent();                            // 0x48913c
  void Save(CFileSystem *files, bool now, bool upload);  // 0x48ab5c, meaning of the two flags not traced
  void SetBossEvent(std::string id) { bossEvent = id; }
  std::string GetBossEvent() const { return bossEvent; }
  char pad0[0x28];
  unsigned long rank;                               // +0x28
  char pad30[0x548 - 0x30];
  std::string bossEvent;                            // +0x548
  unsigned long nextBossTime;                       // +0x560
  unsigned long bossStarted;                        // +0x568
  unsigned bossTries;                                   // +0x570
  unsigned bossAttack;                                  // +0x574
};
