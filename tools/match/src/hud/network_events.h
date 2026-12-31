// What the two players of a battle tell each other. SNetworkEventData and the structs are in the binary, member names are ours.
#pragma once
#include <vector>
#include "vec2.h"

class CConnection;
struct SNetworkEventData {
  SNetworkEventData(int k) : kind(k) {}
  virtual ~SNetworkEventData() {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4() = 0;
  int kind;                                        // +0x8
};
void Send(SNetworkEventData *data, CConnection *connection);  // 0x3b2e48

struct SOpponentRedeploy : public SNetworkEventData {
  SOpponentRedeploy() : SNetworkEventData(0x21) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int aircraftId;                                  // +0xc
  int towerId;                                     // +0x10
  Vec2 offset;                                     // +0x14, from the heli pad
};
struct SOpponentBuiltATower : public SNetworkEventData {
  SOpponentBuiltATower() : SNetworkEventData(0x12) {}
  virtual ~SOpponentBuiltATower() {}
  virtual void vf4();
  int towerId;                                     // +0xc
  unsigned long type;                              // +0x10
  Vec2 offset;                                     // +0x18, from the middle of the map
  int seed;                                        // +0x20
  double until;                                    // +0x28, below 0 = is ready now
  std::vector<unsigned> made;                      // +0x30, ids of what the tower made
};
struct SOpponentUsedAbility : public SNetworkEventData {
  SOpponentUsedAbility() : SNetworkEventData(0x1d) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int towerId;                                     // +0xc
  int slot;                                        // +0x10, of its weapons
  bool isAircraft;                                 // +0x14
};
struct SOpponentCollectedCollectable : public SNetworkEventData {
  SOpponentCollectedCollectable() : SNetworkEventData(0x23) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int towerId;                                     // +0xc, that made it
  Vec2 offset;                                     // +0x10, from the tower
  bool isAircraft;                                 // +0x18
};
struct SOpponentSoldATower : public SNetworkEventData {
  SOpponentSoldATower() : SNetworkEventData(0x14) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int towerId;                                     // +0xc
};
struct SOpponentTowerTargetModeChanged : public SNetworkEventData {
  SOpponentTowerTargetModeChanged() : SNetworkEventData(0x1b) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int towerId;                                     // +0xc
  int mode;                                        // +0x10
};
struct SOpponentFlightPathChanged : public SNetworkEventData {
  SOpponentFlightPathChanged() : SNetworkEventData(0x1c) {}
  virtual void Write(void *out);
  virtual void Read(void *in);
  virtual void vf4();
  int aircraftId;                                  // +0xc
  int path;                                        // +0x10, or its mode
};
