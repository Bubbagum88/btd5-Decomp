// What CGenericConfirmationScreen is opened with. The struct name is in the binary, member names are ours.
#pragma once
#include <string>
#include "../hud/base_screen.h"

class IButtonDelegate;
struct SGenericConfirmationScreenData : public IScreenData {
  SGenericConfirmationScreenData(IButtonDelegate *d, std::string title, std::string text, std::string yes, std::string no);
  virtual ~SGenericConfirmationScreenData();       // 0x5cc0dc
  IButtonDelegate *delegate;
  std::string text, title;                         // +0x10
  std::string yes, no;                             // +0x40, what the two buttons say
  std::string subtitle;                            // +0x70, a second line over the text, may be empty
  std::string noButton, yesButton;                 // +0x88, the names the delegate sees
};
