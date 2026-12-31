// BTD5
// MATCH 0x8213b0 __cxx_global_array_dtor
// MATCH 0x8214d4 __cxx_global_array_dtor.23
// MATCH 0x8215f8 _GLOBAL__sub_I_PixelConversion.cpp
// MATCH 0x821858 _ZN16PIXEL_CONVERSION13ConvertPixelsEPv12ePixelFormatS1_jj
// MATCH 0x821c30 _ZN16PIXEL_CONVERSION11ToGreyAlphaEPvS0_jjb
#include <stdlib.h>
#include <string.h>
#include <boost/system/error_code.hpp>
#include "../constants/pixel_formats.h"
#include "../constants/log_channels.h"
#include "assert_reporter.h"
#include "pixel_conversion.h"

#define REPORT(line, ...) \
  NKAssertReporter::Instance().Report("Utilities/Images/PixelConversion.cpp", __PRETTY_FUNCTION__, line, __VA_ARGS__)

typedef uint16_t uint16;

namespace PIXEL_CONVERSION {
// Rows have an even number of pixels for OpenGL. A picture with an odd width gets a second copy of the first pixel, one pixel off per
// row because the row's real length isn't used.
template <class T> static inline void FillPadding(T *to, uint32 width, uint32 height) {
  if (width & 1) {
    for (uint32 y = 0; y < height; ++y) to[y * width + 1] = to[y * width];
  }
}

static inline uint16 *To565(const byte *from, uint32 width, uint32 height) {
  uint16 *to = (uint16 *)new byte[width * height * 2];
  uint32 out = 0, in = 0;
  for (uint32 y = 0; y < height; ++y) {
    for (uint32 x = 0; x < width; ++x) {
      to[out] = ((from[in] & 0xf8) << 8) | ((from[in + 1] & 0xfc) << 3) | (from[in + 2] >> 3);
      in += 4;
      ++out;
    }
    out += width & 1;
  }
  FillPadding(to, width, height);
  return to;
}

static inline uint16 *To4444(const byte *from, uint32 width, uint32 height) {
  uint16 *to = (uint16 *)new byte[width * height * 2];
  uint32 out = 0, in = 0;
  for (uint32 y = 0; y < height; ++y) {
    for (uint32 x = 0; x < width; ++x) {
      to[out] = ((from[in] & 0xf0) << 8) | ((from[in + 1] & 0xf0) << 4) | (from[in + 2] & 0xf0) | (from[in + 3] >> 4);
      in += 4;
      ++out;
    }
    out += width & 1;
  }
  FillPadding(to, width, height);
  return to;
}

byte *ConvertPixels(void *pixels, ePixelFormat from, ePixelFormat to, uint32 width, uint32 height) {
  switch (from) {
    case RGB_888:
      switch (to) {
        case RGB_565: {
          const byte *source = (const byte *)pixels;
          const uint32 count = width * height;
          uint16 *result = (uint16 *)malloc(count * 2);
          for (uint32 i = 0; i < count; ++i)
            result[i] = ((source[i * 3] & 0xf8) << 8) | ((source[i * 3 + 1] & 0xfc) << 3) | (source[i * 3 + 2] >> 3);
          return (byte *)result;
        }
        default: REPORT(0x2b, "Unhandled source pixel format: %d.", from); return 0;
      }
    case RGBA_8888:
      switch (to) {
        case RGB_565: return (byte *)To565((const byte *)pixels, width, height);
        case RGBA_4444: return (byte *)To4444((const byte *)pixels, width, height);
        case GA_88:
        case GA_88_PreMult: {
          byte *result = new byte[width * height * 2];
          ToGreyAlpha(pixels, result, width, height, to == GA_88_PreMult);
          return result;
        }
        default: REPORT(0x51, "Unhandled source pixel format: %d.", from); return 0;
      }
    default: REPORT(0x5a, "Unhandled source pixel format: %d.", from); return 0;
  }
}

void ToGreyAlpha(void *source, void *target, uint32 width, uint32 height, bool premultiply) {
  const byte *from = (const byte *)source;
  byte *to = (byte *)target;
  uint32 out = 0, in = 0;
  for (uint32 y = 0; y < height; ++y) {
    for (uint32 x = 0; x < width; ++x) {
      uint16 grey = (from[in] + from[in + 1] + from[in + 2]) / 3;
      if (premultiply) grey = (uint16)(grey * from[in + 3]) / 255;
      to[out] = grey;
      to[out + 1] = from[in + 3];
      in += 4;
      out += 2;
    }
    out += width & 1;
  }
  if (width & 1) {
    uint32 at = 1;
    for (size_t y = 0; y < height; ++y) {
      to[at] = to[at - 1];
      at += width;
    }
  }
}
}
