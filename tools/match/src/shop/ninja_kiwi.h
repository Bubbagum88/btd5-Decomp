// Ninja Kiwi's services, only the clock. src/screen/ has the whole class.
#pragma once

class CNinjaKiwi {
public:
  CNinjaKiwi();                                    // 0x7f6700
  static CNinjaKiwi *Get() {
    if (!instance) instance = new CNinjaKiwi;
    return instance;
  }
  unsigned long GetLocalTime();                    // 0x7f6bbc, name is a guess
  bool HasTime();                                  // 0x7f6ce8
  unsigned long GetTime();                         // 0x7f6cf0
  static CNinjaKiwi *instance;                     // 0xbf9e20
  char pad0[0x90];
};
