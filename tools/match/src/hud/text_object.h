// A line of text on the screen. CTextObject is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <string>
#include "colour.h"
#include "positionable.h"

class CFont;
class CFontManager {
public:
  const boost::shared_ptr<CFont> GetFont(const std::string &name) const;  // 0x79daa8
};

struct SLanguage;
struct SText {
  unsigned short id;                               // its number in the language file
  std::string key;                                 // +0x8
};
class CLoc {
public:
  SText *Find(const std::string &key, const SLanguage *language) const;  // 0x7d532c, or 0
  SText *Find(unsigned short id, const SLanguage *language) const;       // 0x7d5a1c
  std::string GetText(const std::string &key, const SLanguage *language) const;  // 0x7d56e8
  std::string GetText(unsigned id, const SLanguage *language);  // 0x7d5b10, 0 = the one chosen
};

class CTextObject : public CBasePositionableObject {
public:
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);
  virtual ~CTextObject();
#define V(n) virtual void text##n();
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
  virtual void SetAlpha(float alpha);              // 0x841524
  virtual void SetColour(const CColour &c, int unknown);  // 0x841584
  V(58) V(59) V(60) V(61)
  virtual void SetText(const std::string &s);      // 0x844bcc
  virtual void Build();                            // 0x844e20, puts the letters in their places
  void SetWrapWidth(float width, bool on);         // 0x844c88
  void FitWidth(float width, float smallest);      // 0x844d14, makes it smaller, then wraps it
#undef V

  char padc8[0x30];
  std::string text;                                // +0xf8
  char pad110[0x10];
  CColour colour;                                  // +0x120
  char pad128[0x80];
};
