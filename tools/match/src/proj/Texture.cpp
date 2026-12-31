// BTD5
// NEAR  0x845f88 _ZN8CTextureC2Ev
// MATCH 0x845fe4 _ZN8CTextureD2Ev
// MATCH 0x846034 _ZN8CTextureD0Ev
// MATCH 0x846098 _ZN8CTexture8SetStateEi
// MATCH 0x8460b8 _Z14GetQualityNameRK15ETextureQuality
// MATCH 0x846174 _Z13GetFormatNameRK14ETextureFormat
// MATCH 0x846224 _Z9GetFormatRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x845d08 _GLOBAL__sub_I_Texture.cpp
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "texture.h"
#include <cstdlib>

CTexture::CTexture()
    : id(0x7fffffff), unknown10(0), name(""), unknown48(0), unknown50(0), pixels(0), unknown60(3), state(0), unknown68(0), unknown70(false),
      unknown72(false), unknown74(0), unknown78(1), unknown7c(1), shared(0) {}

CTexture::~CTexture() {
  if (pixels) {
    free(pixels);
    pixels = 0;
  }
}

void CTexture::SetState(int s) {
  state = s;
  if (state == 0 && shared) state = shared->state;
}

std::string GetQualityName(const ETextureQuality &quality) {
  switch (quality) {
  case QUALITY_LOW: return "Low";
  case QUALITY_HIGH: return "High";
  case QUALITY_TABLET: return "Tablet";
  case QUALITY_ULTRA: return "Ultra";
  default: return "Null";
  }
}

std::string GetFormatName(const ETextureFormat &format) {
  switch (format) {
  case FORMAT_PNG: return "png";
  case FORMAT_PVR: return "pvr";
  case FORMAT_JPG: return "jpg";
  case FORMAT_JPNG: return "jpng";
  case FORMAT_EMPTY: return "empty";
  default: return "";
  }
}

ETextureFormat GetFormat(const std::string &name) {
  if (name == "png") return FORMAT_PNG;
  if (name == "pvr") return FORMAT_PVR;
  if (name == "jpg") return FORMAT_JPG;
  if (name == "jpng") return FORMAT_JPNG;
  if (name == "empty") return FORMAT_EMPTY;
  return FORMAT_PNG;
}
