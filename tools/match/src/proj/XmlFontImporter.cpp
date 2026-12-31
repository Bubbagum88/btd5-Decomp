// BTD5
// MATCH 0x880e40 __cxx_global_array_dtor
// MATCH 0x880f64 __cxx_global_array_dtor.23
// MATCH 0x7d7f14 _ZNK5ticpp4Base10FromStringIbEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_
// MATCH 0x883cb4 _ZNSt6__ndk16__treeINS_12__value_typeIj14SFontCharacterEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE12__find_equalIjEERPNS_16__tree_node_baseIPvEENS_21__tree_const_iteratorIS3_PNS_11__tree_nodeIS3_SD_EElEERPNS_15__tree_end_nodeISF_EESG_RKT_
// MATCH 0x7d8474 _ZNK5ticpp4Base10FromStringIfEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_
// MATCH 0x84aae0 _ZNK5ticpp7Element12GetAttributeIiEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_b
// MATCH 0x84e93c _ZNK5ticpp7Element12GetAttributeIfEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_b
// MATCH 0x881088 _GLOBAL__sub_I_XmlFontImporter.cpp
// MATCH 0x881308 _ZN16CXmlFontImporterC2EP15CTextureManager
// MATCH 0x881318 _ZN16CXmlFontImporterD2Ev
// MATCH 0x88131c _ZN16CXmlFontImporterD0Ev
// MATCH 0x881320 _ZNK16CXmlFontImporter9CanImportERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x8813b4 _ZN16CXmlFontImporter6ImportEP5IFileb
// MATCH 0x882af0 _ZNK5ticpp7Element12GetAttributeIjEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_b
// MATCH 0x882e2c _ZNK5ticpp7Element12GetAttributeIbEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_b
// MATCH 0x883168 _ZNSt6__ndk16vectorI9SFontPageNS_9allocatorIS1_EEED2Ev
// MATCH 0x8831e0 _ZN5boost11make_sharedIK15SFontDefinitionJRS1_EEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x8832e4 _ZN15SFontDefinitionD2Ev
// MATCH 0x883324 _ZNSt6__ndk16__treeINS_12__value_typeIj14SFontCharacterEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE7destroyEPNS_11__tree_nodeIS3_PvEE
// MATCH 0x88336c _ZNK5ticpp4Base10FromStringIjEEvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEEPT_
// MATCH 0x8836d4 _ZNSt6__ndk16vectorI9SFontPageNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
// MATCH 0x8838b0 _ZNSt6__ndk114__split_bufferI9SFontPageRNS_9allocatorIS1_EEED2Ev
// MATCH 0x883914 _ZN15SFontDefinitionC2ERKS_
// MATCH 0x883a84 _ZN5boost6detail18sp_counted_impl_pdIPK15SFontDefinitionNS0_13sp_ms_deleterIS3_EEED2Ev
// MATCH 0x883ad8 _ZN5boost6detail18sp_counted_impl_pdIPK15SFontDefinitionNS0_13sp_ms_deleterIS3_EEED0Ev
// MATCH 0x883b2c _ZN5boost6detail18sp_counted_impl_pdIPK15SFontDefinitionNS0_13sp_ms_deleterIS3_EEE7disposeEv
// MATCH 0x883b74 _ZN5boost6detail18sp_counted_impl_pdIPK15SFontDefinitionNS0_13sp_ms_deleterIS3_EEE11get_deleterERKSt9type_info
// MATCH 0x883b90 _ZN5boost6detail18sp_counted_impl_pdIPK15SFontDefinitionNS0_13sp_ms_deleterIS3_EEE19get_untyped_deleterEv
// MATCH 0x883b98 _ZNSt6__ndk16__treeINS_12__value_typeIj14SFontCharacterEENS_19__map_value_compareIjS3_NS_4lessIjEELb1EEENS_9allocatorIS3_EEE30__emplace_hint_unique_key_argsIjJRKNS_4pairIKjS2_EEEEENS_15__tree_iteratorIS3_PNS_11__tree_nodeIS3_PvEElEENS_21__tree_const_iteratorIS3_SL_lEERKT_DpOT0_
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "font.h"
#include <boost/make_shared.hpp>
#include <ticpp.h>
#include "assert_reporter.h"

struct SFontPage {
  int id;             // +0x0
  std::string file;   // +0x8
  CTexture *texture;  // +0x20
  Vec2 size;          // +0x28
};

CXmlFontImporter::CXmlFontImporter(CTextureManager *textures) : textures(textures) {}

CXmlFontImporter::~CXmlFontImporter() {}

bool CXmlFontImporter::CanImport(const std::string &path) const {
  size_t at = path.rfind(".fnt");
  return at != std::string::npos;
}

