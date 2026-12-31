// BTD5
// MATCH 0x79b1a8 _ZN19CExplodedTextObject14DeleteChildrenEv
// MATCH 0x79ab50 __cxx_global_array_dtor
// MATCH 0x79ac74 __cxx_global_array_dtor.23
// MATCH 0x79ad98 _GLOBAL__sub_I_ExplodedTextObject.cpp
// MATCH 0x79b088 _ZN19CExplodedTextObjectD2Ev
// MATCH 0x79b120 _ZN19CExplodedTextObjectD0Ev
// MATCH 0x79b1e8 _ZN19CExplodedTextObject8SetAlphaEf
// MATCH 0x79b24c _ZN19CExplodedTextObject9SetColourERK7CColouri
// MATCH 0x79b2a8 _ZN19CExplodedTextObject9SetColourERK7CColourRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEE
// MATCH 0x79b2ac _ZN19CExplodedTextObject11SetGradientERK7CColourS2_i
// MATCH 0x79b318 _ZN19CExplodedTextObject4DrawEb
// MATCH 0x79b398 _ZN19CExplodedTextObject15RefreshVerticesEv
// MATCH 0x79b108 _ZNSt6__ndk16vectorIP11CTextObjectNS_9allocatorIS2_EEED2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include <utf8.h>
#include "exploded_text_object.h"

void CountLetters(const std::string &text, int *letters, int *spaces);  // 0x83e040

static const size_t kOutlineShader = HashString("sdf_font_outline", 0x811c9dc5, 0x1000193);
static const size_t kSdfShader = HashString("sdf_font", 0x811c9dc5, 0x1000193);
static const size_t kDefaultShader = HashString("default", 0x811c9dc5, 0x1000193);

CExplodedTextObject::~CExplodedTextObject() {
  if (holder) {
    holder->DeleteChildren();
    if (holder) {
      delete holder;
      holder = 0;
    }
  }
}

void CExplodedTextObject::DeleteChildren() {
  if (holder) {
    holder->DeleteChildren();
    if (holder) {
      delete holder;
      holder = 0;
    }
  }
  CBasePositionableObject::DeleteChildren();
}

void CExplodedTextObject::SetAlpha(float alpha) {
  top.a = (unsigned char)(int)(alpha * 255.0f);
  for (std::vector<CTextObject *>::iterator i = letters.begin(); i != letters.end(); ++i) (*i)->SetAlpha(alpha);
}

void CExplodedTextObject::SetColour(const CColour &colour, int from) {
  top = colour;
  bottom = colour;
  for (std::vector<CTextObject *>::iterator i = letters.begin(); i != letters.end(); ++i) (*i)->SetColour(colour, 0);
}

void CExplodedTextObject::SetGradient(const CColour &top, const CColour &bottom, int from) {
  this->top = top;
  this->bottom = bottom;
  for (std::vector<CTextObject *>::iterator i = letters.begin(); i != letters.end(); ++i) {
    (*i)->SetGradient(top, bottom, 0);
  }
}

void CExplodedTextObject::Draw(bool withChildren) {
  UpdateMatrix(false);
  if (!visible) return;
  if (refresh) RefreshVertices();
  if (withChildren) {
    CBasePositionableObject::DrawChildren();
    return;
  }
  if (holder) holder->Draw(false);
}

// Lays the text out as one object, then gives every letter that isn't a space its own text object around the
// letter's middle.
void CExplodedTextObject::RefreshVertices() {
  if (!font) return;
  if (!refresh) return;
  if (holder) holder->DeleteChildren();
  if (!holder) holder = new CBasePositionableObject;
  holder->SetParent(this);
  letters.clear();
  CTextObject::RefreshVertices();
  if (text.length() == 0) return;
  int count = 0, spaces = 0;
  CountLetters(text, &count, &spaces);
  const std::string copy = text;
  shader = font->GetDefinition()->sdf ? (outlined ? kOutlineShader : kSdfShader) : kDefaultShader;
  std::string::const_iterator at = copy.begin();
  unsigned letter = 0;
  for (unsigned i = 0; i < (unsigned)count; ++i, utf8::advance(at, 1, copy.end())) {
    if (!IsSpace(utf8::peek_next(at, copy.end()))) {
      TextureVertex *quad = new TextureVertex[6];
      memcpy(quad, &vertices[letter * 6], 6 * sizeof(TextureVertex));
      Vec2 middle((quad[0].x + quad[3].x) * 0.5f, (quad[0].y + quad[3].y) * 0.5f);
      for (int k = 0; k < 6; ++k) {
        quad[k].x -= middle.x;
        quad[k].y -= middle.y;
      }
      std::string::const_iterator after = at;
      utf8::next(after, copy.end());
      CTextObject *one = new CTextObject;
      one->SetFont(font);
      std::string own(at, after);
      one->SetText(own);
      one->RefreshVertices();
      one->SetVertices(quad, 6);
      one->SetTexture(texture);
      one->SetShader(shader);
      one->MoveTo(middle);
      one->SetColour(top, 0);
      if (top.Value() == bottom.Value()) {
        one->SetColour(top, 0);
      } else {
        one->SetGradient(top, bottom, 0);
      }
      one->outlineColour = outlineColour;
      one->outlined = outlined;
      one->outlineWidth = outlineWidth;
      one->SetParent(holder);
      letters.push_back(one);
      ++letter;
    }
  }
  refresh = false;
}
