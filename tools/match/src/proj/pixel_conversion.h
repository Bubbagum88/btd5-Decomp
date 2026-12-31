// Turns pictures from one pixel format into another. PIXEL_CONVERSION, ConvertPixels and ePixelFormat are in the binary, the values of
// the enum follow the table of format names in ../constants/pixel_formats.h.
#pragma once
#include <stdint.h>

typedef uint8_t byte;
typedef uint32_t uint32;

enum ePixelFormat { PIXEL_NULL, RGBA_8888, RGBA_4444, RGBA_5551, RGB_888, RGB_565, GA_88, GA_88_PreMult };

namespace PIXEL_CONVERSION {
byte *ConvertPixels(void *pixels, ePixelFormat from, ePixelFormat to, uint32 width, uint32 height);  // 0x821858
void ToGreyAlpha(void *from, void *to, uint32 width, uint32 height, bool premultiply);               // 0x821c30
}
