// Text on the screen: breaks it into lines, makes two triangles for each letter, colours parts of it.
// MATCH 0x83dd58 _GLOBAL__sub_I_TextObject.cpp
// MATCH 0x83e040 _Z12CountLettersRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEPiS8_
// MATCH 0x83e368 _Z11CountSpacesRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEjPi
// MATCH 0x83e668 _Z11CountSpacesRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEEjj
// MATCH 0x83e970 _Z22generate_draw_verticesRKN5boost10shared_ptrI5CFontEERK4Vec2iRK9STextLineS7_ifP13TextureVertexPibRNSt6__ndk16vectorI7SLetterNSE_9allocatorISG_EEEE
// MATCH 0x83efd0 _Z10SplitLinesRKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE4Vec2ifjbSD_RNS5_6vectorI9STextLineNS9_ISG_EEEEb
// MATCH 0x8408fc _ZN11CTextObjectC2Ev
// MATCH 0x840a3c _ZN11CTextObject24ErrorAndFixIfInvalidTextENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x840e28 _ZN11CTextObjectC2ERK4Vec2RKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS9_11char_traitsIcEENS9_9allocatorIcEEEE
// MATCH 0x8410a8 _ZN11CTextObject7SetFontERKN5boost10shared_ptrI5CFontEE
// MATCH 0x84119c _ZN11CTextObjectC2ERKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS6_11char_traitsIcEENS6_9allocatorIcEEEE
// MATCH 0x841404 _ZN11CTextObjectD2Ev
// MATCH 0x8414d0 _ZN11CTextObjectD0Ev
// MATCH 0x8414e8 _ZN11CTextObject9SetAnchorEi
// MATCH 0x8414fc _ZN11CTextObject10SetAnchorYEi
// MATCH 0x841510 _ZN11CTextObject10SetAnchorsEii
// MATCH 0x841524 _ZN11CTextObject8SetAlphaEf
// MATCH 0x841584 _ZN11CTextObject9SetColourERK7CColouri
// MATCH 0x841704 _ZN11CTextObject11SetColourOfERK7CColourRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x841d1c _ZN11CTextObject16SetColourBetweenERK7CColourRNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEESA_
// MATCH 0x842804 _ZN11CTextObject10SetColoursERK7CColourS2_i
// MATCH 0x842a14 _ZN11CTextObject7SetTintERK12SFloatColour
// NEAR  0x842b14 _Z20SplitLinesByPicturesP11CTextObjectRKN5boost10shared_ptrI5CFontEERKNSt6__ndk112basic_stringIcNS7_11char_traitsIcEENS7_9allocatorIcEEEE4Vec2ifjRNS7_6vectorI9STextLineNSB_ISI_EEEE
// MATCH 0x844294 _ZN11CTextObject4DrawEb
// MATCH 0x844b90 _Z7ToFloatRK7CColour
// MATCH 0x844bcc _ZN11CTextObject7SetTextERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x844c88 _ZN11CTextObject12SetWrapWidthEfb
// MATCH 0x844c9c _ZNSt6__ndk16vectorI9STextLineNS_9allocatorIS1_EEED2Ev
// MATCH 0x844d14 _ZN11CTextObject8FitWidthEff
// MATCH 0x844e20 _ZN11CTextObject15RefreshVerticesEv
// MATCH 0x845568 _ZNK11CTextObject12GetLineWidthEi
// MATCH 0x845590 _ZNSt6__ndk16__treeINS_12__value_typeIjfEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE14__assign_multiINS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEEEEvT_SH_
// MATCH 0x845938 _ZNSt6__ndk16vectorI9STextLineNS_9allocatorIS1_EEE21__push_back_slow_pathIS1_EEvOT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include <utf8.h>
#include "events.h"
#include "../bloon/string_helper.h"
#include "text_object.h"

// `value` is freed when it is replaced.
void SetUniform(size_t shader, const std::string &name, void *value, int size, int kind);  // 0x829d18

