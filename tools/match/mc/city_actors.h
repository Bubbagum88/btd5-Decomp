// The Monkeys that walk around the city. ActorObject and MonkeySpawner are the binary's names, the members are ours.
#pragma once
#include "buildings.h"

// One Monkey or vehicle on the map. It starts like a BuildingObject, and the cells of the map hold both kinds.
struct ActorObject {
  CVec2 offset;                                        // pixels on the map
  char pad8[8];
  boost::shared_ptr<class CCompoundSprite> sprite;     // +0x10
  unsigned short flags;                                // +0x20
  unsigned char type;                                  // +0x22
  CBuildingData *building;                             // +0x28, where it came from
  CVec2 unknown30;
  char pad38[4];
  float speed;                                         // +0x3c
  float duration;                                      // +0x40
  float pause;                                         // +0x44
  float unknown48;
  float time;                                          // +0x4c
  float unknown50;
  int kind;                                            // +0x54
  bool unknown58, unknown59, unknown5a, unknown5b, unknown5c;
  bool isMonkey;                                       // +0x5d, the plain walking Monkey
  bool unknown5e;
  CVec2 start;                                         // +0x60
  void Stop();
};

// Sends an actor out of a building again and again.
struct MonkeySpawner {
  float unknown0, interval;
  CBuildingData *building;                             // +0x8
  boost::weak_ptr<ActorObject> actor;                  // +0x10
  int fromX, fromY, toX, toY;                          // +0x20
  int duration;                                        // +0x30
  float time;                                          // +0x34
  int limit;                                           // +0x38
  std::string actorName;                               // +0x40
  int kind;                                            // +0x58
  int unknown5c;
  bool hasBuilding;                                    // +0x60
  bool unknown61;
  bool startNow;                                       // +0x62
  ActorObject *GetActor() const { return actor.lock().get(); }
  void Stop() { if (boost::shared_ptr<ActorObject> a = actor.lock()) a->Stop(); }
};
