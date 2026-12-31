// BTD5
// MATCH 0x79c514 __cxx_global_array_dtor
// MATCH 0x79c638 __cxx_global_array_dtor.23
// MATCH 0x38e9ec _ZN5boost10shared_ptrIK15SFontDefinitionED2Ev
// MATCH 0x3bf98c _ZNSt6__ndk16__treeINS_12__value_typeIjfEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE7destroyEPNS_11__tree_nodeIS2_PvEE
// MATCH 0x79cabc _ZN5boost8weak_ptrIK15SFontDefinitionED2Ev
// MATCH 0x3bf9c8 _ZNSt6__ndk13mapIjfNS_4lessIjEENS_9allocatorINS_4pairIKjfEEEEE6insertINS_20__map_const_iteratorINS_21__tree_const_iteratorINS_12__value_typeIjfEEPNS_11__tree_nodeISD_PvEElEEEEEEvT_SK_
// MATCH 0x3bfae8 _ZNSt6__ndk16__treeINS_12__value_typeIjfEENS_19__map_value_compareIjS2_NS_4lessIjEELb1EEENS_9allocatorIS2_EEE12__find_equalIjEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_SC_EElEERPNS_15__tree_end_nodeISE_EESF_RKT_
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