extern bool measuresPictures;                      // 0xbe87a9, lines are as wide as their letters look

int timesRefreshed;                                // 0xc02650

void CountLetters(const std::string &s, int *length, int *spaces) {
  *length = utf8::distance(s.begin(), s.end());
  *spaces = 0;
  for (std::string::const_iterator i = s.begin(); i != s.end(); utf8::advance(i, 1, s.end())) {
    if (IsSpace(utf8::peek_next(i, s.end()))) ++*spaces;
  }
}

// Of the first `length` letters.
void CountSpaces(const std::string &s, unsigned length, int *spaces) {
  *spaces = 0;
  unsigned n = 0;
  for (std::string::const_iterator i = s.begin(); i != s.end() && n < length; utf8::advance(i, 1, s.end()), ++n) {
    if (IsSpace(utf8::peek_next(i, s.end()))) ++*spaces;
  }
}

int CountSpaces(const std::string &s, unsigned from, unsigned to) {
  int spaces = 0;
  for (std::string::const_iterator i = s.begin() + from; i != s.end() && from < to; utf8::advance(i, 1, s.end()), ++from) {
    if (IsSpace(utf8::peek_next(i, s.end()))) ++spaces;
  }
  return spaces;
}

inline float GetLetterWidth(const boost::shared_ptr<CFont> &font, Vec2 spacing, int tabWidth, float size, unsigned c,
                            unsigned previous, bool canReplace) {
  bool isTab = IsTab(c);
  if (IsTab(c)) c = ' ';
  SGlyph glyph = font->GetGlyph(c, canReplace);
  return (glyph.GetKerning(previous) + glyph.advance * (isTab ? tabWidth : 1)) * size + spacing.x;
}

// Breaks `text` at its new lines, and between words where a line gets wider than `width` (0: any width is fine).
// With `isOneLine` it stops there instead and puts `end` (three dots, say) after the letters that still fit.
void SplitLines(const boost::shared_ptr<CFont> &font, const std::string &text, Vec2 spacing, int tabWidth, float scale,
                unsigned width, bool isOneLine, const std::string &end, std::vector<STextLine> &lines, bool canReplace) {
  int length = utf8::distance(text.begin(), text.end());
  if (length == 0) return;
  float size = font->scale * scale;
  std::string::const_iterator lineStart = text.begin();
  std::string::const_iterator breakAt = text.begin();
  float endWidth = 0;
  if (isOneLine && end.length() >= 2) {
    std::string::const_iterator i = end.begin(), last = end.end();
    unsigned previous = utf8::peek_next(i, last);
    utf8::next(i, last);
    while (i != last) {
      unsigned c = utf8::peek_next(i, last);
      utf8::advance(i, 1, last);
      endWidth += GetLetterWidth(font, spacing, tabWidth, size, c, previous, canReplace);
      previous = c;
    }
  }
  float y = 0;
  float lineWidth = 0;
  float widthAfterBreak = 0;
  unsigned previous = 0;
  for (std::string::const_iterator i = text.begin(); i != text.end(); utf8::advance(i, 1, text.end())) {
    unsigned c = utf8::peek_next(i, text.end());
    if (IsNewline(c)) {
      lines.push_back(STextLine{Vec2(0, y), int(lineWidth), std::string(lineStart, i)});
      lineStart = i;
      utf8::advance(lineStart, 1, text.end());
      breakAt = lineStart;
      y += font->GetLineHeight();
      y += spacing.y;
      lineWidth = 0;
      widthAfterBreak = 0;
      previous = 0;
      continue;
    }
    if (IsTab(c)) c = ' ';
    if (IsSpace(c) || IsBreak(previous)) {
      breakAt = i;
      widthAfterBreak = 0;
    }
    float letterWidth = GetLetterWidth(font, spacing, tabWidth, size, c, previous, canReplace);
    if (width) {
      float restWidth = endWidth;
      if (isOneLine && !end.empty()) {
        restWidth += GetLetterWidth(font, spacing, tabWidth, size, utf8::peek_next(end.begin(), end.end()), previous,
                                    canReplace);
      }
      if (lineWidth + letterWidth + restWidth > width) {
        if (isOneLine) {
          std::string line(lineStart, i);
          line += end;
          lines.push_back(STextLine{Vec2(0, y), int(lineWidth + restWidth), line});
          return;
        }
        if (lineWidth != widthAfterBreak) {
          lineWidth -= widthAfterBreak;
        } else {
          breakAt = i;
          widthAfterBreak = 0;
        }
        std::string::const_iterator lineEnd = breakAt;
        std::string::const_iterator space = breakAt;
        utf8::prior(space, text.begin());
        while (space != text.begin() && IsSpace(*space)) {
          std::string::const_iterator before = space;
          unsigned c = *space;
          lineWidth -= GetLetterWidth(font, spacing, tabWidth, size, c, utf8::prior(before, text.begin()), canReplace);
          lineEnd = space;
          space = before;
        }
        lines.push_back(STextLine{Vec2(0, y), int(lineWidth), std::string(lineStart, lineEnd)});
        lineWidth = widthAfterBreak;
        while (breakAt != text.end() && IsSpace(*breakAt)) {
          unsigned c = *breakAt;
          float spaceWidth = GetLetterWidth(font, spacing, tabWidth, size, c, utf8::prior(breakAt, text.begin()), canReplace);
          utf8::advance(breakAt, 2, text.end());
          widthAfterBreak -= spaceWidth;
          lineWidth -= spaceWidth;
        }
        lineStart = breakAt;
        y += font->GetLineHeight();
        y += spacing.y;
      }
    }
    widthAfterBreak += letterWidth;
    lineWidth += letterWidth;
    previous = c;
  }
  if (utf8::distance(lineStart, text.end()) > 0) {
    std::string::const_iterator last = text.end();
    lines.push_back(STextLine{Vec2(0, y), int(lineWidth), std::string(lineStart, last)});
  }
}

