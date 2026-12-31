// Which friends to challenge, with a score or an achievement. The class names are in the binary, member names are ours.
#pragma once
#include "../hud/base_screen.h"
#include "social.h"

struct SFriendSelectionScreenData : public IScreenData {
  SFriendSelectionScreenData(const std::vector<std::string> &f, const SScore &s) : friends(f), score(s), keepsPictures(false) {}
  virtual ~SFriendSelectionScreenData() {}
  std::vector<std::string> friends;                // their ids
  SScore score;                                    // +0x20
  SAchievementProgress achievement;                // +0x78
  bool keepsPictures;                              // +0x98
};
