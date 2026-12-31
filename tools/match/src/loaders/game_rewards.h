// What a daily quest, a special mission or a chest gives. The class and the names with a comment "in the binary" are the
// original ones.
#pragma once
#include <boost/shared_ptr.hpp>
#include <map>
#include <string>
#include "json_reader.h"

typedef unsigned long uint64;

class CBasePositionableObject;
class CFont;
class CGameSystemPointers;
class CPlayerProfile;

class CRGBA {
public:
  CRGBA(const CRGBA &o);                                                         // 0x879b24
  ~CRGBA();                                                                      // 0x879b7c
  unsigned char r, g, b, a;
};

class CGameRewardData {
public:
  typedef std::map<unsigned long, unsigned> Towers;  // how many of each type
  CGameRewardData();                                                             // 0x4ac070
  // `doubled` is for rewards that count twice without RewardSettings::normalRewards. In the binary.
  static CGameRewardData ReadFromJSON(const json_spirit::mObject &object, CGameSystemPointers &systems, bool doubled);  // 0x4ac09c
  void Give(CPlayerProfile *profile, CGameSystemPointers &systems) const;        // 0x4aca20
  static const uint64 GetProAgentIfUnlocked(uint64 agent, CGameSystemPointers &systems);  // 0x4acc40, in the binary
  std::string GetText(CGameSystemPointers &systems, bool byName) const;          // 0x4acde4
  int GetAgentCount() const;                                                     // 0x4ae3e8
  int GetTowerCount() const;                                                     // 0x4ae464
  void Add(const CGameRewardData &o);                                            // 0x4ae4e0
  CBasePositionableObject *CreateIcons(CGameSystemPointers &systems, const boost::shared_ptr<CFont> &font, float size);  // 0x4ae984
  // In the binary.
  CBasePositionableObject *CreateRewardIcon(CGameSystemPointers &systems, boost::shared_ptr<CFont> font, std::string icon,
                                            std::string text, std::string prefix, CRGBA colour, float size);  // 0x4b0128

  unsigned monkeyMoney;
  unsigned tokens;                     // +0x4
  unsigned multiplier;                 // +0x8, of monkey money, for so many hours
  unsigned multiplierHours;            // +0xc
  int specialItem;                     // +0x10, -1 = none
  Towers agents;                       // +0x18
  Towers towers;                       // +0x30
};
