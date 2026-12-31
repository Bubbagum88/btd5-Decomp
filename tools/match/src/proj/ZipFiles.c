// BTD5
// MATCH 0x88980c fread_file_func
// MATCH 0x889824 fwrite_file_func
// MATCH 0x88983c ftell_file_func
// MATCH 0x889844 fseek_file_func
// MATCH 0x889874 fclose_file_func
// MATCH 0x88987c ferror_file_func
// MATCH 0x889884 fill_fopen_filefunc
// MATCH 0x8897a4 fopen_file_func
// ioapi.c of minizip (zlib 1.2.3's contrib/minizip), compiled with the game's compiler and without its prefix header.
#include "minizip.h"
#include <stdio.h>

static voidpf fopen_file_func(voidpf opaque, const char *filename, int mode) {
  FILE *file = NULL;
  const char *mode_fopen = NULL;
  if ((mode & ZLIB_FILEFUNC_MODE_READWRITEFILTER) == ZLIB_FILEFUNC_MODE_READ) mode_fopen = "rb";
  else if (mode & ZLIB_FILEFUNC_MODE_EXISTING) mode_fopen = "r+b";
  else if (mode & ZLIB_FILEFUNC_MODE_CREATE) mode_fopen = "wb";
  if ((filename != NULL) && (mode_fopen != NULL)) file = fopen(filename, mode_fopen);
  return file;
}

static uLong fread_file_func(voidpf opaque, voidpf stream, void *buf, uLong size) { return (uLong)fread(buf, 1, (size_t)size, (FILE *)stream); }

static uLong fwrite_file_func(voidpf opaque, voidpf stream, const void *buf, uLong size) { return (uLong)fwrite(buf, 1, (size_t)size, (FILE *)stream); }

static long ftell_file_func(voidpf opaque, voidpf stream) { return ftell((FILE *)stream); }

static long fseek_file_func(voidpf opaque, voidpf stream, uLong offset, int origin) {
  int fseek_origin = 0;
  switch (origin) {
    case ZLIB_FILEFUNC_SEEK_CUR: fseek_origin = SEEK_CUR; break;
    case ZLIB_FILEFUNC_SEEK_END: fseek_origin = SEEK_END; break;
    case ZLIB_FILEFUNC_SEEK_SET: fseek_origin = SEEK_SET; break;
    default: return -1;
  }
  long ret = 0;
  fseek((FILE *)stream, offset, fseek_origin);
  return ret;
}

static int fclose_file_func(voidpf opaque, voidpf stream) { return fclose((FILE *)stream); }

static int ferror_file_func(voidpf opaque, voidpf stream) { return ferror((FILE *)stream); }

void fill_fopen_filefunc(zlib_filefunc_def *functions) {
  functions->zopen_file = fopen_file_func;
  functions->zread_file = fread_file_func;
  functions->zwrite_file = fwrite_file_func;
  functions->ztell_file = ftell_file_func;
  functions->zseek_file = fseek_file_func;
  functions->zclose_file = fclose_file_func;
  functions->zerror_file = ferror_file_func;
  functions->opaque = NULL;
}
