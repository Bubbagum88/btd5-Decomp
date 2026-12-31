// The battle in play, with the towers that the player can place for free. Names are ours.
#pragma once
class CBattleState {
public:
  void AddFreeTower(unsigned long tower);   // 0x45faa0
  char pad0[0x80];
  int mode;                    // +0x80, 1: every round is made up
  char pad84[0x6c];
  bool paused;                 // +0xf0
};
