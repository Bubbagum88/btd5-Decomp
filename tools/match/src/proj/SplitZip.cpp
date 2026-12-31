// BTD5
// MATCH 0x886314 __cxx_global_array_dtor
// MATCH 0x886438 _GLOBAL__sub_I_SplitZip.cpp
// MATCH 0x886930 _Z17split_zwrite_filePvS_PKvm
// MATCH 0x886574 _Z16split_zopen_filePvPKci
// MATCH 0x8867e0 _Z16split_zread_filePvS_S_m
// MATCH 0x886a0c _Z16split_zseek_filePvS_mi
// MATCH 0x886938 _Z16split_ztell_filePvS_
// MATCH 0x886bc8 _Z17split_zclose_filePvS_
// MATCH 0x886c5c _Z17split_zerror_filePvS_
// Reads an archive that is split into several files.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "zip_archive.h"
#include "assert_reporter.h"
#include <cstdio>
#include <cstdlib>

struct StringHelper {
  template <class A, class B> static std::string Format(std::string format, A a, B b);
};

struct SSplitPart {
  FILE *file;
  long size;
};

struct SSplitFile {
  SSplitPart **parts;
  long current;
};

voidpf split_zopen_file(voidpf opaque, const char *filename, int mode) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  const char *modeText = 0;
  if ((mode & ZLIB_FILEFUNC_MODE_READWRITEFILTER) == ZLIB_FILEFUNC_MODE_READ) modeText = "rb";
  else if (mode & ZLIB_FILEFUNC_MODE_EXISTING) modeText = "r+b";
  else if (mode & ZLIB_FILEFUNC_MODE_CREATE) modeText = "wb";
  if (archive == 0 || filename == 0 || modeText == 0) return 0;
  SSplitFile *split = (SSplitFile *)calloc(1, sizeof(SSplitFile));
  if (!split) return 0;
  int count = archive->GetParts();
  split->parts = (SSplitPart **)calloc(count, sizeof(SSplitPart *));
  SSplitPart **parts = split->parts;
  if (parts) {
    int i;
    for (i = 0; i < archive->GetParts(); ++i) {
      std::string name = StringHelper::Format("%s.%04d", filename, i + 1);
      FILE *file = fopen(name.c_str(), modeText);
      if (!file) break;
      parts[i] = (SSplitPart *)calloc(1, sizeof(SSplitPart));
      if (!parts[i]) break;
      parts[i]->file = file;
      fseek(file, 0, SEEK_END);
      parts[i]->size = ftell(file);
      rewind(file);
    }
    if (i == archive->GetParts()) return split;
    for (int j = 0; j < i; ++j) {
      if (parts[j] && parts[j]->file) fclose(parts[j]->file);
      free(parts[j]);
    }
    free(parts);
  }
  free(split);
  return 0;
}

uLong split_zread_file(voidpf opaque, voidpf stream, void *buf, uLong size) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  SSplitFile *split = (SSplitFile *)stream;
  if (archive && split && split->parts) {
    SSplitPart *part = split->parts[split->current];
    if (part && part->file) {
uLong total = 0; bool next = false;
      while (split->current < archive->GetParts() && split->parts[split->current] && split->parts[split->current]->file && total < size) {
        FILE *file = split->parts[split->current]->file;
        if (next) rewind(file);
        size_t count = fread(buf, 1, size - total, file);
        next = false;
        if (count != size - total) {
          if (ferror(file)) break;
          if (feof(file)) {
            ++split->current;
            buf = (char *)buf + count;
            next = true;
          } else {
            NKAssertReporter::Instance().Report("Utilities/Compression/SplitZip.cpp", "uLong split_zread_file(voidpf, voidpf, void *, uLong)", 166, "Unknown read state hit for split archive");
          }
        }
total += count;
      }
      return total;
    }
  }
  return 0;
}

uLong split_zwrite_file(voidpf opaque, voidpf stream, const void *buf, uLong size) { return 0; }

long split_ztell_file(voidpf opaque, voidpf stream) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  SSplitFile *split = (SSplitFile *)stream;
  long position = -1;
  if (archive && split && split->parts) {
    position = 0;
    for (long i = 0; i < split->current; ++i) {
      if (!split->parts[i]) {
        position = -1;
        break;
      }
      position += split->parts[i]->size;
    }
    if (split->current < archive->GetParts()) {
      SSplitPart *part = split->parts[split->current];
      if (!part || !part->file) return -1;
      long at = ftell(part->file);
      if (at < 0) position = 0;
      position += at;
    }
  }
  return position;
}

long split_zseek_file(voidpf opaque, voidpf stream, uLong offset, int origin) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  SSplitFile *split = (SSplitFile *)stream;
  if (!archive || !split || !split->parts) return -1;
  switch (origin) {
    case ZLIB_FILEFUNC_SEEK_CUR: {
      long first = split->current;
      for (; split->current < archive->GetParts(); ++split->current) {
        if (!split->parts[split->current] || !split->parts[split->current]->file) return -1;
        if (split->current == first) {
          long at = ftell(split->parts[split->current]->file);
          uLong left = split->parts[split->current]->size - at;
          if (offset >= left) { offset -= left; continue; }
        } else {
          if (offset >= split->parts[split->current]->size) { offset -= split->parts[split->current]->size; continue; }
        }
        return fseek(split->parts[split->current]->file, offset, split->current == first ? SEEK_CUR : SEEK_SET);
      }
      break;
    }
    case ZLIB_FILEFUNC_SEEK_END:
      for (split->current = archive->GetParts() - 1; split->current >= 0; --split->current) {
        SSplitPart *part = split->parts[split->current];
        if (!part || !part->file) return -1;
        if (offset <= part->size) return fseek(part->file, offset, SEEK_END);
        offset -= part->size;
      }
      break;
    case ZLIB_FILEFUNC_SEEK_SET:
      for (split->current = 0; split->current < archive->GetParts(); ++split->current) {
        SSplitPart *part = split->parts[split->current];
        if (!part || !part->file) return -1;
        if (offset < part->size) return fseek(part->file, offset, SEEK_SET);
        offset -= part->size;
      }
      break;
  }
  return -1;
}

int split_zclose_file(voidpf opaque, voidpf stream) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  SSplitFile *split = (SSplitFile *)stream;
  if (archive && split && split->parts) {
    for (int i = 0; i < archive->GetParts(); ++i) {
      if (split->parts[i]) {
        if (split->parts[i]->file) fclose(split->parts[i]->file);
        free(split->parts[i]);
      }
    }
    free(split->parts);
    free(split);
  }
  return 0;
}

int split_zerror_file(voidpf opaque, voidpf stream) {
  C_ZipArchive *archive = (C_ZipArchive *)opaque;
  SSplitFile *split = (SSplitFile *)stream;
  if (archive && split && split->current < archive->GetParts() && split->parts) {
    SSplitPart *part = split->parts[split->current];
    if (part && part->file) return ferror(part->file);
  }
  return -101010;
}
