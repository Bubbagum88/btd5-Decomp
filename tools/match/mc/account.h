// The account at Ninja Kiwi. Names are ours.
#pragma once
#include <string>

struct AccountUser {
  std::string id;
  char pad18[0x99];
  unsigned char flags;                  // +0xb1, 0x20 = no check of the profile's owner; what it means isn't traced
};

class Account {
public:
  static Account &Get();                // 0xc3cea8
  const AccountUser &User() const;      // 0xc3d080
  int State() const;                    // 0xc3d0bc
};
