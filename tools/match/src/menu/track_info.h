// A map in a list of maps. The struct is shared with the track selection, the names are ours.
#pragma once
#include <string>
#include <vector>
#include "../hud/matrix.h"

struct SSpriteInfo;
struct STrackInfo {
  STrackInfo(const std::string &thumb, const std::string &preview, const std::string &track, const std::string &button,
             const std::string &name, const Vec3 &colour, int pack, int index, int requirement, int rank);  // 0x6da86c
  STrackInfo(const STrackInfo &o);                 // 0x4ed994
  ~STrackInfo();                                   // 0x4ee6dc
  std::string thumb, preview, track;
  std::string button;                              // +0x48, of an event's own entry
  std::string name;                                // +0x60
  std::string packName;                            // +0x78
  SSpriteInfo *icon;                               // +0x90
  Vec3 colour;                                     // +0x98
  int pack, index;                                 // +0xa4
  int requirement;                                 // +0xac, medals or rank that unlock it
  bool isLocked;                                   // +0xb0, can stay hidden until then; name is a guess
  std::vector<std::string> towers;                 // +0xb8, that have to be unlocked
  int rank;                                        // +0xd0
};
