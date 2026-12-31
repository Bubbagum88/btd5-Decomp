// A picture for the graphics card. CTexture is in the binary, the rest of the names is ours.
#pragma once
#include <string>
#include "pixel_conversion.h"

enum eTextureSize { QUALITY_NONE, QUALITY_LOW, QUALITY_HIGH, QUALITY_TABLET, QUALITY_ULTRA };
enum eTextureType { FORMAT_PNG, FORMAT_PVR, FORMAT_JPG, FORMAT_JPNG, FORMAT_EMPTY };

std::string GetQualityName(const eTextureSize &quality);   // 0x8460b8
std::string GetFormatName(const eTextureType &format);      // 0x846174
eTextureType GetFormat(const std::string &name);            // 0x846224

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
  void SetPremultiply(bool b) { premultiply = b; }
  void SetName(std::string n) { name = n; }
  void SetPath(std::string p) { path = p; }
  void SetId(int id);                 // 0x846098, a texture without an id of its own takes the one of `shared`

  int unknownc;
  uint32 width, height;               // +0x10
  std::string name;                   // +0x18
  std::string path;                   // +0x30
  int type;                           // +0x48, eTextureType
  int loading;                        // +0x4c, 1: waits, 2: loaded, 3: at the card, 4: failed, 5: removed
  size_t unknown50;
  void *pixels;                       // +0x58
  int folder;                         // +0x60, eFileFolder
  int id;                             // +0x64, in OpenGL
  unsigned size;                      // +0x68, bytes of the pixels
  eTextureSize quality;            // +0x6c
  bool keepsPixels, unknown71;        // +0x70
  bool premultiply;                   // +0x72
  int wraps;                          // +0x74
  ePixelFormat pixelFormat;           // +0x78, of the pixels
  ePixelFormat format;                // +0x7c, that the card gets
  CTexture *shared;                   // +0x80
};
