// CTextInputScreen: the box that a text is typed in, with the keyboard of the device. The class name is in the binary.
// Init (0x6cf9bc), the key handler (0x6d1ab8) and the helpers 0x6cef50, 0x6d0b10, 0x6d0f38 and 0x6d1374 aren't
// written. OnPaste (0x6d2128) keeps a register that it can only keep when the filter 0x6cef50 is in this file.
// MATCH 0x6cea04 _GLOBAL__sub_I_TextInputScreen.cpp
// MATCH 0x6cf6f4 _ZN16CTextInputScreenC2Ev
// MATCH 0x6cf870 _ZN16CTextInputScreenD2Ev
// MATCH 0x6cf980 _ZThn352_N16CTextInputScreenD1Ev
// MATCH 0x6cf988 _ZN16CTextInputScreenD0Ev
// MATCH 0x6cf9a0 _ZThn352_N16CTextInputScreenD0Ev
// MATCH 0x6d1118 _ZN16CTextInputScreen6UpdateERKf
// MATCH 0x6d101c _ZN16CTextInputScreen6UninitEv
// MATCH 0x6d1050 _ZN16CTextInputScreen4DrawEv
// MATCH 0x6d1084 _ZN16CTextInputScreen11UpdateInputERKf
// MATCH 0x6d1764 _ZN16CTextInputScreen6OnBackEv
// MATCH 0x6d1794 _ZN16CTextInputScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d1a04 _ZThn352_N16CTextInputScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d2108 _ZN16CTextInputScreen11OnBackspaceEv
// MATCH 0x6d2118 _ZThn344_N16CTextInputScreen11OnBackspaceEv
// NEAR  0x6d2128 _ZN16CTextInputScreen7OnPasteEPKc
// MATCH 0x6d2344 _ZThn344_N16CTextInputScreen7OnPasteEPKc
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include "../coop/text_input.h"
#include "../hud/input.h"
#include "../hud/positionable.h"
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "../transition/transitions.h"

class CFont;
std::string FilterText(std::string text, boost::shared_ptr<CFont> font, std::vector<unsigned> allowed);  // 0x6cef50, name is a guess
extern __attribute__((visibility("hidden"))) float lastScroll;  // 0xb6a590

// The parts of the box and the caret that move, seen through the interface that moves them; names are ours.
struct IMoved {
  virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
  virtual void MoveToY(float y);                   // slot 5
};

CTextInputScreen::CTextInputScreen()
    : CBaseScreen("TextInputScreen"), sendButton(0), unknown1e8(0), closeButton(0), unknown1f8(0), hintText(0), text(0),
      pasteButton(0), box(0), background(0), unknown230(0), keyboard(0), scroll(-1), shake(-1), scrolled(0),
      scrollTarget(lastScroll), unknown250(90), unknown254(9), accept("Accept"), hint("Enter text..."), boxHeight(0),
      delegate(0), unknown2b0(0), unknown2b4(-1), maxLength(-1), minLength(-1), wantsShake(false), unknown2e0(0),
      backspaces(0) {
  flags |= STOPS_INPUT;
}

CTextInputScreen::~CTextInputScreen() {
  if (keyboard) {
    keyboard->Close();
    if (keyboard) {
      delete keyboard;
      keyboard = 0;
    }
  }
}

void CTextInputScreen::Uninit() {
  CBaseScreen::Uninit();
  back->DeleteChildren();
  input->Reset();
  transitions->DeleteTransition(shake);
}

void CTextInputScreen::Draw() {
  back->Draw(true);
  front->Draw(true);
}

void CTextInputScreen::UpdateInput(const float &dt) {
  closeButton->UpdateTouches(dt);
  sendButton->UpdateTouches(dt);
  if (pasteButton) pasteButton->UpdateTouches(dt);
  if (unknown230) unknown230->UpdateTouches(dt);
  box->UpdateTouches(dt);
  background->UpdateTouches(dt);
}

void CTextInputScreen::Update(const float &dt) {
  CBaseScreen::Update(dt);
  back->UpdateAll(dt);
  front->UpdateAll(dt);
  UpdateCaret();
  Erase(backspaces);
  backspaces = 0;
  if (transitions->IsRunning(scroll)) {
    float y = transitions->GetValue(scroll);
    scrolled = y;
    front->SetY(-y);
    float under = y + hintText->size.y + 14;
    float half = boxHeight * -0.5f;
    reinterpret_cast<IMoved *>(reinterpret_cast<char *>(box) + 0x108)->MoveToY(under + half);
    reinterpret_cast<IMoved *>(caret)->MoveToY(y + hintText->size.y + 14);
  }
  if (wantsShake) {
    wantsShake = false;
    transitions->Restart(shake);
    transitions->Resume(shake);
  }
  if (transitions->IsRunning(shake)) {
    float v = transitions->GetValue(shake);
    text->SetColour(CColour(v * 20 + 235, 100, 100, 255), 0);
  } else {
    text->SetColour(CColour(255, 255, 255, 255), 0);
  }
}

void CTextInputScreen::OnBack() {
  CBaseScreen::OnBack();
  if (keyboard) keyboard->Close();
  Close(this);
}

void CTextInputScreen::OnButton(CBaseButton *button, const SButtonEvent &event) {
  if (CanCopyText() && button == pasteButton) {
    std::string pasted = GetTextToPaste();
    PasteString(pasted);
    input->Reset();
  } else if (button == sendButton) {
    if (typed.size() < minLength) {
      wantsShake = true;
    } else {
      if (keyboard) keyboard->Close();
      if (delegate) delegate->OnTextEntered(typed);
      Close(this);
    }
  } else if (button == closeButton) {
    if (keyboard) keyboard->Close();
    Close(this);
  } else if (button->name == "Input") {
    if (keyboard) keyboard->Open();
  } else if (button->name == "panelbg") {
    input->Reset();
  } else if (button == background) {
    if (keyboard) keyboard->Close();
    Close(this);
  }
}

void CTextInputScreen::OnBackspace() { backspaces++; }

void CTextInputScreen::OnPaste(const char *pasted) {
  std::string filtered = FilterText(pasted, text->font, allowed);
  Append(filtered);
}
