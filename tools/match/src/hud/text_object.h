// A line of text on the screen. CTextObject is in the binary, member names are ours.
#pragma once
#include <map>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "colour.h"
#include "font.h"
#include "renderable.h"

struct SLanguage {
  std::string code;                                // "en", "ja"
};
struct SText {
  unsigned short id;                               // its number in the language file
  std::string key;                                 // +0x8
};
class CLoc {
public:
  SText *Find(const std::string &key, const SLanguage *language) const;  // 0x7d532c, or 0
  SText *Find(unsigned short id, const SLanguage *language) const;       // 0x7d5a1c
  std::string GetText(const std::string &key, const SLanguage *language);  // 0x7d56e8
  std::string GetText(unsigned id, const SLanguage *language);  // 0x7d5b10, 0 = the one chosen
  std::string FormatTime(time_t seconds);                              // 0x7d5ecc, its two biggest units
  const SLanguage *GetLanguage(std::string code, bool unknown);  // 0x7d3b1c, name is a guess
  bool LoadLanguage(const std::string &code, bool unknown);    // 0x7d2b70, these three are in the binary
  bool SetLanguage(const std::string &code, bool unknown);     // 0x7d39e0
  bool UnloadLanguage(const std::string &code, bool unknown);  // 0x7d5200
  std::map<std::string, std::string> GetLanguages() const;     // 0x7d5970, by code, name is a guess
  // The fonts of a language, of the chosen one for 0. Name is a guess.
  const std::vector<struct SLocalisedFontInfo> &GetFonts(const SLanguage *language);  // 0x7d5e2c
  char pad0[0x28];
  const SLanguage *language;                       // +0x28, the one chosen
};

// One line of it.
struct STextLine {
  Vec2 at;
  int width;                                       // +0x8
  std::string text;                                // +0x10
};
// The first corner of a letter.
struct SLetter {
  SLetter(TextureVertex *v, unsigned c) : vertices(v), character(c) {}
  TextureVertex *vertices;
  unsigned character;
};

class CTextObject : public CRenderableTextureObject {
public:
  CTextObject();                                   // 0x8408fc
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x840e28
  CTextObject(const boost::shared_ptr<CFont> &font, const std::string &text);                  // 0x84119c
  virtual ~CTextObject();
  virtual void Draw(bool withChildren);            // 0x844294
  virtual void SetAnchor(int place);               // 0x8414e8
  virtual void SetAnchorY(int place);              // 0x8414fc
  virtual void SetAnchors(int x, int y);           // 0x841510
  virtual void SetAlpha(float alpha);              // 0x841524
  virtual void SetColour(const CColour &c, int first);  // 0x841584, from this letter on
  void SetWrapping(float width, bool center);      // 0x844c88
  virtual void SetTint(const SFloatColour &c);     // 0x842a14
  virtual void SetColourOf(const CColour &c, const std::string &part);  // 0x841704, everywhere it is in the text
  // Colours what is between `open` and `close` and takes both out.
  virtual void SetColourBetween(const CColour &c, std::string &open, std::string &close);  // 0x841d1c
  virtual void SetColours(const CColour &one, const CColour &other, int first);  // 0x842804, of every second corner
  virtual void SetText(const std::string &s);      // 0x844bcc
  virtual void RefreshVertices();                  // 0x844e20, name in the binary, puts the letters in their places
  virtual int GetLineCount() const { return lineWidths.size(); }
  virtual float GetLineWidth(int line) const;      // 0x845568
  void Build() { RefreshVertices(); }

  std::string ErrorAndFixIfInvalidText(std::string s);  // 0x840a3c, name in the binary
  void SetFont(const boost::shared_ptr<CFont> &f);  // 0x8410a8, name in the binary
  void SetWrapWidth(float width, bool on);         // 0x844c88
  void FitWidth(float width, float smallest);      // 0x844d14, makes it smaller, then wraps it

  static bool roundsHeight;                        // 0xbe87a3

  std::string text;                                // +0xf8
  boost::shared_ptr<CFont> font;                   // +0x110
  CColour colour, colour2;                         // +0x120, bottom and top of a letter
  float marginTop, marginBottom;                   // +0x128, of the change from one to the other
  bool hasOutline;                                 // +0x130
  float outlineWidth;                              // +0x134
  CColour outlineColour;                           // +0x138
  bool hasShadow;                                  // +0x13c
  Vec2 shadowOffset;                               // +0x140
  CColour shadowColour;                            // +0x148
  SFloatColour tint;                               // +0x14c
  Vec2 spacing;                                    // +0x15c, more room between letters and lines
  int tabWidth;                                    // +0x164, spaces
  float wrapWidth;                                 // +0x168
  bool mustRefresh;                                // +0x16c
  bool isHidden;                                   // +0x16d
  bool isTinted;                                   // +0x16e
  bool wraps;                                      // +0x16f
  bool canReplace;                                 // +0x170, letters the font does not have
  std::vector<float> lineWidths;                   // +0x178
  std::vector<SLetter> letters;                    // +0x190
};
