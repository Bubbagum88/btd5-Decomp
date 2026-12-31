// The events that the running game belongs to. CGameData is in the binary's file names, member names are ours.
#pragma once
#include "../boss/boss_manager.h"

struct SCrucibleInfo {
  SCrucibleInfo(std::string id) : track("the_crucible"), end(0), id(id), cycle(-1) {}
  std::string track;
  CGameRewardData rewards;                          // +0x18
  unsigned long end;                                // +0x60, of the cycle
  std::string id;                                   // +0x68
  int cycle;                                        // +0x80
};
struct SMixNMatchInfo {
  SMixNMatchInfo(std::string id) : track("monkey_lane"), halloween(false), christmas(false), end(0), id(id), cycle(-1) {}
  std::string track;
  bool halloween, christmas;
  CGameRewardData rewards;                          // +0x20
  unsigned long end;                                // +0x68, of the cycle
  std::string id;                                   // +0x70
  int cycle;                                        // +0x88
};
class CGameData {
public:
  const SCrucibleInfo *GetCrucible() const;         // 0x471ac8
  std::string GetCrucibleId() const;                // 0x471ad0
  long GetCrucibleCycle() const;                    // 0x471ae0
  const SMixNMatchInfo *GetMixNMatch() const;       // 0x471b6c
  std::string GetMixNMatchId() const;               // 0x471b74
  long GetMixNMatchCycle() const;                   // 0x471b84
};