void generate_draw_vertices(const boost::shared_ptr<CFont> &font, const Vec2 &at, const int alignment,
                            const STextLine &line, const Vec2 &spacing, const int tabWidth, const float scale,
                            TextureVertex *vertices, int *made, const bool canReplace,
                            std::vector<SLetter> &letters) {
  float fromY = at.y, fromX = at.x;
  Vec2 lineAt = line.at;
  float fontScale = font->scale;
  int length = 0, spaces = 0;
  CountLetters(line.text, &length, &spaces);
  float left = line.width * 0.5f;
  switch (alignment) {
    case 1:
      left *= 0.0f;
      break;
    case 2:
      left *= -2.0f;
      break;
    case 0:
      left = -left;
      break;
    default:
      NKAssertReporter::Instance().Report("Graphics/Font/TextObject.cpp",
                                          "void generate_draw_vertices(const boost::shared_ptr<CFont> &, const CVec2 &, const "
                                          "SPRITE_ALIGNMENT, const STextLine &, const CVec2 &, const int32, const f32, "
                                          "STexturedVertex *const, uint32 &, const bool, "
                                          "std::vector<CTextObject::SCharRenderInfo> &)",
                                          0x87,
                                          "Unhandled horizontal alignment '%d'", alignment);
  }
  fromX += lineAt.x;
  fromY += lineAt.y;
  float size = fontScale * scale;
  float pen = 0;
  unsigned previous = 0;
  for (std::string::const_iterator i = line.text.begin(); i != line.text.end(); utf8::advance(i, 1, line.text.end())) {
    unsigned c = utf8::peek_next(i, line.text.end());
    bool isTab = IsTab(c);
    if (IsTab(c)) c = ' ';
    SGlyph glyph = font->GetGlyph(c, canReplace);
    pen += glyph.GetKerning(previous) * size;
    if (!IsSpace(c)) {
      float x = glyph.x, width = glyph.width;
      vertices[5].x = fromX + left + pen + x * size;
      vertices[1].x = fromX + left + pen + x * size;
      vertices[0].x = fromX + left + pen + x * size;
      vertices[2].x = fromX + left + pen + (x + width) * size;
      vertices[3].x = fromX + left + pen + (x + width) * size;
      vertices[4].x = fromX + left + pen + (x + width) * size;
      float top = fromY + glyph.y * size;
      float bottom = fromY + (glyph.y + glyph.height) * size;
      vertices[0].y = top;
      vertices[2].y = top;
      vertices[4].y = top;
      vertices[1].y = bottom;
      vertices[5].y = bottom;
      vertices[3].y = bottom;
      (SPlainVec2 &)vertices[0].u = glyph.corners[0];
      (SPlainVec2 &)vertices[1].u = glyph.corners[1];
      (SPlainVec2 &)vertices[2].u = glyph.corners[2];
      (SPlainVec2 &)vertices[3].u = glyph.corners[3];
      (SPlainVec2 &)vertices[4].u = glyph.corners[2];
      (SPlainVec2 &)vertices[5].u = glyph.corners[1];
      letters.push_back(SLetter(vertices, c));
      vertices += 6;
    }
    float advance = glyph.advance;
    pen += (isTab ? tabWidth : 1) * advance * size;
    pen += spacing.x;
    previous = c;
  }
  *made = length - spaces;
}

