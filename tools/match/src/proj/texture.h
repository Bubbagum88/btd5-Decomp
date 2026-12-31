// A picture for the graphics card. CTexture is in the binary, the rest of the names is ours.
#pragma once
#include <string>

enum ETextureQuality { QUALITY_NONE, QUALITY_LOW, QUALITY_HIGH, QUALITY_TABLET, QUALITY_ULTRA };
enum ETextureFormat { FORMAT_PNG, FORMAT_PVR, FORMAT_JPG, FORMAT_JPNG, FORMAT_EMPTY };

std::string GetQualityName(const ETextureQuality &quality);   // 0x8460b8
std::string GetFormatName(const ETextureFormat &format);      // 0x846174
ETextureFormat GetFormat(const std::string &name);            // 0x846224

// Something loaded while it is used.
class CCounted {
public:
  CCounted() : uses(0x7fffffff) {}
  virtual ~CCounted() {}
  bool IsUnused() const { return uses == 0x7fffffff || uses <= 0; }
  int Retain() {
    if (uses == 0x7fffffff)
      uses = 1;
    else
      uses++;
    return uses;
  }
  int Release() {
    uses = uses == 0x7fffffff ? uses : uses > 0 ? uses - 1 : 0;
    return uses;
  }
  int uses;                            // +0x8, 0x7fffffff: never used
};

class CTexture : public CCounted {
public:
  CTexture();                         // 0x845f88
  virtual ~CTexture();                // 0x845fe4
  void SetState(int state);           // 0x846098, a texture without a state of its own takes the one of `shared`

  void *unknown10;
  std::string name;                   // +0x18
  std::string unknown30;
  size_t unknown48, unknown50;
  void *pixels;                       // +0x58
  int unknown60;
  int state;                          // +0x64
  int unknown68;
  ETextureQuality quality;            // +0x6c
  bool unknown70, unknown71, unknown72;
  int unknown74, unknown78, unknown7c;
  CTexture *shared;                   // +0x80
};
