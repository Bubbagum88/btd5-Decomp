// BTD5
// MATCH 0x77d3ec __cxx_global_array_dtor
// MATCH 0x77d86c _ZN5boost10shared_ptrI17CFilePlatformDataED2Ev
// MATCH 0x3620e4 _ZN5boost6detail15sp_counted_base7destroyEv
// MATCH 0x77d510 _GLOBAL__sub_I_DroidFile.cpp
// MATCH 0x77d670 _ZN11CBaseFileIO5CFileC2EPv
// MATCH 0x77d8cc _ZN11CBaseFileIO5CFileD2Ev
// MATCH 0x77d980 _ZN11CBaseFileIO5CFileD0Ev
// MATCH 0x77d998 _ZN11CBaseFileIO5CFile4OpenERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE13eFileOpenModeRS7_
// MATCH 0x77dd98 _ZNK11CBaseFileIO5CFile10UpdateSizeEv
// MATCH 0x77ddf8 _ZN11CBaseFileIO5CFile5CloseEN5IFile19eWriteSyncBehaviourE
// MATCH 0x77df3c _ZN11CBaseFileIO5CFile10SyncToDiskEv
// MATCH 0x77e134 _ZNK11CBaseFileIO5CFile11CheckUsableERNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE13eFileOpenMode
// MATCH 0x77e380 _ZN11CBaseFileIO5CFile10ReadStringERNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// MATCH 0x77e428 _ZN11CBaseFileIO5CFile20ReadStringWithResultERNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
// NEAR  0x77e698 _ZN11CBaseFileIO5CFile18ReadBytes_InternalEPhm
// MATCH 0x77ea28 _ZN11CBaseFileIO5CFile9ReadBytesEPhm
// MATCH 0x77eabc _ZN11CBaseFileIO5CFile19ReadBytesWithResultEPhm
// MATCH 0x77ed70 _ZN11CBaseFileIO5CFile11WriteStringERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN5IFile19eWriteSyncBehaviourE
// MATCH 0x77ee18 _ZN11CBaseFileIO5CFile21WriteStringWithResultERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEN5IFile19eWriteSyncBehaviourE
// MATCH 0x77ee40 _ZN11CBaseFileIO5CFile10WriteBytesEPhmN5IFile19eWriteSyncBehaviourE
// MATCH 0x77eed4 _ZN11CBaseFileIO5CFile20WriteBytesWithResultEPhmN5IFile19eWriteSyncBehaviourE
// MATCH 0x77f614 _ZNK11CBaseFileIO5CFile7GetPathEv
// MATCH 0x77f61c _ZN11CBaseFileIO5CFile11SetPositionEm
// MATCH 0x77f624 _ZNK11CBaseFileIO5CFile11GetPositionEv
// MATCH 0x77f62c _ZN5boost6detail18sp_counted_impl_pdIP17CFilePlatformDataNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x77f648 _ZN5boost6detail18sp_counted_impl_pdIP17CFilePlatformDataNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x77f64c _ZN5boost6detail18sp_counted_impl_pdIP17CFilePlatformDataNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x77f65c _ZN5boost6detail18sp_counted_impl_pdIP17CFilePlatformDataNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x77f678 _ZN5boost6detail18sp_counted_impl_pdIP17CFilePlatformDataNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// A file on Android: of the APK (its path starts with "Asset") or of the disk.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "file_io.h"
#include "assert_reporter.h"
#include <android/asset_manager.h>
#include <boost/algorithm/string/predicate.hpp>
#include <boost/format.hpp>
#include <boost/make_shared.hpp>
#include <cerrno>
#include <cstdio>
#include <unistd.h>

bool LogProblem(int level, const char *text, const char *file, const char *function, int line);  // 0x752920
std::string ErrorText(int error);    // 0x76ef00
AAssetManager *GetAssetManager();    // 0x781af0

struct StringHelper {
  template <class A> static std::string Format(std::string format, A a);
  template <class A, class B> static std::string Format(std::string format, A a, B b);
  template <class A, class B, class C> static std::string Format(std::string format, A a, B b, C c);
};