CTextObject::CTextObject()
    : text(""), colour(0xffffffffu), colour2(0xffffffffu), marginTop(0), marginBottom(0), hasOutline(false),
      outlineWidth(0.1f), outlineColour(0xffffffffu), hasShadow(false), shadowOffset(1, 1), shadowColour(0, 0, 0, 128),
      spacing(0, 0), tabWidth(8), wrapWidth(0), mustRefresh(true), isHidden(false), isTinted(false), wraps(true),
      canReplace(true) {}

std::string CTextObject::ErrorAndFixIfInvalidText(std::string s) {
  try {
    utf8::distance(s.begin(), s.end());
  } catch (const utf8::exception &e) {
    LogProblem(0, StringHelper::Format("Invalid string error %s for string %s", e.what(), s.c_str()).c_str(),
               "Graphics/Font/TextObject.cpp", __PRETTY_FUNCTION__, 1266);
    s = "-";
  }
  return s;
}

CTextObject::CTextObject(const Vec2 &at, const boost::shared_ptr<CFont> &f, const std::string &t)
    : text(t), font(f), colour(0xffffffffu), colour2(0xffffffffu), marginTop(0), marginBottom(0), hasOutline(false),
      outlineWidth(0.1f), outlineColour(0xffffffffu), hasShadow(false), shadowOffset(1, 1), shadowColour(0, 0, 0, 128),
      spacing(0, 0), tabWidth(8), wrapWidth(0), mustRefresh(true), isHidden(false), isTinted(false), wraps(true),
      canReplace(true) {
  MoveTo(at);
  SetFont(f);
  text = ErrorAndFixIfInvalidText(text);
}

void CTextObject::SetFont(const boost::shared_ptr<CFont> &f) {
  if (!f) {
    NKAssertReporter::Instance().Report("Graphics/Font/TextObject.cpp", __PRETTY_FUNCTION__, 0x2de,
                                        "Attempting to set font of text object to NULL, please don't do that!");
    return;
  }
  font = f;
  hasOutline = f->hasOutline;
  outlineColour = f->outlineColour;
  outlineWidth = f->outlineWidth;
  mustRefresh = true;
}

