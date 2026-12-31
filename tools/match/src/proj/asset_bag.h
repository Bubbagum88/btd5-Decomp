// The pictures and fonts that a screen uses. CAssetBag, StartUsing and eAssetType are in the binary, the other names are ours.
#pragma once
#include <boost/thread/recursive_mutex.hpp>
#include <boost/unordered_map.hpp>
#include <string>
#include "texture_loader.h"

class CScreenSystems;
class CTextureManager;
class CFontManager;

class CAssetBag : public ITextureLoaderListener {
public:
  enum eAssetType { TEXTURE, FONT };
  // Of what is used from the start, and of what is loaded in between.
  enum eAssetState { RELEASED, LOADING, READY, FAILED };
  enum eExtraState { EXTRA_UNKNOWN, EXTRA_LOADING, EXTRA_READY, EXTRA_FAILED };
  typedef boost::unordered_map<std::string, eAssetState> States;
  typedef boost::unordered_map<std::string, eExtraState> ExtraStates;
  typedef boost::unordered_map<eAssetType, States> Assets;
  typedef boost::unordered_map<eAssetType, ExtraStates> Extras;

  CAssetBag(CScreenSystems *systems, const std::string &screen);  // 0x753b0c
  virtual ~CAssetBag();                            // 0x753ca0
  virtual void TextureEvent(eTextureLoaderEvent event, CTexture *texture);  // 0x7546f8

  void StartUsing(const eAssetType &type, const std::string &name);  // 0x753f34
  void StopUsing(const eAssetType &type, const std::string &name, bool forget);  // 0x7541ec
  void Reload(const eAssetType &type, const std::string &name);  // 0x754420
  void StopUsingAll();                             // 0x753d8c
  bool IsLoaded();                                 // 0x754600

private:
  CTextureManager *textures;                       // +0x8
  CTextureLoader *loader;                          // +0x10
  CFontManager *fonts;                             // +0x18
  Assets assets;                                   // +0x20
  std::string screen;                              // +0x50, for a log that this build doesn't write
  Extras extras;                                   // +0x68, nothing in this build adds one
  boost::recursive_mutex mutex;                    // +0x98
};
