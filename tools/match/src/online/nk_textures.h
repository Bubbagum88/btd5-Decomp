// What the online service uses of the picture code (src/proj/texture_manager.h, src/proj/texture.h).
#pragma once
#include <string>

class CFilePolicy;
class CTexture;
enum eTextureSize { QUALITY_NONE, QUALITY_LOW, QUALITY_HIGH, QUALITY_TABLET, QUALITY_ULTRA };
enum eTextureType { FORMAT_PNG, FORMAT_PVR, FORMAT_JPG, FORMAT_JPNG, FORMAT_EMPTY };
std::string GetQualityName(const eTextureSize &quality);  // 0x8460b8
eTextureType GetFormat(const std::string &name);          // 0x846224

class CTextureManager {
public:
  static eTextureSize GetQuality();  // 0x84fc9c
  CTexture *CreateTexture(const std::string &name, const std::string &path, CFilePolicy &policy, eTextureType type, eTextureSize size,
                          bool premultiply);  // 0x84d860
};
