// Downloads and uploads files of the online service. Type names from the binary.
#pragma once
#include <string>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "http_request.h"

struct NKError;
class CFileSystem;
class CTextureManager;
class NKFileClientImpl;
enum eNKFileClientFilePermissions { kPublicFile, kPrivateFile };
struct NKResponseRenderOptions {
  bool raw;     // +0x0, the answer is a message also for public files
  bool packed;  // +0x1, base 64 and compressed
};
typedef boost::function4<void, bool, const std::string &, const std::string &, const NKError *> NKFileClientCallback_t;

class NKFileClient {
public:
  NKFileClient();
  std::string GetEtag(const std::string &path);      // 0x7e2564
  std::string GetChecksum(const std::string &path);  // 0x7e256c
  bool Download(const std::string &group, const std::string &owner, const std::string &file, bool raw, bool packed,
                eNKFileClientFilePermissions permissions, NKFileClientCallback_t callback, bool encrypted);  // 0x7e2574
  bool Download(const std::string &path, NKFileClientCallback_t callback, SHttpTimeoutOptions timeouts = SHttpTimeoutOptions(),
                bool packed = false, bool encrypted = false);  // 0x7e2688
  bool Download(const std::string &path, SHttpTimeoutOptions timeouts, NKResponseRenderOptions options, NKFileClientCallback_t callback,
                bool encrypted);  // 0x7e277c
  bool SetUp(CFileSystem *files, CTextureManager *textures);  // 0x7e286c
  bool IsDownloading(const std::string &file) const;                // 0x7e2874
private:
  boost::shared_ptr<NKFileClientImpl> impl;
};
