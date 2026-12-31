// BTD5
// MATCH 0x8861b0 _Z15SetZipFunctionsP12C_ZipArchiveP19zlib_filefunc_def_s
// MATCH 0x885e10 __cxx_global_array_dtor
// MATCH 0x885f34 _GLOBAL__sub_I_DroidZipRead.cpp
// MATCH 0x88611c _ZL16droid_zread_filePvS_S_m
// MATCH 0x88613c _ZL17droid_zwrite_filePvS_PKvm
// MATCH 0x886144 _ZL16droid_ztell_filePvS_
// MATCH 0x886190 _ZL17droid_zclose_filePvS_
// MATCH 0x8861a8 _ZL17droid_zerror_filePvS_
// MATCH 0x886094 _ZL16droid_zopen_filePvPKci
// MATCH 0x886160 _ZL16droid_zseek_filePvS_mi
// Reads an archive that is a file of the APK.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "zip_archive.h"
#include "assert_reporter.h"
#include <boost/algorithm/string/predicate.hpp>
#include <android/asset_manager.h>

AAssetManager *GetAssetManager();  // 0x781af0

static voidpf droid_zopen_file(voidpf opaque, const char *filename, int mode) {
  AAssetManager *manager = GetAssetManager();
  if (filename) {
    AAsset *asset = AAssetManager_open(manager, filename, AASSET_MODE_STREAMING);
    if (asset) return asset;
    NKAssertReporter::Instance().Report("Platform/Droid/DroidZipRead.cpp", "voidpf droid_zopen_file(voidpf, const char *, int)", 31, "AAssetManager_open didnt work");
    return 0;
  }
  NKAssertReporter::Instance().Report("Platform/Droid/DroidZipRead.cpp", "voidpf droid_zopen_file(voidpf, const char *, int)", 35, "droid_zopen_file filename NULL");
  return 0;
}

static uLong droid_zread_file(voidpf opaque, voidpf stream, void *buf, uLong size) { return AAsset_read((AAsset *)stream, buf, size); }

static uLong droid_zwrite_file(voidpf opaque, voidpf stream, const void *buf, uLong size) { return 0; }

static long droid_ztell_file(voidpf opaque, voidpf stream) { return AAsset_seek((AAsset *)stream, 0, SEEK_CUR); }

static long droid_zseek_file(voidpf opaque, voidpf stream, uLong offset, int origin) {
  int whence;
  switch (origin) {
    case ZLIB_FILEFUNC_SEEK_CUR: whence = SEEK_CUR; break;
    case ZLIB_FILEFUNC_SEEK_END: whence = SEEK_END; break;
    case ZLIB_FILEFUNC_SEEK_SET: whence = SEEK_SET; break;
    default: return -1;
  }
  return AAsset_seek((AAsset *)stream, offset, whence) < 0 ? -1 : 0;
}

static int droid_zclose_file(voidpf opaque, voidpf stream) {
  AAsset_close((AAsset *)stream);
  return 0;
}

static int droid_zerror_file(voidpf opaque, voidpf stream) { return 0; }

void SetZipFunctions(C_ZipArchive *archive, zlib_filefunc_def *functions) {
  functions->opaque = archive;
  if (boost::starts_with(archive->GetPath(), "Asset")) {
    functions->zopen_file = droid_zopen_file;
    functions->zread_file = droid_zread_file;
    functions->zwrite_file = droid_zwrite_file;
    functions->ztell_file = droid_ztell_file;
    functions->zseek_file = droid_zseek_file;
    functions->zclose_file = droid_zclose_file;
    functions->zerror_file = droid_zerror_file;
  } else if (archive->GetParts() <= 0) {
    fill_fopen_filefunc(functions);
  } else {
    functions->zopen_file = split_zopen_file;
    functions->zread_file = split_zread_file;
    functions->zwrite_file = split_zwrite_file;
    functions->ztell_file = split_ztell_file;
    functions->zseek_file = split_zseek_file;
    functions->zclose_file = split_zclose_file;
    functions->zerror_file = split_zerror_file;
  }
}
