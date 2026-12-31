// The city's tiles, buildings and collection timers as they are kept in a binary file. CProfile_CityState,
// CAttackData and BinaryDeserialise are in the binary, the other names are ours.
#pragma once
#include <vector>
#include <boost/unordered_map.hpp>
#include "file_system.h"
#include "buildings.h"
#include "mvm_tile.h"

struct MonkeyCityWorld;

struct SavedBuilding {
  unsigned number;
  unsigned short cell;                    // +0x4, x + y * width
  unsigned char turn, level;              // +0x6
  BuildingId id;                          // +0x8
};
struct SavedCollection { unsigned building; unsigned lastCollected; };
struct SavedTimer { unsigned building; unsigned start, end; };
struct SavedResearch {
  unsigned building, start, end;
  unsigned char path, tier;               // +0xc
};

class CProfile_CityState {
public:
  void Fill(const MonkeyCityWorld &city);       // 0x7ec724
  std::vector<int> tiles;                 // ids of the captured tiles
  std::vector<SavedBuilding> buildings;   // +0x18
  std::vector<SavedCollection> collections;  // +0x30
  std::vector<SavedTimer> constructions;  // +0x48
  std::vector<SavedTimer> improvements;   // +0x60
  std::vector<SavedTimer> repairs;        // +0x78
  std::vector<SavedTimer> upgrades;       // +0x90
  std::vector<SavedResearch> research;    // +0xa8
  unsigned timerStart, timerEnd, timer2Start, timer2End;   // +0xc0
  boost::unordered_map<unsigned, CAttackData> attacks;  // +0xd0
};

namespace city_state {
void ReportError(const char *type);                               // 0x7ece94
void BinaryDeserialise(IFile *file, CProfile_CityState &state);   // 0x7eb40c
void BinarySerialise(IFile *file, const CProfile_CityState &state);  // 0x7ec0c8
}