CTextObject::CTextObject(const boost::shared_ptr<CFont> &f, const std::string &t)
    : text(t), font(f), colour(0xffffffffu), colour2(0xffffffffu), marginTop(0), marginBottom(0), hasOutline(false),
      outlineWidth(0.1f), outlineColour(0xffffffffu), hasShadow(false), shadowOffset(1, 1), shadowColour(0, 0, 0, 128),
      spacing(0, 0), tabWidth(8), wrapWidth(0), mustRefresh(true), isHidden(false), isTinted(false), wraps(true),
      canReplace(true) {
  SetFont(f);
  text = ErrorAndFixIfInvalidText(text);
}

CTextObject::~CTextObject() { ; }

void CTextObject::SetAnchor(int place) {
  CRenderableTextureObject::SetAnchor(place);
  mustRefresh = true;
}

void CTextObject::SetAnchorY(int place) {
  CRenderableTextureObject::SetAnchorY(place);
  mustRefresh = true;
}

void CTextObject::SetAnchors(int x, int y) {
  CRenderableTextureObject::SetAnchors(x, y);
  mustRefresh = true;
}

void CTextObject::SetAlpha(float alpha) {
  unsigned char a = alpha * 255;
  colour.colour.a = a;
  colour2.colour.a = a;
  for (unsigned i = 0; i < count; ++i) vertices[i].colour.a = colour.colour.a;
}

void CTextObject::SetColour(const CColour &c, int first) {
  colour = c;
  colour2 = c;
  static const CColour white(255, 255, 255, 255);
  for (unsigned i = first * 6; i < count; ++i) {
    bool inShader = font->GetSheet()->isDistanceField;
    vertices[i].colour = (inShader ? white : c).colour;
  }
}

void CTextObject::SetColourOf(const CColour &c, const std::string &part) {
  size_t at = 0;
  while (true) {
    at = text.find(part, at);
    if (at == std::string::npos) break;
    unsigned start = utf8::distance(text.begin(), text.begin() + at);
    unsigned length = utf8::distance(part.begin(), part.end());
    int spacesBefore = 0, spaces = 0;
    CountSpaces(text, at, &spacesBefore);
    CountSpaces(part, part.length(), &spaces);
    unsigned first = (start - spacesBefore) * 6;
    unsigned n = (length - spaces) * 6;
    for (unsigned i = 0; i != n && first + i < count; ++i) vertices[first + i].colour.value = c.colour.value;
    at += part.length();
  }
}

void CTextObject::SetColourBetween(const CColour &c, std::string &open, std::string &close) {
  if (open.empty()) return;
  if (close.empty()) close = open;
  unsigned openLength = (unsigned)open.length() - CountSpaces(open, 0, -1);
  unsigned closeLength = (unsigned)close.length() - CountSpaces(open, 0, -1);
  std::vector<std::pair<unsigned, unsigned> > ranges;
  size_t at = 0;
  int removed = 0;
  while (true) {
    at = text.find(open, at);
    if (at == std::string::npos) break;
    size_t end = text.find(close, at + open.length());
    if (end != std::string::npos) {
      unsigned start = utf8::distance(text.begin(), text.begin() + at + open.length());
      unsigned length = utf8::distance(text.begin() + at + open.length(), text.begin() + end);
      int spacesBefore = 0;
      CountSpaces(text, at + open.length(), &spacesBefore);
      length -= CountSpaces(text, at + open.length(), end);
      removed += openLength;
      start -= removed + spacesBefore;
      ranges.push_back(std::make_pair(start * 6, length * 6));
      removed += closeLength;
    }
    at = end + close.length();
  }
  std::string s = ReplaceAll(text, open, "");
  if (close != open) s = ReplaceAll(s, close, "");
  SetText(s);
  RefreshVertices();
  std::vector<std::pair<unsigned, unsigned> >::iterator i = ranges.begin(), last = ranges.end();
  for (; i != last; ++i) {
    unsigned first = i->first, n = i->second;
    for (unsigned j = 0; j != n && first + j < count; ++j) vertices[first + j].colour.value = c.colour.value;
  }
}

