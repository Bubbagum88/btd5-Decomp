// Counts how the connections ended. All names are ours.
#pragma once
#include <map>

class CConnectionStats {
public:
  // Why a connection was closed. 5 and 8 are not used in the binary.
  enum eReason { kClosed = 0, kConnectFailed = 1, kNoListener = 2, kNoDelegate = 3, kReadError = 4, kReason6 = 6, kNoAnswer = 7, kReason9 = 9 };

  CConnectionStats();                               // 0x77bf70
  ~CConnectionStats();                              // 0x77bf84
  void Add(eReason reason);                         // 0x77bf8c

private:
  void UpdateTotal();                               // 0x77c070
  int GetCount(eReason reason) {
    std::map<eReason, int>::iterator it = counts.find(reason);
    if (it == counts.end()) return 0;
    return it->second;
  }

  std::map<eReason, int> counts;                    // +0x0
  int total;                                        // +0x18, not set by the constructor
};
