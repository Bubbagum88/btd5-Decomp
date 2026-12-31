// The maps the menus offer (Game/Managers/TrackList.cpp), from tracklist.json and coop_tracklist.json.
#pragma once
#include <string>

class CFileSystem;
#include <utility>
#include <vector>
#include "json_wrapper.h"

#include "colour.h"

struct STrack {
  STrack() : difficulty(-1), id(""), name(""), unlockRequirement(0), rankRequirement(0), hasWater(false), isNew(false), unknown42(false) {}
  int difficulty;                                // +0x0
  std::string id;                                // +0x8
  std::string name;                              // +0x20, its text
  int unlockRequirement;                         // +0x38
  int rankRequirement;                           // +0x3c
  bool hasWater, isNew;                          // +0x40
  bool unknown42;                                // +0x42, optional
  std::vector<std::string> unknown48;            // +0x48, optional
};

class CTrackList {
public:
  CTrackList();                                  // 0x44424c
  bool Has(const std::string &id);               // 0x444260
  std::vector<STrack> GetTracks();               // 0x444660
  void Load(CFileSystem *files, const std::string &name);  // 0x4447e4
  const std::vector<CColour> &GetDifficultyColours() const { return difficultyColours; }
  float GetWidth() const { return width; }
  float GetHeight() const { return height; }

private:
  std::vector<STrack> ReadFile(std::string name, CFileSystem *files);  // 0x444b14
  std::pair<bool, STrack> ParseTrackFromListJson(const json_spirit::mArray json);  // 0x445420

  std::vector<std::pair<std::string, STrack> > tracks;  // +0x0
  float width, height;                           // +0x18
  std::vector<CColour> difficultyColours;        // +0x20
  std::vector<std::string> difficultyDescriptions;  // +0x38
};

// Goes to the log and gives back `ok`.
bool Check(bool ok, const char *text, const char *file, const char *function, int line);  // 0x752920
#define CHECK(x, text) ((x) || Check((x), text, __FILE__, __PRETTY_FUNCTION__, __LINE__))
