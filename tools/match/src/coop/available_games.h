// What the screens to join a co-op game hand to each other. The struct names, ICoopEnterCodeScreenDelegate and
// InviteCodeSetEvent are in the binary, member names are ours.
#pragma once
#include <string>
#include <vector>
#include "../hud/base_screen.h"
#include "../hud/events.h"
#include "matchmaking.h"

struct SCoopAvailableGameScreenData : public IScreenData {
  std::vector<SPrivateGameReqData> games;
};

class ICoopEnterCodeScreenDelegate {
public:
  virtual void OnCodeChanged(const std::string &code) = 0;
  virtual void OnCodeEntered(const std::string &code) = 0;
};
struct SCoopEnterCodeScreenData : public IScreenData {
  ICoopEnterCodeScreenDelegate *delegate;
};

// Nothing reads it, the screens only count as listeners.
class InviteCodeSetEvent : public IEvent {};