const boost::shared_ptr<const SFontDefinition> CXmlFontImporter::Import(IFile *const file, const bool sdf) {
  if (!file) {
    NKAssertReporter::Instance().Report("Graphics/Font/XmlFontImporter.cpp", __PRETTY_FUNCTION__, 50, "Can't import font file, handle is NULL");
    return boost::shared_ptr<const SFontDefinition>();
  }
  SFontDefinition definition;
  try {
    ticpp::Document document;
    std::string text;
    if (!file->ReadString(text)) {
      NKAssertReporter::Instance().Report("Graphics/Font/XmlFontImporter.cpp", __PRETTY_FUNCTION__, 63, "Couldn't read contents of file '%s'", file->GetPath().c_str());
      return boost::shared_ptr<const SFontDefinition>();
    }
    document.Parse(text, true, TIXML_ENCODING_UNKNOWN);
    ticpp::Element *font = document.FirstChildElement("font");
    ticpp::Element *info = font->FirstChildElement("info");
    ticpp::Element *common = font->FirstChildElement("common");
    std::string face;
    Vec2 size(1, 1);
    info->GetAttribute("face", &face);
    info->GetAttribute("size", &definition.size);
    if (info->HasAttribute("sdf")) info->GetAttribute("sdf", &definition.sdf);
    common->GetAttribute("lineHeight", &definition.lineHeight);
    common->GetAttributeOrDefault("yoffsetAdjust", &definition.yoffsetAdjust, 0.0f);
    common->GetAttributeOrDefault("xadvanceAdjust", &definition.xadvanceAdjust, 0.0f);
    common->GetAttribute("scaleW", &size.x);
    common->GetAttribute("scaleH", &size.y);

    ticpp::Element *pageList = font->FirstChildElement("pages");
    std::vector<SFontPage> pages;
    for (ticpp::Element *page = pageList->FirstChildElement("page", false); page; page = page->NextSiblingElement("page", false)) {
      SFontPage p;
      page->GetAttribute("id", &p.id);
      page->GetAttribute("file", &p.file);
      eTextureType format = GetFormat(p.file.substr(p.file.rfind(".") + 1));
      p.file = p.file.substr(0, p.file.rfind("."));
      p.texture = textures->AddTexture("Assets/Fonts/", p.file, format, false);
      if (sdf) p.texture->format = GA_88_PreMult;
      p.size = size;
      pages.push_back(p);
      definition.pages.push_back(p.texture);
    }

    ticpp::Element *characterList = font->FirstChildElement("chars");
    for (ticpp::Element *character = characterList->FirstChildElement("char", false); character; character = character->NextSiblingElement("char", false)) {
      unsigned id = 0;
      character->GetAttribute("id", &id);
      SFontCharacter &c = definition.characters[id];
      c.id = id;
      character->GetAttribute("x", &c.at.x);
      character->GetAttribute("y", &c.at.y);
      character->GetAttribute("width", &c.size.x);
      character->GetAttribute("height", &c.size.y);
      character->GetAttribute("xoffset", &c.offset.x);
      character->GetAttribute("yoffset", &c.offset.y);
      character->GetAttribute("xadvance", &c.xadvance);
      c.offset.y += definition.yoffsetAdjust;
      c.xadvance += definition.xadvanceAdjust;
      const Vec2 &size = pages[0].size;
      float left = c.at.x / size.x, right = (c.at.x + c.size.x) / size.x;
      float top = c.at.y / size.y, bottom = (c.at.y + c.size.y) / size.y;
      c.corners[0] = Vec2(left, top);
      c.corners[1] = Vec2(left, bottom);
      c.corners[2] = Vec2(right, top);
      c.corners[3] = Vec2(right, bottom);
    }

    if (ticpp::Element *kernings = font->FirstChildElement("kernings", false)) {
      for (ticpp::Element *kerning = kernings->FirstChildElement("kerning", false); kerning; kerning = kerning->NextSiblingElement("kerning", false)) {
        unsigned first = 0, second = 0;
        float amount = 0;
        kerning->GetAttribute("first", &first);
        kerning->GetAttribute("second", &second);
        kerning->GetAttribute("amount", &amount);
        std::map<unsigned, SFontCharacter>::iterator i = definition.characters.find(second);
        if (i != definition.characters.end()) i->second.kerning[first] = amount;
      }
    }

    definition.characters[0xa0] = definition.characters[' '];
    definition.characters[0x3000] = definition.characters[' '];
  } catch (ticpp::Exception &e) {
    NKAssertReporter::Instance().Report("Graphics/Font/XmlFontImporter.cpp", __PRETTY_FUNCTION__, 175, "Failed to parse font XML:");
    NKAssertReporter::Instance().Report("Graphics/Font/XmlFontImporter.cpp", __PRETTY_FUNCTION__, 176, e.m_details.c_str());
    return boost::shared_ptr<const SFontDefinition>();
  }
  return boost::make_shared<const SFontDefinition>(definition);
}
