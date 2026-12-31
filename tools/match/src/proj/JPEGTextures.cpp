// BTD5
// MATCH 0x848a14 __cxx_global_array_dtor
// MATCH 0x848b38 _GLOBAL__sub_I_JPEGTextures.cpp
// MATCH 0x848c98 _Z15LoadJPEGTextureP11CBaseFileIORKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEER11CFilePolicyPiSC_Pj
// MATCH 0x849054 _ZL7OnErrorP18jpeg_common_struct
// MATCH 0x849070 _ZL9OnMessageP18jpeg_common_struct
// MATCH 0x849084 _Z15LoadJPEGTexturePhjPiS0_PjS_j
// MATCH 0x849350 _ZL10InitSourceP22jpeg_decompress_struct
// MATCH 0x849354 _ZL10FillBufferP22jpeg_decompress_struct
// MATCH 0x84937c _ZL8SkipDataP22jpeg_decompress_structl
// MATCH 0x84939c _ZL9EndSourceP22jpeg_decompress_struct
//
// JPEG pictures, with libjpeg 9a.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "picture_readers.h"
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "assert_reporter.h"
#include <jpeglib.h>
#include <jerror.h>

double GetTime();  // 0x77c5a0, in seconds

static char errorText[JMSG_LENGTH_MAX];

struct SJPEGError {
  jpeg_error_mgr base;
  jmp_buf jump;  // +0xa8
};

static void OnError(j_common_ptr info) {
  SJPEGError *error = (SJPEGError *)info->err;
  error->base.output_message(info);
  longjmp(error->jump, 1);
}

static void OnMessage(j_common_ptr info) { info->err->format_message(info, errorText); }

static void InitSource(j_decompress_ptr) {}

static boolean FillBuffer(j_decompress_ptr info) {
  ERREXIT(info, JERR_INPUT_EMPTY);
  return TRUE;
}

static void SkipData(j_decompress_ptr info, long count) {
  jpeg_source_mgr *source = info->src;
  if (count > 0) {
    source->next_input_byte += count;
    source->bytes_in_buffer -= count;
  }
}

static void EndSource(j_decompress_ptr) {}

static void ReadFromMemory(j_decompress_ptr info, byte *data, uint64_t length) {
  if (!info->src)
    info->src = (jpeg_source_mgr *)info->mem->alloc_small((j_common_ptr)info, JPOOL_PERMANENT, sizeof(jpeg_source_mgr));
  jpeg_source_mgr *source = info->src;
  source->init_source = InitSource;
  source->fill_input_buffer = FillBuffer;
  source->skip_input_data = SkipData;
  source->resync_to_restart = jpeg_resync_to_restart;
  source->term_source = EndSource;
  source->bytes_in_buffer = length;
  source->next_input_byte = data;
}

byte *LoadJPEGTexture(CBaseFileIO *files, const std::string &path, CFilePolicy &policy, int32 *width, int32 *height,
                      uint32 *size) {
  double start = GetTime();
  jpeg_decompress_struct info;
  SJPEGError error;
  IFile *file = files->OpenFile(path, policy, OPEN_READ);
  if (!file) {
    NKAssertReporter::Instance().Report("Graphics/Management/JPEG/JPEGTextures.cpp", __PRETTY_FUNCTION__, 0xa6,
                                        "Can't open JPEG '%s'.\n", path.c_str());
    return 0;
  }
  info.err = jpeg_std_error(&error.base);
  error.base.error_exit = OnError;
  error.base.output_message = OnMessage;
  if (setjmp(error.jump)) {
    NKAssertReporter::Instance().Report("Graphics/Management/JPEG/JPEGTextures.cpp", __PRETTY_FUNCTION__, 0xb4,
                                        "JPEG code has signaled an error: '%s'.", errorText);
    jpeg_destroy_decompress(&info);
    delete file;
    return 0;
  }
  jpeg_create_decompress(&info);
  double opened = GetTime();
  uint64_t length = file->GetSize();
  byte *data = new byte[length + 1];
  data[length] = 0;
  file->ReadBytes(data, length);
  double read = GetTime();
  ReadFromMemory(&info, data, length);
  jpeg_read_header(&info, TRUE);
  double header = GetTime();
  jpeg_start_decompress(&info);
  int rowSize = info.output_width * info.output_components;
  JSAMPARRAY row = info.mem->alloc_sarray((j_common_ptr)&info, JPOOL_IMAGE, rowSize, 1);
  *width = info.output_width;
  *height = info.output_height;
  while (*width % 4 > 0) ++*width;
  while (*height % 4 > 0) ++*height;
  *size = *width * *height * info.output_components;
  byte *pixels = (byte *)malloc(*size);
  while (info.output_scanline < info.output_height) {
    jpeg_read_scanlines(&info, row, 1);
    memcpy(pixels + (info.output_scanline - 1) * *width * info.output_components, row[0], rowSize);
  }
  jpeg_finish_decompress(&info);
  double end = GetTime();
  jpeg_destroy_decompress(&info);
  delete[] data;
  delete file;
  return pixels;
}

byte *LoadJPEGTexture(byte *data, uint32 length, int32 *width, int32 *height, uint32 *size, byte *pixels, uint32 pixelsSize) {
  double start = GetTime();
  jpeg_decompress_struct info;
  SJPEGError error;
  info.err = jpeg_std_error(&error.base);
  error.base.error_exit = OnError;
  error.base.output_message = OnMessage;
  if (setjmp(error.jump)) {
    NKAssertReporter::Instance().Report("Graphics/Management/JPEG/JPEGTextures.cpp", __PRETTY_FUNCTION__, 0x161,
                                        "JPEG code has signaled an error: '%s'.", errorText);
    jpeg_destroy_decompress(&info);
    return 0;
  }
  jpeg_create_decompress(&info);
  ReadFromMemory(&info, data, length);
  jpeg_read_header(&info, TRUE);
  double header = GetTime();
  jpeg_start_decompress(&info);
  int rowSize = info.output_width * info.output_components;
  JSAMPARRAY row = info.mem->alloc_sarray((j_common_ptr)&info, JPOOL_IMAGE, rowSize, 1);
  *width = info.output_width;
  *height = info.output_height;
  *width += *width % 4;
  *height += *height % 4;
  *size = *width * *height * info.output_components;
  if (!pixels) pixels = (byte *)malloc(*size);
  while (info.output_scanline < info.output_height) {
    jpeg_read_scanlines(&info, row, 1);
    memcpy(pixels + (info.output_scanline - 1) * *width * info.output_components, row[0], rowSize);
  }
  jpeg_finish_decompress(&info);
  double end = GetTime();
  jpeg_destroy_decompress(&info);
  return pixels;
}
