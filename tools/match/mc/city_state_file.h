// The city's tiles, buildings and collection timers as they are kept in a binary file. CProfile_CityState,
// CAttackData and BinaryDeserialise are in the binary, the other names are ours.
#pragma once
#include <vector>
#include <boost/unordered_map.hpp>
#include "file_system.h"
#include "mvm_tile.h"

class CityState;

struct SavedTile { unsigned word; };
struct SavedBuilding {
  int id;
  short position;
  unsigned char direction, flags7;
  int time;                               // +0x8
};
struct SavedJob {
  int id;
  short a;
  unsigned char b, c;
};
struct SavedTimer {
  int id;
  short a;
  unsigned char b, c;
  int d;                                  // +0x8
};
struct SavedAircraftTimer : SavedTimer {
  unsigned char low, high;                // +0xc
};

class CProfile_CityState {
public:
  void Fill(const CityState &city);       // 0x7ec724
  std::vector<SavedTile> tiles;
  std::vector<SavedBuilding> buildings;   // +0x18
  std::vector<SavedJob> jobs;             // +0x30
  std::vector<SavedTimer> timers[4];      // +0x48
  std::vector<SavedAircraftTimer> aircraft;  // +0xa8
  int times[4];                           // +0xc0
  boost::unordered_map<unsigned, CAttackData> attacks;  // +0xd0
};

namespace city_state {
void ReportError(const char *type);                               // 0x7ece94
void BinaryDeserialise(CFile *file, CProfile_CityState &state);   // 0x7eb40c
void BinarySerialise(CFile *file, const CProfile_CityState &state);  // 0x7ec0c8
}