void CTextObject::SetColours(const CColour &one, const CColour &other, int first) {
  colour = one;
  colour2 = other;
  static const CColour white(255, 255, 255, 255);
  static const CColour black(0, 0, 0, 255);
  for (unsigned i = first * 6; i < count; ++i) {
    bool inShader = font->GetSheet()->isDistanceField;
    const CColour &own = i % 2 ? other : one;
    const CColour &plain = i % 2 ? black : white;
    vertices[i].colour = (inShader ? plain : own).colour;
  }
}

void CTextObject::SetTint(const SFloatColour &c) {
  tint.r = c.r;
  tint.g = c.g;
  tint.b = c.b;
  tint.a = c.a;
  static SFloatColour none;
  isTinted = tint != none;
}

static const size_t kOutlineShader = HashString("sdf_font_outline", 0x811c9dc5, 0x1000193);
static const size_t kDistanceShader = HashString("sdf_font", 0x811c9dc5, 0x1000193);
static const size_t kDefaultShader = HashString("default", 0x811c9dc5, 0x1000193);

void CTextObject::Draw(bool withChildren) {
  if (isHidden) return;
  UpdateMatrix(false);
  if (!visible) return;
  if (mustRefresh) RefreshVertices();
  if (count != 0) {
    if (font->GetSheet()->IsDistanceField()) {
      shader = hasOutline ? kOutlineShader : kDistanceShader;
      if (hasOutline) {
        float scale = GetQualityScale(((SFontTexture *)texture)->quality);
        SetUniform(shader, "OutlineWidth", new float(outlineWidth / scale), 4, 0);
        SFloatColour *outline = new SFloatColour(ToFloat(hasShadow ? shadowColour : outlineColour) * tint);
        SetUniform(shader, "OutlineColour", outline, 16, 0);
      }
      SFloatColour *top = new SFloatColour(ToFloat(hasShadow ? shadowColour : colour2));
      SFloatColour *bottom = new SFloatColour(ToFloat(hasShadow ? shadowColour : colour));
      *top = *top * tint;
      *bottom = *bottom * tint;
      SetUniform(shader, "ColourTop", top, 16, 0);
      SetUniform(shader, "ColourBottom", bottom, 16, 0);
      SetUniform(shader, "GradMarginTop", new float(marginTop), 4, 0);
      SetUniform(shader, "GradMarginBottom", new float(marginBottom), 4, 0);
    }
    CVertexBatch *batch = CRenderBatches::Instance()->Get(this);
    if (batch) {
      TextureVertex *first = batch->Append(vertices, count);
      if (isTinted) {
        for (unsigned i = 0; i < count; ++i) {
          GetMatrix().TransformInto((const Vec2 &)first[i], (Vec2 &)first[i]);
          first[i].colour.r *= tint.r;
          first[i].colour.g *= tint.g;
          first[i].colour.b *= tint.b;
          first[i].colour.a *= tint.a;
        }
      } else {
        CVertexBatch::Transform(first, count, this);
      }
      if (hasShadow) {
        if (font->GetSheet()->IsDistanceField()) {
          shader = hasOutline ? kOutlineShader : kDistanceShader;
          if (hasOutline) {
            SFloatColour *outline = new SFloatColour(ToFloat(outlineColour) * tint);
            SetUniform(shader, "OutlineColour", outline, 16, 0);
          }
          SFloatColour *top = new SFloatColour(ToFloat(colour2));
          SFloatColour *bottom = new SFloatColour(ToFloat(colour));
          *top = *top * tint;
          *bottom = *bottom * tint;
          SetUniform(shader, "ColourTop", top, 16, 0);
          SetUniform(shader, "ColourBottom", bottom, 16, 0);
          CRenderBatches::Instance()->Flush();
          batch = CRenderBatches::Instance()->Get(this);
        }
        if (batch) {
          TextureVertex *copy = new TextureVertex[count];
          memcpy(copy, first, count * sizeof(TextureVertex));
          unsigned shade = CColour(ToFloat(shadowColour) * tint).colour.value;
          for (unsigned i = 0; i < count; ++i) {
            first[i].x += shadowOffset.x;
            first[i].y += shadowOffset.y;
            first[i].colour.value = shade;
          }
          batch->AppendCopy(copy, count);
          delete[] copy;
        }
      }
    }
  }
  if (withChildren) CRenderableTextureObject::DrawChildren();
}

