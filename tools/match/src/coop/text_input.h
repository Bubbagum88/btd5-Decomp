// Typing text. IKeyboard, IKeyboardListener, ITextInputScreenDelegate, STextInputScreenData, CTextInputScreen and
// CDroidKeyboard are in the binary, the other names are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "../hud/base_screen.h"

class IKeyboardListener {
public:
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys) = 0;  // keys: which are down
  virtual void OnBackspace() = 0;
  virtual void OnPaste(const char *text) = 0;
};
class IKeyboard {
public:
  virtual ~IKeyboard();
  virtual void Open();                             // slot 2, names are guesses
  virtual void Close();                            // slot 3
  virtual void vf4();
  virtual void AddListener(IKeyboardListener *listener);  // slot 5
  virtual bool CanOpen();                          // slot 6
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
class CTextInputScreen : public CBaseScreen {
public:
  CTextInputScreen();                              // 0x6cf6f4
  char pad158[0x2f0 - 0x158];
};

// As much of a text as fits.
struct SFittingText {
  std::string text;
  bool isCut;
};
SFittingText FitText(std::string text, class CTextObject *object, float width, int maxLength);  // 0x7cf2b0
bool IsBlank(const std::string &s);                // 0x83c634, names are guesses
std::string Trim(const std::string &s);            // 0x83c760
