// The on-screen keyboard. IKeyboard, IKeyboardListener and CBaseKeyboard are in the binary, the other names are ours.
#pragma once
#include <map>
#include <string>

class IKeyboardListener {
public:
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys) = 0;  // keys: which are down
  virtual void OnBackspace() = 0;
  virtual void OnPaste(const char *text) = 0;
};

class IKeyboard {
public:
  virtual ~IKeyboard() {}
  virtual void Open() = 0;
  virtual void Close() = 0;
  virtual bool IsOpen() = 0;
  virtual void AddListener(IKeyboardListener *listener) = 0;
  virtual bool CanOpen() = 0;
};

// Where the keyboard is on the screen.
struct SKeyboardRect {
  float x, y, width, height;
};

// Passes what is typed on to the one listener.
class CBaseKeyboard : public IKeyboard, public IKeyboardListener {
public:
  CBaseKeyboard();                                 // 0x75adc4
  virtual ~CBaseKeyboard();                        // 0x75adf0
  virtual bool IsOpen() { return open; }           // 0x75aeb0
  virtual void AddListener(IKeyboardListener *listener);  // 0x75ae18
  virtual bool CanOpen() { return false; }         // 0x75aeb8
  virtual void OnKey(const std::string &key, const std::map<unsigned, bool> &keys);  // 0x75ae20
  virtual void OnBackspace();                      // 0x75ae50
  virtual void OnPaste(const char *text);          // 0x75ae80
  virtual bool IsClosed() { return false; }        // 0x75aec0
  virtual SKeyboardRect GetRect() {                // 0x75aec8
    SKeyboardRect none = {0, 0, 0, 0};
    return none;
  }
  virtual void ApplyKeyboardCustomisation() = 0;

protected:
  IKeyboardListener *listener;                     // +0x10
  std::string text;                                // +0x18
  int unknown30;
  int inputType;                                   // +0x34
  int returnKeyType;
  int maxCharacters;                               // +0x3c, -1 = any number
  bool open;                                       // +0x40
};