struct CFilePlatformData {
  CFilePlatformData() : handle(0), isAsset(false) {}
  union {
    void *handle;
    FILE *file;
    AAsset *asset;
  };
  bool isAsset;
};

CBaseFileIO::CFile::CFile(void *unknown) : size(0), position(0) {
  unknown8 = unknown;
  platform = boost::make_shared<CFilePlatformData>();
}

CBaseFileIO::CFile::~CFile() { Close(SYNC); }

bool CBaseFileIO::CFile::Open(const std::string &name, eFileOpenMode how, std::string &problem) {
  position = 0;
  mode = how;
  if (boost::algorithm::starts_with(name.c_str(), "Asset")) {
    platform->isAsset = true;
    AAsset *asset = AAssetManager_open(GetAssetManager(), name.c_str(), AASSET_MODE_UNKNOWN);
    if (asset) {
      platform->asset = asset;
      size = AAsset_getLength(asset);
      path = name;
    } else {
      problem = StringHelper::Format("CFile::Open unable to open file ('%s')", name.c_str());
    }
  } else {
    if (how == OPEN_APPEND) {
      if (!LogProblem(0, "Append isn't (yet) supported on this platform", "Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 75)) return false;
    }
    std::string access = mode == OPEN_WRITE ? "w+b" : "rb";
    platform->file = fopen(name.c_str(), access.c_str());
    if (!platform->file) {
      std::string text = ErrorText(errno);
      problem = StringHelper::Format("CFile::Open unable to open file ('%s') : %s", name.c_str(), text.c_str());
    } else {
      UpdateSize();
      path = name;
    }
  }
  return platform->handle != 0;
}

void CBaseFileIO::CFile::UpdateSize() const {
  if (platform->isAsset) {
    size = AAsset_getLength(platform->asset);
  } else {
    fseek(platform->file, 0, SEEK_END);
    size = ftell(platform->file);
    fseek(platform->file, position, SEEK_SET);
  }
}

void CBaseFileIO::CFile::Close(IFile::eWriteSyncBehaviour sync) {
  if (!platform->handle) return;
  if (platform->isAsset) {
    AAsset_close(platform->asset);
  } else {
    if (mode == OPEN_WRITE && ferror(platform->file) == 0 && sync == SYNC) SyncToDisk();
    if (fclose(platform->file) != 0) {
      std::string text = "Error running fclose: " + ErrorText(errno);
      LogProblem(0, text.c_str(), "Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 125);
    }
  }
  platform->handle = 0;
}

bool CBaseFileIO::CFile::CheckUsable(std::string &problem, eFileOpenMode needed) const {
  const char *name = path.c_str();
  if (!platform->handle) {
    problem = StringHelper::Format("Sanity check failed for file '%s' - handle is not valid", name);
    return false;
  }
  if (!platform->isAsset && ferror(platform->file)) {
    problem = StringHelper::Format("Sanity check failed for file '%s' - error indicator is set", name);
    return false;
  }
  if (!(mode & needed)) {
    problem = StringHelper::Format("Sanity check failed for file '%s' - file open mode is invalid", name);
    return false;
  }
  return true;
}

bool CBaseFileIO::CFile::ReadString(std::string &text) {
  SFileIOResult result = ReadStringWithResult(text);
  if (result.error != FILE_IO_OK) LogProblem(0, result.message.c_str(), "Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 183);
  return result.error == FILE_IO_OK;
}

SFileIOResult CBaseFileIO::CFile::ReadStringWithResult(std::string &text) {
  SFileIOResult result;
  std::string problem;
  if (!CheckUsable(problem, OPEN_READ)) {
    result.message = StringHelper::Format("ReadBytesWithResult(): %s", problem.c_str());
    result.error = FILE_IO_UNUSABLE;
    return result;
  }
  UpdateSize();
  text.resize(size);
  if (size == 0) {
    result.message = "File is empty (zero length)";
    result.error = FILE_IO_OK;
    return result;
  }
  result = ReadBytes_Internal((uint8_t *)text.data(), text.length());
  if (result.error != FILE_IO_OK) text = "";
  return result;
}

uint64_t CBaseFileIO::CFile::ReadBytes(uint8_t *const buffer, const uint64_t length) {
  SFileIOResult result = ReadBytesWithResult(buffer, length);
  if (result.error != FILE_IO_OK) LogProblem(0, result.message.c_str(), "Platform/Droid/DroidFile.cpp",
      "virtual uint64_t CBaseFileIO::CFile::ReadBytes(uint8_t *const, const uint64_t)", 236);
  return result.transferred;
}

SFileIOResult CBaseFileIO::CFile::ReadBytesWithResult(uint8_t *const buffer, const uint64_t length) {
  SFileIOResult result;
  {
    std::string problem;
    if (!CheckUsable(problem, OPEN_READ)) {
      result.message = StringHelper::Format("ReadBytesWithResult(): %s", problem.c_str());
      result.error = FILE_IO_UNUSABLE;
      return result;
    }
    if (!buffer) {
      result.message = "ReadBytesWithResult() Null Buffer. ('" + path + "')";
      result.error = FILE_IO_NO_BUFFER;
      return result;
    }
    if (length == 0) {
      result.message = "ReadBytesWithResult() Zero-length Buffer. ('" + path + "')";
      result.error = FILE_IO_EMPTY_BUFFER;
      return result;
    }
  }
  return ReadBytes_Internal(buffer, length);
}

SFileIOResult CBaseFileIO::CFile::ReadBytes_Internal(uint8_t *const buffer, const size_t length) {
  void *handle = platform->handle;  SFileIOResult result;
  result.attempted = length;
  if (platform->isAsset) {
    if (AAsset_seek((AAsset *)handle, position, SEEK_SET) == -1) {
      result.transferred = 0;
      result.message = "Error: Asset seek failed";
      result.error = FILE_IO_ERROR;
      return result;
    }
  } else {
    if (fseek((FILE *)handle, position, SEEK_SET) != 0) {
      std::string text = ErrorText(errno);
      result.transferred = 0;
      result.message = "Error: " + text;
      result.error = FILE_IO_ERROR;
      return result;
    }
  }
  if (platform->isAsset) {
    int n = AAsset_read((AAsset *)handle, buffer, length);
    if (n == length) {
      result.transferred = n;
      result.message = "All bytes were read successfully";
    } else if (n >= 0) {
      result.transferred = n;
      result.message = "Warning: Partial read, probably read past end of file";
    } else {
      result.message = "Error: Can't read asset (Android doesn't report meaningful errors)";
      result.error = FILE_IO_FAILED;
      return result;
    }
  } else {
    result.transferred = fread(buffer, 1, length, (FILE *)handle);
    int error = errno;
    bool complete = result.transferred == result.attempted;
    int atEnd = feof((FILE *)handle);
    int failed = ferror((FILE *)handle);
    if (complete) {
      result.message = "All bytes were read successfully";
    } else if (atEnd) {
      result.message = "Warning: Attempted to read past end of file";
    } else if (failed) {
      std::string text = ErrorText(error);
      result.message = "Error: " + text;
      result.error = result.transferred ? FILE_IO_PARTIAL : FILE_IO_ERROR;
      return result;
    } else {
      result.message = "Unable to read all bytes, but eof and error flags not set";
      result.error = FILE_IO_FAILED;
      return result;
    }
  }
  result.error = FILE_IO_OK;
  if (platform->isAsset) {
    position += result.transferred;
  } else {
    long at = ftell((FILE *)handle);
    if (at != -1) {
      position = at;
    } else {
      std::string text = ErrorText(errno);
      NKAssertReporter::Instance().Report("Platform/Droid/DroidFile.cpp",
          "SFileIOResult CBaseFileIO::CFile::ReadBytes_Internal(uint8_t *const, const size_t)", 411,
          "Unable to get file stream position (%s). Setting current offset manually.", text.c_str());
      position += result.transferred;
    }
  }
  return result;
}

bool CBaseFileIO::CFile::WriteString(const std::string &text, IFile::eWriteSyncBehaviour sync) {
  SFileIOResult result = WriteStringWithResult(text, sync);
  if (result.error != FILE_IO_OK) LogProblem(0, result.message.c_str(), "Platform/Droid/DroidFile.cpp",
      "virtual bool CBaseFileIO::CFile::WriteString(const std::string &, IFile::eWriteSyncBehaviour)", 432);
  return result.error == FILE_IO_OK;
}

SFileIOResult CBaseFileIO::CFile::WriteStringWithResult(const std::string &text, IFile::eWriteSyncBehaviour sync) {
  return WriteBytesWithResult((uint8_t *)text.data(), text.length(), sync);
}

uint64_t CBaseFileIO::CFile::WriteBytes(uint8_t *const data, const uint64_t length, IFile::eWriteSyncBehaviour sync) {
  SFileIOResult result = WriteBytesWithResult(data, length, sync);
  if (result.error != FILE_IO_OK) LogProblem(0, result.message.c_str(), "Platform/Droid/DroidFile.cpp",
      "virtual uint64 CBaseFileIO::CFile::WriteBytes(uint8_t *const, const uint64_t, IFile::eWriteSyncBehaviour)", 452);
  return result.transferred;
}

SFileIOResult CBaseFileIO::CFile::WriteBytesWithResult(uint8_t *const data, const uint64_t length, IFile::eWriteSyncBehaviour sync) {
  SFileIOResult result;
  if (platform->isAsset) {
    result.message = "WriteBytesWithResult() Attempted to write to asset in APK ('" + path + "')";
    result.error = FILE_IO_READ_ONLY;
    return result;
  }
  {
    std::string problem;
    if (!CheckUsable(problem, OPEN_WRITE)) {
      result.message = StringHelper::Format("WriteBytesWithResult(): %s", problem.c_str());
      result.error = FILE_IO_UNUSABLE;
      return result;
    }
    if (!data) {
      result.message = "Error: Source buffer is null";
      result.error = FILE_IO_NO_SOURCE;
      return result;
    }
    if (length == 0) {
      result.message = "Error: Attempted to write no bytes";
      result.error = FILE_IO_NOTHING_TO_WRITE;
      return result;
    }
  }
  fseek(platform->file, position, SEEK_SET);
  result.attempted = length;
  result.transferred = fwrite(data, 1, length, platform->file);
  if (result.attempted == result.transferred && !ferror(platform->file)) {
    position += result.transferred;
    UpdateSize();
    if (sync == SYNC) SyncToDisk();
    result.error = FILE_IO_OK;
  } else if (result.transferred == 0) {
    result.message = "WriteBytesWithResult() Did not write any data - write was a no-op. ('" + path + "')";
    result.error = FILE_IO_ERROR;
  } else {
    result.message = StringHelper::Format(
        "WriteBytesWithResult() Did not write all data - the file will contain some data, but the pointer has been reset. "
        "If writing a stream, verify filelength. ('%s'), bytesAttempted: %d, bytesTransferred: %d",
        path.c_str(), result.attempted, result.transferred);
    result.error = FILE_IO_PARTIAL;
  }
  return result;
}

void CBaseFileIO::CFile::SyncToDisk() {
  {
    std::string problem;
    if (!CheckUsable(problem, OPEN_WRITE)) {
      NKAssertReporter::Instance().Report("Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 546, "When syncing to disk: %s", problem.c_str());
      return;
    }
  }
  const char *name = path.c_str();
  if (fflush(platform->file) != 0) {
    std::string text = ErrorText(errno);
    NKAssertReporter::Instance().Report("Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 557, "Can't sync file '%s' to disk - fflush failed (%s)", name, text.c_str());
    return;
  }
  int descriptor = fileno(platform->file);
  if (descriptor == -1) {
    std::string text = ErrorText(errno);
    NKAssertReporter::Instance().Report("Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 566, "Can't sync file '%s' to disk - fileno failed (%s)", name, text.c_str());
    return;
  }
  if (fsync(descriptor) == -1) {
    std::string text = ErrorText(errno);
    NKAssertReporter::Instance().Report("Platform/Droid/DroidFile.cpp", __PRETTY_FUNCTION__, 574, "Can't sync file '%s' to disk - fsync failed (%s)", name, text.c_str());
  }
}
