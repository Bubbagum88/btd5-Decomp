// A font: one picture per page and a table of characters. Member names come from the .fnt attributes, the rest is ours.
#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include "colour.h"
#include "texture.h"
#include "vec2.h"

struct SFontCharacter {
  SFontCharacter() : id(0), xadvance(0) {}
  unsigned id;                        // +0x0
  Vec2 at, size;                      // +0x4, in the picture, in points of it
  Vec2 offset;                        // +0x14
  float xadvance;                     // +0x1c
  Vec2 corners[4];                    // +0x20, in the picture, from 0 to 1
  std::map<unsigned, float> kerning;  // +0x40, by the character before it

  float GetKerning(unsigned previous) const {
    std::map<unsigned, float>::const_iterator i = kerning.find(previous);
    return i != kerning.end() ? i->second : 0.0f;
  }
};

struct SFontDefinition {
  SFontDefinition() : sdf(false) {}
  std::vector<CTexture *> pages;                  // +0x0
  std::map<unsigned, SFontCharacter> characters;  // +0x18
  std::string face;                               // +0x30
  unsigned size;                                  // +0x48
  float lineHeight, yoffsetAdjust, xadvanceAdjust;  // +0x4c
  bool sdf;                                       // +0x58
};

class CFont : public CCounted {
public:
  CFont(const std::string &name, float scale, boost::shared_ptr<const SFontDefinition> definition, bool unknown40, const CColour &colour, float unknown48);  // 0x79c9e4
  virtual ~CFont();                               // 0x79caf8
  const SFontCharacter GetCharacter(unsigned id, bool orDefault) const;  // 0x79cbcc
  boost::shared_ptr<const SFontDefinition> GetDefinition() const;        // 0x79cd98
  void SetDefinition(boost::shared_ptr<const SFontDefinition> d) { definition = d; }
  void SetUnknown40(const bool &u) { unknown40 = u; }
  void SetScale(const float &s) { scale = s; }
  void SetUnknown48(const float &u) { unknown48 = u; }
  bool IsSdf() const { return GetDefinition()->sdf; }
  float GetLineHeight() const;                    // 0x79ce08
  bool HasCharacter(unsigned id) const;           // 0x79cf0c

  boost::weak_ptr<const SFontDefinition> definition;  // +0x10
  float scale;                                    // +0x20
  std::string name;                               // +0x28
  bool unknown40;
  CColour colour;                                 // +0x44
  float unknown48;
  unsigned defaultCharacter;                      // +0x4c
};

// A line of the font list.
struct SLocalisedFontInfo {
  std::string name;   // +0x0
  std::string file;   // +0x18
  float scale;        // +0x30
  bool sdf;           // +0x34
  bool unknown35, unknown36;
  CColour colour;     // +0x38
  float unknown3c;
};

class IFile {
public:
  virtual ~IFile();
  virtual void unknown2();
  virtual const std::string &GetPath() const;   // +0x18
  virtual void unknown4();
  virtual void unknown5();
  virtual void unknown6();
  virtual bool Read(std::string &text);         // +0x38
};

class CFilePolicy {
  char unknown0[8];
};

enum eFileOpenMode { OPEN_READ = 1 };

class CBaseFileIO {
public:
  IFile *OpenFile(const std::string &path, const CFilePolicy &policy, eFileOpenMode mode);  // 0x75934c
  bool FileExists(const std::string &path, const CFilePolicy &policy);                      // 0x7598e8

  char unknown0[0x20];
  CFilePolicy assets;    // +0x20
};

class CTextureManager {
public:
  static float GetSpriteScale(ETextureQuality quality);  // 0x84ec78
  static ETextureQuality GetQuality();                   // 0x84fc9c
  CTexture *AddTexture(const std::string &folder, const std::string &name, const ETextureFormat &format, int unknown);  // 0x84aac8
  bool IsLoaded(const std::string &name);                // 0x84e398
  int GetUses(const std::string &name);                  // 0x84e3b8
};

// Reads a font file. Class name is ours, CXmlFontImporter's is not.
class IFontImporter {
public:
  virtual ~IFontImporter() {}
  virtual bool CanImport(const std::string &path) const = 0;
  virtual const boost::shared_ptr<const SFontDefinition> Import(IFile *const file, const bool sdf) = 0;
};

class CXmlFontImporter : public IFontImporter {
public:
  CXmlFontImporter(CTextureManager *textures);     // 0x881308
  virtual ~CXmlFontImporter();
  virtual bool CanImport(const std::string &path) const;   // 0x881320
  virtual const boost::shared_ptr<const SFontDefinition> Import(IFile *const file, const bool sdf);  // 0x8813b4

  CTextureManager *textures;
};

class CFontManager {
public:
  CFontManager(CTextureManager *textures, CBaseFileIO *files);        // 0x79d4f4
  ~CFontManager();
  const boost::shared_ptr<CFont> GetFont(const std::string &name) const;       // 0x79daa8
  void SetFonts(const std::vector<SLocalisedFontInfo> &fonts);                 // 0x79db38
  const boost::shared_ptr<CFont> AddFont(const SLocalisedFontInfo &info);      // 0x79dcc4
  const boost::shared_ptr<CFont> UpdateFont(const SLocalisedFontInfo &info);   // 0x79deb8
  int Release(const std::string &name);           // 0x79e2d4
  void UnloadUnused();                            // 0x79e41c
  int Retain(const std::string &name);            // 0x79e78c
  std::string GetTextureName(boost::shared_ptr<CFont> font) const;            // 0x79e978
  bool LoadIfNeeded(const std::string &name);     // 0x79ea3c
  std::string GetTextureName(const std::string &name) const;                   // 0x79ec3c
private:
  void AddImporter(boost::shared_ptr<IFontImporter> importer) {
    if (std::find(importers.begin(), importers.end(), importer) == importers.end()) importers.push_back(importer);
  }
  const boost::shared_ptr<const SFontDefinition> ImportFontDefinition(const std::string &file, const bool sdf);  // 0x79ed40

  std::vector<boost::shared_ptr<IFontImporter> > importers;                    // +0x0
  std::map<std::string, boost::shared_ptr<const SFontDefinition> > definitions;  // +0x18
  std::map<std::string, boost::shared_ptr<CFont> > fonts;                      // +0x30
  CTextureManager *textures;                      // +0x48
  CBaseFileIO *files;                             // +0x50
  bool unknown58;                                 // +0x58, characters a font does not have are drawn as kMissingCharacter
};
