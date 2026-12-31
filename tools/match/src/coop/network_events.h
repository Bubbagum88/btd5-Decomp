// The events of a co-op game that its menus send. Class names are in the binary, member names are ours. src/net/ has them all.
#pragma once
#include <iosfwd>
#include <string>
#include <vector>

class JSON_PropertyReader;
class CLegacyNetworkQueue;
struct SNetworkEventData {
  SNetworkEventData(int t = 0) : type(t) {}
  virtual ~SNetworkEventData() {}
  virtual void Read(std::istream &in);
  virtual void ReadFromJSON(JSON_PropertyReader &reader);
  virtual void Write(std::ostream &out) const;
  int type;                                        // +0x8
};
void SendNetworkEvent(const SNetworkEventData &event, CLegacyNetworkQueue *const queue);  // 0x3b2e48
void SetNetworkEventsEnabled(bool on);             // 0x3b2e3c

struct SSendingPlayerInfo : SNetworkEventData {
  SSendingPlayerInfo() : SNetworkEventData(1) {}
  virtual void Read(std::istream &in);
  virtual void Write(std::ostream &out) const;
  std::string name, track;                         // +0x10
  int difficulty;                                  // +0x40
  bool unknown44, unknown45;                       // unknowna2 and unknowna3 of the packet
  unsigned long allowedTowers;                     // +0x48, a bit for each, all if there is no limit
  int unknown50;
  unsigned gameTypes;                              // +0x54, what a quick match may be, difficulties from bit 0 and maps from bit 16
  unsigned long unlockedTowers;                    // +0x58
  bool unknown60;
  std::vector<std::string> specialties;            // +0x68
  std::vector<unsigned> specialtyLevels;           // +0x80
  std::vector<std::string> premiumUpgrades;        // +0x98
  std::vector<std::string> labs;                   // +0xb0
  std::vector<unsigned> labValues;                 // +0xc8
  unsigned long unknowne0;
  std::string preferredMonkey;                     // +0xe8
  int preferredMonkeyCycle;                        // +0x100, -1 = none
  std::string monkeyTeam;                          // +0x108
  int monkeyTeamCycle;                             // +0x120
};
struct SAllyFreeplayDecision : SNetworkEventData {
  SAllyFreeplayDecision(int d) : SNetworkEventData(40), decision(d) {}
  virtual void Read(std::istream &in);
  virtual void Write(std::ostream &out) const;
  int decision;                                    // +0xc, EFreeplayDecision
};
