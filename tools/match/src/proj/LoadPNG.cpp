// BTD5
// MATCH 0x89f378 __cxx_global_array_dtor
// MATCH 0x89f49c _GLOBAL__sub_I_LoadPNG.cpp
// MATCH 0x89f5fc _Z14png_error_funcP14png_struct_defPKc
// MATCH 0x89f630 _Z13png_read_funcP14png_struct_defPhm
// MATCH 0x89f660 _Z7ReadPNGP5IFilePiS1_bbb
// MATCH 0x89f9b0 _Z8load_pngP11CBaseFileIOPKcR11CFilePolicyPiS5_
// MATCH 0x89fb14 _Z17LoadPNGFromMemoryPhjPiS0_
// MATCH 0x89fb54 _ZN13PNG_In_MemoryD0Ev
// MATCH 0x89fb58 _ZN13PNG_In_Memory5CloseEN5IFile19eWriteSyncBehaviourE
// MATCH 0x89fb5c _ZNK13PNG_In_Memory7GetPathEv
// MATCH 0x89fbd0 _ZNK13PNG_In_Memory7GetSizeEv
// MATCH 0x89fbd8 _ZN13PNG_In_Memory11SetPositionEm
// MATCH 0x89fbe0 _ZNK13PNG_In_Memory11GetPositionEv
// MATCH 0x89fbe8 _ZN13PNG_In_Memory10ReadStringERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x89fbf0 _ZN13PNG_In_Memory20ReadStringWithResultERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x89fc0c _ZN13PNG_In_Memory9ReadBytesEPhm
// MATCH 0x89fc50 _ZN13PNG_In_Memory19ReadBytesWithResultEPhm
// MATCH 0x89fc6c _ZN13PNG_In_Memory11WriteStringERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN5IFile19eWriteSyncBehaviourE
// MATCH 0x89fc74 _ZN13PNG_In_Memory21WriteStringWithResultERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN5IFile19eWriteSyncBehaviourE
// MATCH 0x89fc90 _ZN13PNG_In_Memory10WriteBytesEPhmN5IFile19eWriteSyncBehaviourE
// MATCH 0x89fc98 _ZN13PNG_In_Memory20WriteBytesWithResultEPhmN5IFile19eWriteSyncBehaviourE
// MATCH 0x89fcb4 _ZN5IFileD2Ev
//
// PNG pictures, with libpng 1.6.17. PNG_In_Memory, png_error_func and load_png are in the binary, the other names are ours.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "picture_readers.h"
#include <cstdlib>
#include <cstring>
#include "assert_reporter.h"
#include <png.h>

void png_error_func(png_struct *png, cstring message) {
  NKAssertReporter::Instance().Report("ThirdParty/libpng/load_png.cpp", __PRETTY_FUNCTION__, 0xb, "%s", message);
}

void png_read_func(png_struct *png, byte *data, size_t length) {
  ((IFile *)png_get_io_ptr(png))->ReadBytes(data, length);
}

byte *ReadPNG(IFile *file, int32 *width, int32 *height, bool greyToColour, bool addAlpha, bool topFirst) {
  byte signature[8];
  file->ReadBytes(signature, 8);
  png_struct *png = png_create_read_struct(PNG_LIBPNG_VER_STRING, 0, (png_error_ptr)png_error_func, (png_error_ptr)png_error_func);
  png_info *info = png_create_info_struct(png);
  png_info *endInfo = png_create_info_struct(png);
  png_set_read_fn(png, file, png_read_func);
  png_set_sig_bytes(png, 8);
  png_read_info(png, info);
  *width = png_get_image_width(png, info);
  *height = png_get_image_height(png, info);
  byte depth = png_get_bit_depth(png, info);
  byte type = png_get_color_type(png, info);
  if (type == PNG_COLOR_TYPE_GRAY && depth < 8) png_set_expand_gray_1_2_4_to_8(png);
  else {
    if (depth == 16) png_set_strip_16(png);
    if (type == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
  }
  if (greyToColour && (type == PNG_COLOR_TYPE_GRAY || type == PNG_COLOR_TYPE_GRAY_ALPHA)) png_set_gray_to_rgb(png);
  if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
  else if (addAlpha) png_set_filler(png, 0xff, PNG_FILLER_AFTER);
  png_read_update_info(png, info);
  uint32 rowSize = png_get_rowbytes(png, info);
  byte *pixels = (byte *)malloc((uint32)(*height * rowSize));
  byte **rows = (byte **)malloc(*height * sizeof(byte *));
  int32 h = *height;
  if (topFirst) {
    for (int32 i = 0; i < h; ++i) rows[i] = pixels + i * rowSize;
  } else {
    for (int32 i = 0; i < h; ++i) rows[i] = pixels + (h - i - 1) * rowSize;
  }
  png_read_image(png, rows);
  free(rows);
  png_destroy_read_struct(&png, &info, &endInfo);
  return pixels;
}

byte *load_png(CBaseFileIO *files, cstring path, CFilePolicy &policy, int32 *width, int32 *height) {
  IFile *file = files->OpenFile(path, policy, OPEN_READ);
  if (!file) {
    NKAssertReporter::Instance().Report("ThirdParty/libpng/load_png.cpp", __PRETTY_FUNCTION__, 0x7a,
                                        "Couldn't load PNG file (%s)", path);
    return 0;
  }
  byte *pixels = ReadPNG(file, width, height, true, true, true);
  delete file;
  return pixels;
}

class PNG_In_Memory : public IFile {
public:
  PNG_In_Memory(byte *data, uint32 size) : data(data), size(size), position(0) {}
  virtual void Close(eWriteSyncBehaviour sync) {}                                                        // 0x89fb58
  virtual const std::string &GetPath() const {                                                           // 0x89fb5c
    static std::string path;
    return path;
  }
  virtual uint64_t GetSize() const { return 0; }                                                         // 0x89fbd0
  virtual void SetPosition(uint64_t p) { position = p; }                                                 // 0x89fbd8
  virtual uint64_t GetPosition() const { return position; }                                              // 0x89fbe0
  virtual bool ReadString(std::string &text) { return false; }                                           // 0x89fbe8
  virtual SFileIOResult ReadStringWithResult(std::string &text) { return SFileIOResult(); }              // 0x89fbf0
  virtual uint64_t ReadBytes(uint8_t *const buffer, const uint64_t length) {                             // 0x89fc0c
    memcpy(buffer, data + position, length);
    position += length;
    return length;
  }
  virtual SFileIOResult ReadBytesWithResult(uint8_t *const buffer, const uint64_t length) { return SFileIOResult(); }  // 0x89fc50
  virtual bool WriteString(const std::string &text, eWriteSyncBehaviour sync) { return false; }          // 0x89fc6c
  virtual SFileIOResult WriteStringWithResult(const std::string &text, eWriteSyncBehaviour sync) { return SFileIOResult(); }  // 0x89fc74
  virtual uint64_t WriteBytes(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync) { return 0; }  // 0x89fc90
  virtual SFileIOResult WriteBytesWithResult(uint8_t *const data, const uint64_t length, eWriteSyncBehaviour sync) {  // 0x89fc98
    return SFileIOResult();
  }

private:
  byte *data;         // +0x8
  uint32 size;        // +0x10
  uint64_t position;  // +0x18
};

byte *LoadPNGFromMemory(byte *data, uint32 size, int32 *width, int32 *height) {
  PNG_In_Memory file(data, size);
  return ReadPNG(&file, width, height, false, false, true);
}
