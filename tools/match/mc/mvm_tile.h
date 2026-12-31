// A captured or attackable tile of a Monkey vs Monkey match. CMVMManager is in the binary,
// other names are ours unless noted.
#pragma once
#include <string>
#include "tile.h"

struct MVMOpponent {
  MVMOpponent(const std::string &name_ = std::string(), int level_ = 0, int honor_ = 0, int avatar_ = 0,
              const std::string &clan_ = std::string())
      : name(name_), level(level_), honor(honor_), avatar(avatar_), clan(clan_) {}
  template <class A> void Serialize(A &a, A &);
  std::string id;
  std::string name;            // +0x18
  unsigned level, honor, avatar;    // +0x30
  std::string clan;            // +0x40
};

// The class name is in the binary; the member names are those of the saved file.
class CAttackData {
public:
  CAttackData();               // 0x7b86f8
  template <class A> void Serialize(A &a, A &);
  int strongestBloon;
  unsigned theme;                   // +4
  bool extraStrong;            // +8
  int researchLevel;           // +0xc
  bool isRevenge;              // +0x10
  long received;               // +0x18
  std::string messageId;       // +0x20
  MVMOpponent attacker;        // +0x38
};

class CMVMManager {
public:
  // Copies the match tile at that position; false when there is none.
  bool FindTile(const GridPoint &position, CAttackData *out) const;  // 0x7456f8
};
