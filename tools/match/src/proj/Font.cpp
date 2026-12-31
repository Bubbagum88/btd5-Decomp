// BTD5
// MATCH 0x79c514 __cxx_global_array_dtor
// MATCH 0x79c638 __cxx_global_array_dtor.23
// MATCH 0x38e9ec _ZN5boost10shared_ptrIK15SFontDefinitionED2Ev
// MATCH 0x79cabc _ZN5boost8weak_ptrIK15SFontDefinitionED2Ev
// MATCH 0x79c75c _GLOBAL__sub_I_Font.cpp
// MATCH 0x79c9e4 _ZN5CFontC2ERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEfN5boost10shared_ptrIK15SFontDefinitionEEbRK7CColourf
// MATCH 0x79caf8 _ZN5CFontD2Ev
// MATCH 0x79cb5c _ZN5CFontD0Ev
// MATCH 0x79cbcc _ZNK5CFont12GetCharacterEjb
// MATCH 0x79cd98 _ZNK5CFont13GetDefinitionEv
// MATCH 0x79ce08 _ZNK5CFont13GetLineHeightEv
// MATCH 0x79cf0c _ZNK5CFont12HasCharacterEj
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/pixel_formats.h"
#include "../constants/empty_string.h"
#include "font.h"

CFont::CFont(const std::string &name, float scale, boost::shared_ptr<const SFontDefinition> definition, bool unknown40, const CColour &colour, float unknown48)
    : definition(definition), scale(scale), name(name), unknown40(unknown40), colour(colour), unknown48(unknown48), defaultCharacter(0) {}

CFont::~CFont() {}

const SFontCharacter CFont::GetCharacter(unsigned id, bool orDefault) const {
  boost::shared_ptr<const SFontDefinition> font = definition.lock();
  if (font) {
    std::map<unsigned, SFontCharacter>::const_iterator i = font->characters.find(id);
    if (i != font->characters.end()) return i->second;
  }
  if (orDefault && defaultCharacter != 0 && defaultCharacter != id) return GetCharacter(defaultCharacter, true);
  return SFontCharacter();
}

boost::shared_ptr<const SFontDefinition> CFont::GetDefinition() const { return definition.lock(); }

float CFont::GetLineHeight() const {
  boost::shared_ptr<const SFontDefinition> font = definition.lock();
  if (font) return CTextureManager::GetSpriteScale(font->pages[0]->quality) * (font->lineHeight * scale);
  return 0;
}

bool CFont::HasCharacter(unsigned id) const {
  boost::shared_ptr<const SFontDefinition> font = definition.lock();
  if (font) return font->characters.find(id) != font->characters.end();
  return false;
}
