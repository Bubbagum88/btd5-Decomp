// BTD5
// MATCH 0x845ac0 __cxx_global_array_dtor
// MATCH 0x845be4 __cxx_global_array_dtor.23
// MATCH 0x845d08 _GLOBAL__sub_I_Texture.cpp
// MATCH 0x845f88 _ZN8CTextureC2Ev
// MATCH 0x845fe4 _ZN8CTextureD2Ev
// MATCH 0x846034 _ZN8CTextureD0Ev
// MATCH 0x846098 _ZN8CTexture5SetIdEi
// MATCH 0x8460b8 _Z14GetQualityNameRK12eTextureSize
// MATCH 0x846174 _Z13GetFormatNameRK12eTextureType
// MATCH 0x846224 _Z9GetFormatRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "texture.h"
#include <cstdlib>

CTexture::CTexture()
    : width(0), height(0), name(""), type(FORMAT_PNG), loading(0), unknown50(0), pixels(0), folder(3), id(0), size(0), keepsPixels(false),
      premultiply(false), wraps(0), pixelFormat(RGBA_8888), format(RGBA_8888), shared(0) {}

CTexture::~CTexture() {
  if (pixels) {
    free(pixels);
    pixels = 0;
  }
}

void CTexture::SetId(int i) {
  id = i;
  if (id == 0 && shared) id = shared->id;
}

std::string GetQualityName(const eTextureSize &quality) {
  switch (quality) {
  case QUALITY_LOW: return "Low";
  case QUALITY_HIGH: return "High";
  case QUALITY_TABLET: return "Tablet";
  case QUALITY_ULTRA: return "Ultra";
  default: return "Null";
  }
}

std::string GetFormatName(const eTextureType &format) {
  switch (format) {
  case FORMAT_PNG: return "png";
  case FORMAT_PVR: return "pvr";
  case FORMAT_JPG: return "jpg";
  case FORMAT_JPNG: return "jpng";
  case FORMAT_EMPTY: return "empty";
  default: return "";
  }
}

eTextureType GetFormat(const std::string &name) {
  if (name == "png") return FORMAT_PNG;
  if (name == "pvr") return FORMAT_PVR;
  if (name == "jpg") return FORMAT_JPG;
  if (name == "jpng") return FORMAT_JPNG;
  if (name == "empty") return FORMAT_EMPTY;
  return FORMAT_PNG;
}
