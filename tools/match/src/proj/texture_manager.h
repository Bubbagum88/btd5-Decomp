// The pictures of the game and the sprites in them. CTextureManager, SAnimationInfo, SCompoundSprite, eTextureLoadMethod
// and the functions that are in an error text are in the binary, the other names are ours.
#pragma once
#include <boost/thread/recursive_mutex.hpp>
#include <boost/unordered_map.hpp>
#include <string>
#include <vector>
#include "file_io.h"
#include "renderable.h"
#include "texture.h"

class CTextureLoader;
struct SCompoundSprite;

namespace ticpp {
class Document;
class Element;
}

enum eTextureLoadMethod { LOAD_IN_THREAD, LOAD_NOW };

struct SAnimationFrame {
  SAnimationFrame(float length, SSpriteInfo *sprite) : length(length), sprite(sprite) {}
  float length;
  SSpriteInfo *sprite;  // +0x8
};

struct SAnimationInfo {
  SAnimationInfo() : name("NoName"), loop(false), length(0) {}
  std::string name;
  std::vector<SAnimationFrame *> frames;  // +0x18
  bool loop;                              // +0x30
  float length;                           // +0x34
};

class CTextureManager {
public:
  struct STextureEntry {
    STextureEntry(eTextureSize size) : size(size), isLoaded(false), texture(0), uses(0) {}
    eTextureSize size;
    bool isLoaded;      // +0x4
    CTexture *texture;  // +0x8
    int uses;           // +0x10
  };
  typedef boost::unordered_map<std::string, STextureEntry *> Textures;
  typedef boost::unordered_map<std::string, SSpriteInfo *> Sprites;
  typedef boost::unordered_map<std::string, SAnimationInfo *> Animations;

  CTextureLoader *GetLoader() { return loader; }
  CTextureManager(CTextureLoader *loader, CBaseFileIO *files);  // 0x849e94
  void Process(const double &time);                             // 0x84a1a0, the time isn't used
  CTexture *AddTexture(const std::string &folder, const std::string &name, const eTextureType &type, bool premultiply);  // 0x84aac8
  CTexture *AddTexture(const std::string &folder, const std::string &name, const std::string &file, const eTextureType &type,
                       bool premultiply, CFilePolicy &policy);  // 0x84da70
  STextureEntry *FindTexture(const std::string &name);          // 0x84d724
  CTexture *GetTexture(const std::string &name);                // 0x84d848
  bool IsLoaded(const std::string &name);                       // 0x84e398
  int GetUses(const std::string &name);                         // 0x84e3b8
  void LoadTexture(const std::string &name, eTextureLoadMethod method);  // 0x84e3e4
  bool Unload(const std::string &name);                         // 0x84e534
  int Retain(const std::string &name, const std::string &user);                          // 0x84e708
  int Release(const std::string &name, const std::string &user);                         // 0x84e75c
  bool LoadIfNeeded(const std::string &name);                   // 0x84e7bc
  bool HasTexture(const std::string &name);                     // 0x84e838
  static float GetSpriteScale(eTextureSize size);               // 0x84ec78
  SSpriteInfo *GetSpriteInfoPtr(const std::string &texture, const std::string &sprite);  // 0x84f148
  bool HasSprite(const std::string &texture, const std::string &sprite);                 // 0x84f9f4
  SCompoundSprite *GetCompoundPtr(const std::string &name, bool report);                 // 0x84fb38
  static eTextureSize GetQuality();                             // 0x84fc9c
  // Loads a sprite made of parts from a JSON file.
  SCompoundSprite *GetCompoundSprite(const std::string &folder, const std::string &file, bool keep);  // 0x84ffd4
  bool LoadTextureXMLFile(const std::string &path, bool compact);                       // 0x8501c0
  bool LoadTextureXMLFile(const std::string &path, CFilePolicy &policy, bool compact);  // 0x8501d0
  void SetUnknown();                                            // 0x85144c
  void ClearUnknown();                                          // 0x851458

  friend class CNewsFeed;

private:
  void PrepareTextures(const std::string &folder, ticpp::Element *element);     // 0x84a1c8
  SSpriteInfo *ParseCell(ticpp::Element *element, eTextureSize size);           // 0x84ae1c
  void AddSpriteInfoStruct(const std::string &texture, const std::string &name, SSpriteInfo *info);      // 0x84b734
  SAnimationInfo *ParseAnimation(ticpp::Element *element, int unused, CTexture *texture);                 // 0x84b9f8
  void AddAnimationStruct(const std::string &texture, const std::string &name, SAnimationInfo *info);    // 0x84cf14
  void PrepareSpriteInfo(const std::string &folder, ticpp::Element *element);   // 0x84d110
  CTexture *CreateTexture(const std::string &name, const std::string &path, CFilePolicy &policy, eTextureType type,
                          eTextureSize size, bool premultiply);                 // 0x84d860
  eTextureSize FindSize(const std::string &folder, const std::string &file, eTextureType type, CFilePolicy &policy);  // 0x84dfec
  SAnimationFrame *ParseFrame(ticpp::Element *element, eTextureSize size);      // 0x84ecd4
  void AddCompoundStruct(const std::string &name, SCompoundSprite *info, bool report);  // 0x84efd4
  eTextureSize FindXmlSize(const std::string &folder, const std::string &file, CFilePolicy &policy);     // 0x84fcf4
  void ParseSpriteXmlDoc(std::string &folder, ticpp::Document &document, bool compact);  // 0x850460

  CTextureLoader *loader;
  CTexture *shared;                                               // +0x8
  Textures textures;                                              // +0x10
  boost::unordered_map<std::string, Sprites *> sprites;           // +0x40, by texture
  boost::unordered_map<std::string, Animations *> animations;     // +0x70, by texture
  boost::unordered_map<std::string, SCompoundSprite *> compounds; // +0xa0
  Textures loaded;                                                // +0xd0
  int flipX, flipY;                                               // +0x100, what a cell without a value has
  int textureWidth, textureHeight;                                // +0x108
  Vec2 offset;                                                    // +0x110
  CBaseFileIO *files;                                             // +0x118

public:
  boost::recursive_mutex mutex;                                   // +0x120

private:
  boost::recursive_mutex compoundMutex;                           // +0x148
  bool unknown170;
};