void CTextObject::SetText(const std::string &s) {
  text = ErrorAndFixIfInvalidText(s);
  mustRefresh = true;
}

void CTextObject::SetWrapWidth(float width, bool on) {
  wrapWidth = width;
  wraps = on;
  mustRefresh = true;
}

void CTextObject::FitWidth(float width, float smallest) {
  RefreshVertices();
  while (GetScaledWidth() > width) {
    float part = width / GetScaledWidth();
    SetScale(scale * part);
    if (!(scale.x < smallest)) break;
    if (text.find(' ') == std::string::npos) break;
    SetScale(Vec2(smallest, smallest));
    wrapWidth = 1.0f / smallest * width;
    mustRefresh = true;
    wraps = true;
    RefreshVertices();
    smallest = 0;
  }
}

// As SplitLines, for old settings: a line is as wide as its words with the spaces between them, and spaces count as
// one word. The tab width is not used.
void SplitLinesByPictures(CTextObject *object, const boost::shared_ptr<CFont> &font, const std::string &text, Vec2 spacing,
                          int, float scale, unsigned width, std::vector<STextLine> &lines) {
  std::string s;
  s = text;
  float size = font->scale * scale;
  std::string::iterator i = s.begin(), end = s.end();
  int length = utf8::distance(i, end);
  if (length == 0) return;
  SGlyph space = font->GetGlyph(' ', true);
  float spaceAdvance = space.advance;
  std::string::iterator wordStart = i;
  std::string::iterator lineStart = i;
  std::string::iterator lineEnd = end;
  float lineWidth = 0;
  float wordWidth = 0;
  float spaceWidth = 0;                            // of the spaces before the word
  float y = 0;
  unsigned spaces = 0;
  unsigned previous = 0;
  for (; i != end; utf8::advance(i, 1, end)) {
    unsigned c = utf8::peek_next(i, end);
    SGlyph glyph;
    switch (c) {
      case ' ': {
        glyph = font->GetGlyph(' ', true);
        float kerning = glyph.GetKerning(previous);
        float kerningBetween = glyph.GetKerning(' ');
        wordStart = i;
        lineEnd = i;
        std::string::iterator next = i;
        utf8::advance(next, 1, end);
        lineWidth += wordWidth;
        wordWidth = spacing.x + (spaceAdvance + kerning) * size;
        spaces = 1;
        previous = ' ';
        while (next != end && utf8::next(next, end) == ' ') {
          wordWidth += spacing.x + (spaceAdvance + kerningBetween) * size;
          ++spaces;
          ++i;
        }
        spaceWidth = wordWidth;
        break;
      }
      case '\n':
        lines.push_back(STextLine{Vec2(0, y), int(lineWidth + wordWidth), std::string(lineStart, i)});
        lineStart = i;
        utf8::advance(lineStart, 1, end);
        lineEnd = lineStart;
        wordStart = lineStart;
        y += font->GetLineHeight() + spacing.y;
        lineWidth = 0;
        wordWidth = 0;
        spaceWidth = 0;
        previous = 0;
        break;
      default:
        if (width) {
          glyph = font->GetGlyph(c, true);
          float kerning = glyph.GetKerning(previous);
          if (lineWidth + wordWidth + (spacing.x + (kerning + glyph.advance) * size) > width) {
            if (lineWidth == 0 && object->wraps) {
              lines.push_back(STextLine{Vec2(0, y), int(lineWidth + wordWidth), std::string(lineStart, i)});
              lineStart = i;
              lineEnd = i;
              wordStart = i;
              y += font->GetLineHeight() + spacing.y;
              lineWidth = 0;
              wordWidth = 0;
              spaceWidth = 0;
              spaces = 0;
              previous = 0;
            } else if (lineWidth != 0) {
              lines.push_back(STextLine{Vec2(0, y), int(lineWidth), std::string(lineStart, lineEnd)});
              while (spaces) {
                utf8::advance(wordStart, 1, end);
                --spaces;
              }
              lineStart = wordStart;
              lineEnd = wordStart;
              y += font->GetLineHeight() + spacing.y;
              wordWidth -= spaceWidth;
              lineWidth = 0;
              spaceWidth = 0;
              previous = glyph.character;
            }
          }
        }
        glyph = font->GetGlyph(c, true);
        wordWidth += (spacing.x + (glyph.GetKerning(previous) + glyph.advance)) * size;
        previous = glyph.character;
    }
  }
  lines.push_back(STextLine{Vec2(0, y), int(lineWidth + wordWidth), std::string(lineStart, end)});
}

