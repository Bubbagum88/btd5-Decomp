// A text on the screen. Names marked in the binary: CTextObject, SetFont, ErrorAndFixIfInvalidText, RefreshVertices,
// generate_draw_vertices, SPRITE_ALIGNMENT, STextLine, SCharRenderInfo; the rest is ours.
#pragma once
#include <string>
#include <vector>
#include "font.h"
#include "renderable.h"

enum SPRITE_ALIGNMENT { ALIGN_CENTRE, ALIGN_LEFT, ALIGN_RIGHT, ALIGN_TOP, ALIGN_BOTTOM };

struct STextLine {
  Vec2 at;            // +0x0
  int width;          // +0x8
  std::string text;   // +0x10
};

bool IsNewline(unsigned c);        // 0x83c58c
bool IsTab(unsigned c);            // 0x83c598
bool IsSpace(unsigned c);          // 0x83c5a4
bool IsSpaceOrHyphen(unsigned c);  // 0x83c5ec

class CTextObject : public CRenderableTextureObject {
public:
  // Where the vertices of a character are.
  struct SCharRenderInfo {
    SCharRenderInfo(TextureVertex *vertices_, unsigned character_) : vertices(vertices_), character(character_) {}
    TextureVertex *vertices;
    unsigned character;
  };

  CTextObject();                                                                             // 0x8408fc
  CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &font, const std::string &text);  // 0x840e28
  CTextObject(const boost::shared_ptr<CFont> &font, const std::string &text);                // 0x84119c
  virtual ~CTextObject();
  virtual void Draw(bool children);                                                          // 0x844294
  virtual void SetAnchor(int place);
  virtual void SetAnchorY(int place);
  virtual void SetAnchors(int x, int y);
  // The game takes the whole size here, not the half.
  virtual float GetMinX() const { return GetX() + offset.x * scale.x - (scale.x > 0 ? 1.0f : -1.0f) * (scale.x * size.x); }  // 0x4ce744
  virtual float GetMinY() const { return GetY() + offset.y * scale.y - (scale.y > 0 ? 1.0f : -1.0f) * (scale.y * size.y); }
  virtual float GetMaxX() const { return GetX() + offset.x * scale.x + (scale.x > 0 ? 1.0f : -1.0f) * (scale.x * size.x); }
  virtual float GetMaxY() const { return GetY() + offset.y * scale.y + (scale.y > 0 ? 1.0f : -1.0f) * (scale.y * size.y); }
  virtual Vec2 GetTopLeft() const { return Vec2(GetMinX(), GetMinY()); }
  virtual Vec2 GetBottomRight() const { return Vec2(GetMaxX(), GetMaxY()); }

  virtual void SetAlpha(float alpha);                                                        // +0x1c0
  virtual void SetColour(const CColour &colour, int from);
  virtual void SetTint(const SFloatColour &tint);
  virtual void SetColour(const CColour &colour, const std::string &part);
  virtual void SetColour(const CColour &colour, const std::string &open, std::string close);
  virtual void SetGradient(const CColour &top, const CColour &bottom, int from);
  virtual void SetText(const std::string &text);
  virtual void RefreshVertices();                                                            // +0x1f8
  virtual int GetLineCount() const { return lineWidths.size(); }
  virtual float GetLineWidth(int line) const;

  void SetFont(const boost::shared_ptr<CFont> &font);                                        // 0x8410a8
  void SetWrapping(float width, bool wrapping);                                              // 0x844c88
  void FitWidth(float width, float smallest);                                                // 0x844d14

private:
  void SplitAnywhere(const boost::shared_ptr<CFont> &font, const std::string &text, int tabSize, Vec2 spacing, float textScale, unsigned width,
                     std::vector<STextLine> &lines);                                         // 0x842b14
  std::string ErrorAndFixIfInvalidText(std::string text);                             // 0x840a3c

  std::string text;                  // +0xf8
  boost::shared_ptr<CFont> font;     // +0x110
public:
  CColour top, bottom;               // +0x120
private:
  float gradientTop, gradientBottom;  // +0x128
public:
  bool outlined;                     // +0x130
private:
  float outlineWidth;                // +0x134
public:
  CColour outlineColour;             // +0x138
private:
  bool shadowed;                     // +0x13c
  Vec2 shadowOffset;                 // +0x140
  CColour shadowColour;              // +0x148
  SFloatColour tint;                 // +0x14c
  Vec2 spacing;                      // +0x15c, between letters and lines
  int tabSize;                       // +0x164
  float wrapWidth;                   // +0x168
  bool refresh;                      // +0x16c
  bool hidden;                       // +0x16d
  bool tinted;                       // +0x16e
  bool wraps;                        // +0x16f
  bool defaultCharacter;             // +0x170
  std::vector<float> lineWidths;     // +0x178
  std::vector<SCharRenderInfo> infos;  // +0x190
};
