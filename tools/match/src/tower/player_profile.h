// The player's profile: only what the tower code needs.
#pragma once

class CPlayerProfile {
public:
  const float &GetTowerXP(const unsigned long &type);          // 0x475828
  void AddTowerXP(unsigned long type, float xp);               // 0x478110
  void UnlockTower(unsigned long type, unsigned long pro);     // 0x47da34
};