void CTextObject::RefreshVertices() {
  if (!font) return;
  if (!mustRefresh) return;
  mustRefresh = false;
  ++timesRefreshed;
  int length = 0, spaces = 0;
  CountLetters(text, &length, &spaces);
  Release();
  count = 0;
  SetSize(Vec2(0, 0));
  if (length == 0) return;
  count = (length - spaces) * 6;
  vertices = new TextureVertex[count];
  std::vector<STextLine> lines;
  float pictureScale = GetQualityScale(font->GetSheet()->textures[0]->quality);
  float fontScale = font->scale;
  if (measuresPictures) {
    SplitLinesByPictures(this, font, text, spacing, tabWidth, pictureScale, wrapWidth, lines);
  } else {
    SplitLines(font, text, spacing, tabWidth, pictureScale, wrapWidth, false, "", lines, canReplace);
  }
  float y = pictureScale * fontScale * (font->GetSheet()->height * lines.size() * 0.5f);
  y += spacing.y * (lines.size() - 1);
  if (roundsHeight) y = floorf(y);
  switch (anchorY) {
    case 0:
      y = -y;
      break;
    case 3:
      y *= 0.0f;
      break;
    case 4:
      y *= -2.0f;
      break;
    default:
      NKAssertReporter::Instance().Report("Graphics/Font/TextObject.cpp", __PRETTY_FUNCTION__, 0x594,
                                          "Unhandled vertical alignment '%d'", anchorY);
  }
  lineWidths.clear();
  letters.clear();
  unsigned done = 0;
  for (std::vector<STextLine>::iterator i = lines.begin(); i != lines.end(); ++i) {
    int made = 0;
    generate_draw_vertices(font, Vec2(0, y), anchor, *i, spacing, tabWidth, pictureScale, vertices + done, &made, canReplace,
                           letters);
    lineWidths.push_back(i->width);
    done += made * 6;
  }
  texture = font->GetSheet()->textures[0];
  shader = font->GetSheet()->isDistanceField ? kDistanceShader : kDefaultShader;
  float width = 0, height = 0;
  if (colour.colour.value == colour2.colour.value) {
    SetColour(colour, 0);
  } else {
    SetColours(colour, colour2, 0);
  }
  if (vertices && count) {
    float top = FLT_MAX, left = FLT_MAX, bottom = FLT_MIN, right = FLT_MIN;
    for (size_t i = 0; i < count; ++i) {
      if (vertices[i].x < left) {
        left = vertices[i].x;
      } else if (vertices[i].x > right) {
        right = vertices[i].x;
      }
      if (vertices[i].y < top) {
        top = vertices[i].y;
      } else if (vertices[i].y > bottom) {
        bottom = vertices[i].y;
      }
    }
    width = right - left;
    height = bottom - top;
  }
  SetSize(Vec2(width, height));
}

float CTextObject::GetLineWidth(int line) const {
  if ((size_t)line < lineWidths.size()) return lineWidths[line] * scale.x;
  return -1;
}
