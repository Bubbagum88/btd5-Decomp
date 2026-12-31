// What the pop-ups that ask something get. The class names are in the binary, member names are ours.
#pragma once
#include <string>
#include "../hud/base_screen.h"

class IButtonDelegate;
struct SGenericConfirmationScreenData : public IScreenData {
  SGenericConfirmationScreenData() : delegate(0), noButton("GenericConfirmNo"), yesButton("GenericConfirmYes") {}
  // ~SGenericConfirmationScreenData 0x5cc0dc
  IButtonDelegate *delegate;
  std::string text, title, yes, no, subtitle, noButton, yesButton;
};
