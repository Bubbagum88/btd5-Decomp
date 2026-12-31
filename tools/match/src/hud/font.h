// Fonts. CFont is in the binary, member names are ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <map>
#include <string>
#include <vector>
#include "colour.h"
#include "renderable.h"

struct SFontTexture : public CTexture {
  char pad50[0x1c];
  int quality;                                     // +0x6c, 1 to 4
};

// How a letter is drawn.
struct SGlyph {
  SGlyph()
      : character(0), unknown4(0), unknown8(0), width(0), height(0), x(0), y(0), advance(0), corners() {}
  SGlyph &operator=(const SGlyph &o) {
    character = o.character;
    unknown4 = o.unknown4;
    unknown8 = o.unknown8;
    width = o.width;
    height = o.height;
    x = o.x;
    y = o.y;
    advance = o.advance;
    corners[0].x = o.corners[0].x;
    corners[0].y = o.corners[0].y;
    corners[1].x = o.corners[1].x;
    corners[1].y = o.corners[1].y;
    corners[2].x = o.corners[2].x;
    corners[2].y = o.corners[2].y;
    corners[3].x = o.corners[3].x;
    corners[3].y = o.corners[3].y;
    kerning = o.kerning;
    return *this;
  }

  unsigned character;
  float unknown4, unknown8;
  float width, height;                             // +0xc
  float x, y;                                      // +0x14
  float advance;                                   // +0x1c, to the next letter
  SPlainVec2 corners[4];                           // +0x20, in the texture
  std::map<unsigned, float> kerning;               // +0x40, by the letter before

  float GetKerning(unsigned before) const {
    std::map<unsigned, float>::const_iterator i = kerning.find(before);
    if (i == kerning.end()) return 0;
    return i->second;
  }
};

// The pictures of the letters.
struct SFontSheet {
  std::vector<SFontTexture *> textures;
  std::map<unsigned, SGlyph> letters;              // +0x18
  char pad30[0x1c];
  float height;                                    // +0x4c, of a line
  char pad50[8];
  bool IsDistanceField() const { return isDistanceField; }
  bool isDistanceField;                            // +0x58, the texture has distances, the shader makes the colours
};

class CFont {
public:
  SGlyph GetGlyph(unsigned character, bool canReplace) const;    // 0x79cbcc
  boost::shared_ptr<SFontSheet> GetSheet() const;  // 0x79cd98
  float GetLineHeight() const;                     // 0x79ce08
  bool HasLetter(unsigned character) const;        // 0x79cf0c

  char pad0[0x10];
  boost::weak_ptr<SFontSheet> sheet;               // +0x10
  float scale;                                     // +0x20
  char pad24[0x1c];
  bool hasOutline;                                 // +0x40
  CColour outlineColour;                           // +0x44
  float outlineWidth;                              // +0x48
  unsigned replacement;                            // +0x4c, for letters it does not have
};

struct SLocalisedFontInfo;
class CFontManager {
public:
  const boost::shared_ptr<CFont> GetFont(const std::string &name) const;  // 0x79daa8
  void SetFonts(const std::vector<SLocalisedFontInfo> &fonts);  // 0x79db38
};

// Kinds of letters.
bool IsNewline(unsigned c);                        // 0x83c58c
bool IsTab(unsigned c);                            // 0x83c598
bool IsSpace(unsigned c);                          // 0x83c5a4
bool IsBreak(unsigned c);                          // 0x83c5ec, a line can end after it
// `s` with every `from` made `to`.
std::string ReplaceAll(const std::string &s, const std::string &from, const std::string &to);  // 0x83c254

float GetQualityScale(int quality);                // 0x84ec78
