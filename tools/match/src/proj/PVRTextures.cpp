// BTD5
// MATCH 0x8493a0 __cxx_global_array_dtor
// MATCH 0x8494c4 __cxx_global_array_dtor.25
// MATCH 0x8495e8 _GLOBAL__sub_I_PVRTextures.cpp
// MATCH 0x849868 _Z14LoadPVRTexturePKcPiS1_S1_Pj
//
// PVR pictures. File, function and field names are ours, the header is the one of the PVR format, version 2.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "picture_readers.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct SPVRHeader {
  uint32 headerSize;
  uint32 height;    // +0x4
  uint32 width;     // +0x8
  uint32 mipmaps;   // +0xc
  uint32 flags;     // +0x10
  uint32 dataSize;  // +0x14
  uint32 bitsPerPixel, redMask, greenMask, blueMask, alphaMask, tag, surfaces;
};

enum ePVRType { PVRTC_2 = 0x18, PVRTC_4 = 0x19 };

void SwapBytes(byte *data, uint32 blockSize, uint32 blocks);  // 0x878b48

byte *LoadPVRTexture(cstring path, int32 *width, int32 *height, int32 *type, uint32 *size) {
  FILE *file = fopen(path, "rb");
  fseek(file, 0, SEEK_END);
  long length = ftell(file);
  rewind(file);
  byte *data = (byte *)malloc(length);
  fread(data, 1, length, file);
  fclose(file);
  SwapBytes(data, 32, 13);
  SPVRHeader *header = (SPVRHeader *)data;
  uint32 format = header->flags & 0xff;
  if (format != PVRTC_2 && format != PVRTC_4) return 0;
  uint32 dataSize = header->dataSize;
  uint32 shift = 3;
  if (format == PVRTC_4) shift = 2;
  uint32 w = header->width, h = header->height;
  *type = format;
  *width = w;
  *height = h;
  byte *pixels = 0;
  uint32 offset = 0;
  uint32 levelSize;
  if (dataSize) {
    do {
      uint32 across = w >> shift;
      uint32 down = h >> 2;
      if (across < 2) across = 2;
      if (down < 2) down = 2;
      levelSize = across * down * 8;
      pixels = (byte *)malloc(levelSize);
      memcpy(pixels, data + sizeof(SPVRHeader) + offset, levelSize);
      w = w >> 1 > 1 ? w >> 1 : 1;
      h = h >> 1 > 1 ? h >> 1 : 1;
      offset += levelSize;
    } while (offset < dataSize);
    *size = levelSize;
  }
  free(data);
  return pixels;
}
