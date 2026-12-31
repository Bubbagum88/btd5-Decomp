// What the game uses of minizip (unzip.h, zip.h and ioapi.h of zlib 1.2.3's contrib/minizip).
#pragma once
#include <zlib.h>
#undef ZLIB_VERSION
#define ZLIB_VERSION "1.2.8"  // The zlib.h of the game, not the one of the NDK.

#ifdef __cplusplus
extern "C" {
#endif
typedef voidp unzFile;
typedef voidp zipFile;

typedef voidpf (*open_file_func)(voidpf opaque, const char *filename, int mode);
typedef uLong (*read_file_func)(voidpf opaque, voidpf stream, void *buf, uLong size);
typedef uLong (*write_file_func)(voidpf opaque, voidpf stream, const void *buf, uLong size);
typedef long (*tell_file_func)(voidpf opaque, voidpf stream);
typedef long (*seek_file_func)(voidpf opaque, voidpf stream, uLong offset, int origin);
typedef int (*close_file_func)(voidpf opaque, voidpf stream);
typedef int (*testerror_file_func)(voidpf opaque, voidpf stream);

typedef struct zlib_filefunc_def_s {
  open_file_func zopen_file;
  read_file_func zread_file;
  write_file_func zwrite_file;
  tell_file_func ztell_file;
  seek_file_func zseek_file;
  close_file_func zclose_file;
  testerror_file_func zerror_file;
  voidpf opaque;
} zlib_filefunc_def;

#define ZLIB_FILEFUNC_SEEK_CUR 1
#define ZLIB_FILEFUNC_SEEK_END 2
#define ZLIB_FILEFUNC_SEEK_SET 0
#define ZLIB_FILEFUNC_MODE_READ 1
#define ZLIB_FILEFUNC_MODE_WRITE 2
#define ZLIB_FILEFUNC_MODE_READWRITEFILTER 3
#define ZLIB_FILEFUNC_MODE_EXISTING 4
#define ZLIB_FILEFUNC_MODE_CREATE 8

typedef struct tm_unz_s {
  uInt tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year;
} tm_unz;

typedef struct unz_global_info_s {
  uLong number_entry, size_comment;
} unz_global_info;

typedef struct unz_file_info_s {
  uLong version, version_needed, flag, compression_method, dosDate, crc, compressed_size, uncompressed_size;
  uLong size_filename, size_file_extra, size_file_comment, disk_num_start, internal_fa, external_fa;
  tm_unz tmu_date;
} unz_file_info;

typedef struct unz_file_pos_s {
  uLong pos_in_zip_directory, num_of_file;
} unz_file_pos;

#define UNZ_OK 0

unzFile unzOpen2(const char *path, zlib_filefunc_def *functions);
int unzClose(unzFile file);
int unzGetGlobalInfo(unzFile file, unz_global_info *info);
int unzGoToFirstFile(unzFile file);
int unzGoToNextFile(unzFile file);
int unzGetFilePos(unzFile file, unz_file_pos *position);
int unzGoToFilePos(unzFile file, unz_file_pos *position);
int unzGetCurrentFileInfo(unzFile file, unz_file_info *info, char *name, uLong nameSize, void *extra, uLong extraSize,
                          char *comment, uLong commentSize);
int unzOpenCurrentFilePassword(unzFile file, const char *password);
int unzCloseCurrentFile(unzFile file);
int unzReadCurrentFile(unzFile file, voidp buf, unsigned length);
zipFile zipOpen(const char *path, int append);
int zipCloseFileInZip(zipFile file);
int zipClose(zipFile file, const char *comment);
void fill_fopen_filefunc(zlib_filefunc_def *functions);
#ifdef __cplusplus
}
#endif
