// CTextInputScreen: the box that a text is typed in, with the keyboard of the device. The class name is in the binary.
// Init (0x6cf9bc) isn't written. Append (0x6d0b10) differs in 4 words: the order of the two tests of "letters or digits".
// MATCH 0x6cea04 _GLOBAL__sub_I_TextInputScreen.cpp
// MATCH 0x6cf6f4 _ZN16CTextInputScreenC2Ev
// MATCH 0x6cf870 _ZN16CTextInputScreenD2Ev
// MATCH 0x6cf980 _ZThn352_N16CTextInputScreenD1Ev
// MATCH 0x6cf988 _ZN16CTextInputScreenD0Ev
// MATCH 0x6cf9a0 _ZThn352_N16CTextInputScreenD0Ev
// MATCH 0x6cef50 _Z10FilterTextNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEN5boost10shared_ptrI5CFontEENS_6vectorIjNS3_IjEEEE
// NEAR  0x6d0b10 _ZN16CTextInputScreen6AppendERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x6d0f38 _ZN16CTextInputScreen11UpdateCaretEv
// MATCH 0x6d1374 _ZN16CTextInputScreen5EraseEi
// MATCH 0x6d1a0c _ZN16CTextInputScreen6MoveUpEf
// MATCH 0x6d1ab8 _ZN16CTextInputScreen5OnKeyERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_3mapIjbNS0_4lessIjEENS4_INS0_4pairIKjbEEEEEE
// MATCH 0x6d1118 _ZN16CTextInputScreen6UpdateERKf
// MATCH 0x6d101c _ZN16CTextInputScreen6UninitEv
// MATCH 0x6d1050 _ZN16CTextInputScreen4DrawEv
// MATCH 0x6d1084 _ZN16CTextInputScreen11UpdateInputERKf
// MATCH 0x6d1764 _ZN16CTextInputScreen6OnBackEv
// MATCH 0x6d1794 _ZN16CTextInputScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d1a04 _ZThn352_N16CTextInputScreen8OnButtonEP11CBaseButtonRK12SButtonEvent
// MATCH 0x6d2108 _ZN16CTextInputScreen11OnBackspaceEv
// MATCH 0x6d2118 _ZThn344_N16CTextInputScreen11OnBackspaceEv
// MATCH 0x6d2128 _ZN16CTextInputScreen7OnPasteEPKc
// MATCH 0x6d2344 _ZThn344_N16CTextInputScreen7OnPasteEPKc
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "../constants/easing_names.h"
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <algorithm>
#include <iterator>
#include <utf8.h>
#include "../coop/text_input.h"
#include "../hud/font.h"
#include "../hud/input.h"
#include "../hud/screen.h"
#include "../hud/positionable.h"
#include "../hud/sprite_button.h"
#include "../hud/text_object.h"
#include "../transition/transitions.h"

std::string ToUpper(const std::string &text);    // 0x83c760
std::string ToLower(const std::string &text);    // 0x83c6a8

// The keyboard drawn by the game; slots as in src/proj/keyboard.h.
struct SKeyboardRect {
  float x, y, width, height;
};
class CBaseKeyboard : public IKeyboard {
public:
  virtual void vf7(); virtual void vf8(); virtual void vf9();
  virtual bool IsClosed();
  virtual SKeyboardRect GetRect();
};
inline bool IsLetter(char c) { return (c & ~0x20) >= 'A' && (c & ~0x20) <= 'Z'; }
inline bool IsDigit(char c) { return c >= '0' && c <= '9'; }
static bool IsNeither(char c) { return !IsLetter(c) && !IsDigit(c); }
static bool IsDown(const std::map<unsigned, bool> &keys, unsigned key) {
  std::map<unsigned, bool>::const_iterator i = keys.find(key);
  return i != keys.end() && i->second;
}
extern __attribute__((visibility("hidden"))) float lastScroll;  // 0xb6a590

// The parts of the box and the caret that move, seen through the interface that moves them; names are ours.
struct IMoved {
  virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
  virtual void MoveToY(float y);                   // slot 5
};

// What of a text the font can draw, and is not excluded.
std::string FilterText(std::string text, boost::shared_ptr<CFont> font, std::vector<unsigned> excluded) {  // name is a guess
  std::string out;
  try {
    for (std::string::const_iterator i = text.cbegin(); i != text.cend(); utf8::advance(i, 1, text.cend())) {
      unsigned c = utf8::peek_next(i, text.cend());
      bool isExcluded = std::find(excluded.begin(), excluded.end(), c) != excluded.end();
      if (font->HasLetter(c) && !isExcluded) utf8::append(c, std::back_inserter(out));
    }
  } catch (...) {
  }
  return out;
}

