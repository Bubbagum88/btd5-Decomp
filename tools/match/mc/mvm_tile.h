// A captured or attackable tile of a Monkey vs Monkey match. CMVMManager is in the binary,
// other names are ours.
#pragma once
#include <string>
#include "tile.h"

struct MVMOpponent {
  MVMOpponent(const std::string &name_ = std::string(), int a_ = 0, int b_ = 0, int c_ = 0,
              const std::string &city_ = std::string())
      : name(name_), a(a_), b(b_), c(c_), city(city_) {}
  std::string id;
  std::string name;            // +0x18
  int a, b, c;                 // +0x30
  std::string city;            // +0x40
};

struct MVMTile {
  MVMTile();                   // 0x7b86f8
  int kind;
  int slots;                   // +4
  bool used;                   // +8
  int rank;                    // +0xc
  bool fromServer;             // +0x10
  long unused;                 // +0x18, starts at 0
  std::string attackId;        // +0x20
  MVMOpponent opponent;        // +0x38
};

class CMVMManager {
public:
  // Copies the match tile at that position; false when there is none.
  bool FindTile(const GridPoint &position, MVMTile *out) const;  // 0x7456f8
};
