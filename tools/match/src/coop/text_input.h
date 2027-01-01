// Typing text. IKeyboard, IKeyboardListener, ITextInputScreenDelegate, STextInputScreenData, CTextInputScreen and
// CDroidKeyboard are in the binary, the other names are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "../hud/base_screen.h"
#include "../hud/button.h"

class IKeyboardListener {
public:
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys) = 0;  // keys: which are down
  virtual void OnBackspace() = 0;
  virtual void OnPaste(const char *text) = 0;
};
class IKeyboard {
public:
  virtual ~IKeyboard() {}
  virtual void Open() = 0;                         // slot 2, names are guesses
  virtual void Close() = 0;                        // slot 3
  virtual void vf4() = 0;
  virtual void AddListener(IKeyboardListener *listener) = 0;  // slot 5
  virtual bool CanOpen() = 0;                      // slot 6
};
IKeyboard *GetKeyboard(CInput *input);             // 0x785250

bool CanCopyText();                                // 0x77c8a0, true on Android
bool HasTextToPaste();                             // 0x77c820
std::string GetTextToPaste();                      // 0x77c8a8

class ITextInputScreenDelegate {
public:
  virtual void OnTextChanged(const std::string &text) = 0;
  virtual void OnTextEntered(const std::string &text) = 0;
};
struct STextInputScreenData : public IScreenData {
  STextInputScreenData(std::string t = "", std::string h = "Enter message...", std::string b = "Send")
      : delegate(0), scale(1), width(-1), maxLength(-1), minLength(-1), unknown20(7), button(b), hint(h), text(t), unknown88(0),
        unknown8c(0) {}
  virtual ~STextInputScreenData() {}               // 0x61fb38
  ITextInputScreenDelegate *delegate;
  float scale, width;                              // +0x10
  int maxLength, minLength;                        // +0x18, -1 = no limit
  int unknown20;
  std::string button, hint, text;                  // +0x28
  std::vector<unsigned> unknown70;
  int unknown88, unknown8c;
};
// The box that a text is typed in (src/menu/TextInputScreen.cpp). Member names are ours.
class CTextInputScreen : public CBaseScreen, public IKeyboardListener, public IButtonDelegate {
public:
  CTextInputScreen();                              // 0x6cf6f4
  virtual ~CTextInputScreen();                     // 0x6cf870
  virtual void Init(IScreenData *data);            // 0x6cf9bc
  virtual void Uninit();                           // 0x6d101c
  virtual void OnBack();                           // 0x6d1764
  virtual void Update(const float &dt);            // 0x6d1118
  virtual void UpdateInput(const float &dt);       // 0x6d1084
  virtual void Draw();                             // 0x6d1050
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys);  // 0x6d1ab8
  virtual void OnBackspace();                      // 0x6d2108
  virtual void OnPaste(const char *pasted);        // 0x6d2128
  virtual void OnButton(CBaseButton *button, const SButtonEvent &event);  // 0x6d1794

  void PasteString(std::string s) { OnPaste(s.c_str()); }  // name is a guess
  void UpdateCaret();                              // 0x6d0f38, name is a guess; follows the keyboard
  void MoveUp(float height);                       // 0x6d1a0c, name is a guess
  void Erase(int count);                           // 0x6d1374, name is a guess
  void Append(const std::string &s);               // 0x6d0b10, name is a guess

  class CBasePositionableObject *back, *front;     // +0x1d0, front is what moves up with the keyboard
  class CSpriteButton *sendButton, *unknown1e8, *closeButton, *unknown1f8;  // +0x1e0
  class CTextObject *hintText, *text;              // +0x200, names are guesses
  class CSpriteButton *pasteButton;                // +0x210
  class CBaseButton *box;                          // +0x218
  void *caret;                                     // +0x220
  class CBaseButton *background;                   // +0x228
  class CSpriteButton *unknown230;
  IKeyboard *keyboard;                             // +0x238
  int scroll, shake;                               // +0x240, transitions, -1 = none
  float scrolled, scrollTarget;                    // +0x248
  float unknown250;
  int unknown254;
  std::string accept, hint;                        // +0x258
  float boxHeight;                                 // +0x288, name is a guess
  std::string typed;                               // +0x290
  ITextInputScreenDelegate *delegate;              // +0x2a8
  float unknown2b0, fitWidth;                      // +0x2ac, fitWidth +0x2b4, -1 = no limit
  int maxLength, minLength;                        // +0x2b8
  bool wantsShake;                                 // +0x2c0
  std::vector<unsigned> allowed;                   // +0x2c8, name is a guess
  int caseMode, charFilter;                        // +0x2e0, 1 upper / 2 lower; 1 letters / 2 digits / 3 both
  int backspaces;                                  // +0x2e8, since the last update
};

// As much of a text as fits.
struct SFittingText {
  std::string text;
  bool isCut;
};
SFittingText FitText(std::string text, class CTextObject *object, float width, int maxLength);  // 0x7cf2b0
bool IsBlank(const std::string &s);                // 0x83c634, names are guesses
std::string Trim(const std::string &s);            // 0x83c760
