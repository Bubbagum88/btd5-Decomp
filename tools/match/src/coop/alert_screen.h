// A pop-up that tells something. SAlertScreenData is in the binary, member names are ours.
#pragma once
#include <string>
#include "../hud/base_screen.h"

class IButtonDelegate;
struct SAlertScreenData : public IScreenData {
  SAlertScreenData() : delegate(0), unknown40(0), unknown48(0) {}
  virtual ~SAlertScreenData() {}                   // 0x609a50
  IButtonDelegate *delegate;
  std::string text, title;                         // +0x10
  void *unknown40, *unknown48;
  std::string unknown50;
};
