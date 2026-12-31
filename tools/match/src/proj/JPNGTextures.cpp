// BTD5
// MATCH 0x8482a8 __cxx_global_array_dtor
// MATCH 0x8483cc __cxx_global_array_dtor.25
// MATCH 0x8484f0 _GLOBAL__sub_I_JPNGTextures.cpp
// MATCH 0x848770 _Z15LoadJPNGTextureP11CBaseFileIORKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEPiSA_Pj
//
// Pictures whose colours are a JPEG and whose alpha is a PNG, one after the other in a file, with their sizes at its end.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/pixel_formats.h"
#include "picture_readers.h"
#include <cstdlib>
#include <cstring>
#include "assert_reporter.h"

struct SRGB { byte r, g, b; };
struct SJPNGFooter {
  uint32 jpegSize;
  uint32 pngSize;  // +0x4
  uint32 unknown8[2];
};

byte *LoadJPNGTexture(CBaseFileIO *files, const std::string &path, int32 *width, int32 *height, uint32 *size) {
  IFile *file = files->OpenFile(path, files->assets, OPEN_READ);
  if (!file) {
    NKAssertReporter::Instance().Report("Graphics/Management/JPNG/JPNGTextures.cpp", __PRETTY_FUNCTION__, 0x3f,
                                        "Can't open JPNG '%s'.\n", path.c_str());
    return 0;
  }
  uint64_t length = file->GetSize();
  byte *data = new byte[length];
  file->ReadBytes(data, length);
  SJPNGFooter *footer = (SJPNGFooter *)&data[length - sizeof(SJPNGFooter)];
  uint32 jpegSize = footer->jpegSize;
  int32 alphaWidth, alphaHeight;
  byte *alpha = LoadPNGFromMemory(data + jpegSize, footer->pngSize, &alphaWidth, &alphaHeight);
  *width = alphaWidth;
  *height = alphaHeight;
  *width += *width % 4;
  *height += *height % 4;
  *size = *width * *height * 4;
  byte *pixels = (byte *)calloc(*size, 1);
  int32 colourWidth, colourHeight;
  uint32 colourSize;
  LoadJPEGTexture(data, jpegSize, &colourWidth, &colourHeight, &colourSize, pixels, *size);
  delete[] data;
  file->Close(IFile::SYNC);
  delete file;
  for (int y = *height - 1; y >= 0; --y) {
    for (int x = *width - 1; x >= 0; --x) {
      uint32 colour = 0;
      memcpy(&colour, &((SRGB *)pixels)[y * *width + x], 3);
      ((uint32 *)pixels)[y * *width + x] = colour;
    }
  }
  for (int y = alphaHeight - 1; y >= 0; --y) {
    for (int x = alphaWidth - 1; x >= 0; --x) ((byte *)&((uint32 *)pixels)[y * *width + x])[3] = alpha[y * alphaWidth + x];
  }
  free(alpha);
  return pixels;
}