CTextInputScreen::CTextInputScreen()
    : CBaseScreen("TextInputScreen"), sendButton(0), unknown1e8(0), closeButton(0), unknown1f8(0), hintText(0), text(0),
      pasteButton(0), box(0), background(0), unknown230(0), keyboard(0), scroll(-1), shake(-1), scrolled(0),
      scrollTarget(lastScroll), unknown250(90), unknown254(9), accept("Accept"), hint("Enter text..."), boxHeight(0),
      delegate(0), unknown2b0(0), fitWidth(-1), maxLength(-1), minLength(-1), wantsShake(false), caseMode(0), charFilter(0),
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

void CTextInputScreen::Append(const std::string &s) {
  typed = s;
  if (typed.empty() || IsBlank(typed)) {
    typed = "";
    text->SetText(hint);
    if (sendButton) sendButton->SetDisabled(true);
  } else {
    switch (caseMode) {
    case 2: typed = ToLower(typed); break;
    case 1: typed = ToUpper(typed); break;
    }
    switch (charFilter) {
    case 1:
      typed.erase(std::remove_if(typed.begin(), typed.end(), [](char c) { return !IsLetter(c); }), typed.end());
      break;
    case 2:
      typed.erase(std::remove_if(typed.begin(), typed.end(), [](char c) { return !IsDigit(c); }), typed.end());
      break;
    case 3:
      typed.erase(std::remove_if(typed.begin(), typed.end(), IsNeither),
                  typed.end());
      break;
    }
    if (fitWidth > -1 || maxLength >= 0) {
      SFittingText fit = FitText(typed, text, fitWidth, maxLength);
      typed = fit.text;
      wantsShake = fit.isCut;
    }
    text->SetText(typed);
    if (sendButton) sendButton->SetDisabled(false);
  }
  if (delegate) delegate->OnTextChanged(typed);
}

void CTextInputScreen::UpdateCaret() {
  if (!keyboard) return;
  if (CBaseKeyboard *drawn = dynamic_cast<CBaseKeyboard *>(keyboard)) {
    if (drawn->IsClosed()) {
      if (keyboard) keyboard->Close();
      Close(this);
    } else {
      float height = drawn->GetRect().height;
      if (height > 0 && height != scrollTarget) MoveUp(height);
    }
  } else if (keyboard->CanOpen() && scrollTarget != 0) {
    MoveUp(0);
  }
}

void CTextInputScreen::Erase(int count) {
  std::string s = typed, kept;
  long left = utf8::distance(s.cbegin(), s.cend()) - count;
  std::string::const_iterator i = s.cbegin();
  for (long n = 0; n < left; ++n) {
    if (i == s.cend()) break;
    utf8::append(utf8::peek_next(i, s.cend()), std::back_inserter(kept));
    utf8::advance(i, 1, s.cend());
  }
  if (count > 0) Append(kept);
}

void CTextInputScreen::MoveUp(float height) {
  if (CScreen::Instance()->height < height) CScreen::Instance();
  else scrollTarget = height;
  if (transitions->Exists(scroll, false)) {
    transitions->Set(scroll, scrolled, scrollTarget, 0.25f, (TRANSITION_TYPE)1, 0, true);
    transitions->Restart(scroll);
    transitions->Resume(scroll);
  }
  lastScroll = scrollTarget;
}

void CTextInputScreen::OnKey(const std::string &key, const std::map<unsigned, bool> &keys) {
  bool control = IsDown(keys, 260);
  bool command = IsDown(keys, 259);
  bool caps = IsDown(keys, 256);
  bool shift = IsDown(keys, 257);
  if (control || command) {
    if (key == "v" || key == "V" || key == "^V") {
      if (CanCopyText()) {
        std::string pasted = GetTextToPaste();
        PasteString(pasted);
      }
    }
    return;
  }
  if (key == "\n") {
    if (text->text != hint) {
      if (typed.size() < minLength) {
        wantsShake = true;
        return;
      }
      if (keyboard) keyboard->Close();
      if (delegate) delegate->OnTextEntered(typed);
    } else {
      if (keyboard) keyboard->Close();
    }
    Close(this);
    return;
  }
  std::string added = key;
  if (caseMode == 0) {
    if ((shift + caps) & 1) added = ToUpper(key);
    else if (shift && caps) added = ToLower(key);
  }
  std::string filtered = FilterText(typed + added, text->font, allowed);
  Append(filtered);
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
  const std::string &filtered = FilterText(pasted, text->font, allowed);
  Append(filtered);
}
