// The readers of picture files. Each gives the pixels (malloc), null if the file cannot be read. The names of LoadPVRTexture,
// LoadPNGFromMemory and the arguments are ours, the others are in the error texts.
#pragma once
#include "file_io.h"
typedef uint8_t byte;
typedef int32_t int32;
typedef uint32_t uint32;
typedef const char *cstring;

byte *load_png(CBaseFileIO *files, cstring path, CFilePolicy &policy, int32 *width, int32 *height);  // 0x89f9b0
byte *LoadPNGFromMemory(byte *data, uint32 size, int32 *width, int32 *height);                       // 0x89fb14
byte *LoadPVRTexture(cstring path, int32 *width, int32 *height, int32 *type, uint32 *size);          // 0x849868
byte *LoadJPEGTexture(CBaseFileIO *files, const std::string &path, CFilePolicy &policy, int32 *width, int32 *height,
                      uint32 *size);                                                                 // 0x848c98
byte *LoadJPEGTexture(byte *data, uint32 length, int32 *width, int32 *height, uint32 *size, byte *pixels,
                      uint32 pixelsSize);                                                            // 0x849084
byte *LoadJPNGTexture(CBaseFileIO *files, const std::string &path, int32 *width, int32 *height, uint32 *size);  // 0x848770
