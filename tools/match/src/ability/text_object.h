// A line of text on the screen.
#pragma once
#include <boost/shared_ptr.hpp>
#include "status_effect.h"

class CFont;
class CFontManager {
public:
  boost::shared_ptr<CFont> Get(const std::string &name);  // 0xbb3728
};
class CTextObject : public CBasePositionableObject {
public:
  CTextObject(const boost::shared_ptr<CFont> &font, const std::string &text);  // 0xc7ec74
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);
  virtual ~CTextObject();
#define V(n) virtual void text##n();
  V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
  virtual void SetAlpha(float alpha);
  virtual void SetColour(const CRGBA &c, int unknown);
  V(58)
  virtual void SetWordColour(const CRGBA &c, const std::string &word);
  V(60) V(61)
  virtual void SetText(const std::string &s);
  virtual void Layout();                           // measures it
#undef V
  void SetWrap(float width, bool wraps);           // 0x844c88

  char padc8[0x30];
  std::string text;                   // +0xf8
  char pad110[0x10];
  CRGBA colour;                     // +0x120
  char pad128[0x80];
};
