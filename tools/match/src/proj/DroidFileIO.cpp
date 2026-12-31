// BTD5
// MATCH 0x7457f0 _ZN7_JNIEnv16CallObjectMethodEP8_jobjectP10_jmethodIDz
// MATCH 0x75a714 _ZN11CBaseFileIO9CheckPathERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x77f7a4 _GLOBAL__sub_I_DroidFileIO.cpp
// MATCH 0x77f904 _ZN11DroidFileIOC2Ev
// MATCH 0x77fcd4 _ZN11DroidFileIO10MakeFolderERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x77ff64 _ZNK11DroidFileIO16GetFreeDiskSpaceERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x780218 _ZN14ScopedLocalRefIP8_jstringED2Ev
// MATCH 0x78024c _ZN11DroidFileIO15CreateEmptyFileERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK11CFilePolicym
// MATCH 0x7805a4 _ZN11DroidFileIOD0Ev
// The folders of the app and the calls that need Java.
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "file_io.h"
#include "assert_reporter.h"
#include "java_class.h"
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>

double GetTime();                  // 0x77c5a0, in seconds
std::string ErrorText(int error);  // 0x76ef00

class DroidFileIO : public CBaseFileIO {
public:
  DroidFileIO();
  virtual ~DroidFileIO() {}
  virtual uint64_t GetFreeDiskSpace(const std::string &path) const;
  virtual SFileIOResult CreateEmptyFile(const std::string &path, const CFilePolicy &policy, uint64_t size);
  virtual bool MakeFolder(const std::string &path);
};

DroidFileIO::DroidFileIO() {
  JNIEnv *env = GetJNIEnv();
  jobject activity = GetActivity();
  jclass type = env->GetObjectClass(activity);
  jmethodID getInternal = GetJavaMethod(type, "getInternalStoragePath", "()Ljava/lang/String;");
  jmethodID getExternal = GetJavaMethod(type, "getExternalStoragePath", "()Ljava/lang/String;");
  jmethodID getCache = GetJavaMethod(type, "getCacheStoragePath", "()Ljava/lang/String;");
  jstring internal = (jstring)env->CallObjectMethod(activity, getInternal);
  jstring external = (jstring)env->CallObjectMethod(activity, getExternal);
  jstring cache = (jstring)env->CallObjectMethod(activity, getCache);

  // isCopy is not whether there is a text: a text that isn't a copy is left out
  jboolean isCopy = JNI_FALSE;
  const char *internalPath = env->GetStringUTFChars(internal, &isCopy);
  if (isCopy == JNI_TRUE) {
    SetFolder(FOLDER_DOCUMENTS, internalPath);
    env->ReleaseStringUTFChars(internal, internalPath);
  }
  const char *externalPath = env->GetStringUTFChars(external, &isCopy);
  if (isCopy == JNI_TRUE) {
    SetFolder(FOLDER_EXTERNAL, externalPath);
    env->ReleaseStringUTFChars(external, externalPath);
  }
  const char *cachePath = env->GetStringUTFChars(cache, &isCopy);
  if (isCopy == JNI_TRUE) {
    SetFolder(FOLDER_CACHE, cachePath);
    env->ReleaseStringUTFChars(cache, cachePath);
  }
}

bool DroidFileIO::MakeFolder(const std::string &path) {
  JNIEnv *env = GetJNIEnv();
  CJavaClass file("java/io/File");
  jstring name = env->NewStringUTF(path.c_str());
  file.Init("(Ljava/lang/String;)V", name);
  env->DeleteLocalRef(name);

  bool result = false;
  if (!file.Call("mkdirs", "()Z", &result)) return false;
  if (result) return true;
  if (!file.Call("isDirectory", "()Z", &result)) return false;
  return result;
}

uint64_t DroidFileIO::GetFreeDiskSpace(const std::string &path) const {
  JNIEnv *env = GetJNIEnv();
  if (!env) {
    NKAssertReporter::Instance().Report("Platform/Droid/DroidFileIO.cpp", __PRETTY_FUNCTION__, 110, "No JNI Environment");
    return 0;
  }
  CJavaClass stat("android/os/StatFs");
  ScopedLocalRef<jstring> name(env->NewStringUTF(path.c_str()));
  if (!stat.Init("(Ljava/lang/String;)V", name.object)) return 0;
  int blockSize = 0;
  stat.Call("getBlockSize", "()I", &blockSize);
  int blockCount = 0;
  stat.Call("getBlockCount", "()I", &blockCount);
  return (int64_t)blockSize * (int64_t)blockCount;
}

SFileIOResult DroidFileIO::CreateEmptyFile(const std::string &path, const CFilePolicy &policy, uint64_t size) {
  SFileIOResult result;
  std::string fullPath;
  const std::vector<CFilePolicy::SPlace> &places = policy.GetPlaces();
  for (const CFilePolicy::SPlace &place : places) {
    if (place.type == CFilePolicy::FOLDER) fullPath = GetPath((eFileFolder)place.folder, path);
  }
  if (fullPath.empty()) {
    result.message = "Cannot create an empty file unless the policy provides a file location";
    result.error = FILE_IO_NOT_CREATED;
    return result;
  }

  double start = GetTime();  // neither time is used
  int file = open(fullPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (file == -1) {
    std::string text = ErrorText(errno);
    result.message = "Unable to open file (error: " + text + ")";
    result.error = FILE_IO_NOT_CREATED;
  } else {
    int resized = ftruncate(file, size);
    fsync(file);
    close(file);
    if (resized == -1) {
      result.message = ErrorText(errno);
      result.error = FILE_IO_NOT_RESIZED;
    } else {
      double finished = GetTime();
      result.message = "Successfully created empty file";
      result.error = FILE_IO_OK;
    }
  }
  return result;
}
