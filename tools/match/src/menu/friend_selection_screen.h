// Which friends to challenge, with a score or an achievement. The class names are in the binary, member names are ours.
#pragma once
#include "../hud/base_screen.h"
#include "social.h"

struct SFriendSelectionScreenData : public IScreenData {
  SFriendSelectionScreenData(const std::vector<std::string> &f, const SScore &s) : friends(f), score(s), keepsPictures(false) {}
  SFriendSelectionScreenData(std::vector<std::string> f, SScore s, bool) : friends(f), score(s) {}  // 0x66d944
  SFriendSelectionScreenData(std::vector<std::string> f, SAchievementProgress a, bool) : friends(f), achievement(a) {}  // 0x673924
  std::vector<std::string> friends;                // their ids
  SScore score;                                    // +0x20
  SAchievementProgress achievement;                // +0x78
  bool keepsPictures;                              // +0x98
};
struct SChallengeSelectionScreenData : public IScreenData {
  SChallengeSelectionScreenData(bool u) : unknown8(u) {}
  bool unknown8;
};
