// The steps of a download: ask if the file changed, get it, tell the game. File name from the binary.
// MATCH 0x7ead70 _GLOBAL__sub_I_NKAction_DownloadFile.cpp
// MATCH 0x7eb1d0 _ZNK21BA_DownloadFileHeader5CloneEv
// MATCH 0x7eb210 _ZN21BA_DownloadFileHeader6CreateEP11CFileSystemb
// MATCH 0x7eb274 _ZN21BA_DownloadFileHeader7AddDataERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7eb364 _ZN6NKJSON6ToTextI27NKRequestStorageLoadStorageEEKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERKT_
// MATCH 0x7eb460 _ZN27NKRequestStorageLoadStorageD2Ev
// MATCH 0x7eb494 _ZN21BA_DownloadFileHeader10AddHeadersERNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES7_NS0_4lessIS7_EENS5_INS0_4pairIKS7_S7_EEEEEE
// MATCH 0x7eb498 _ZN21BA_DownloadFileHeader12GetUserAgentEv
// MATCH 0x7eb4c4 _ZN21BA_DownloadFileHeader6GetUrlEv
// MATCH 0x7eb5e0 _ZN21BA_DownloadFileHeader13HandleMessageEv
// MATCH 0x7eba8c _ZN21BA_DownloadFileHeader9IsMessageEv
// MATCH 0x7ebab0 _ZN21BA_DownloadFileHeader8IsPackedEv
// MATCH 0x7ebabc _ZN21BA_DownloadFileHeader8IsSignedEv
// MATCH 0x7ebae0 _ZN21BA_DownloadFileHeader9GetMethodEv
// MATCH 0x7ebb04 _ZNK15BA_DownloadFile5CloneEv
// MATCH 0x7ebb48 _ZN15BA_DownloadFile6CreateEP11CFileSystemP15CTextureManagerbbbb
// MATCH 0x7ebbe4 _ZN15BA_DownloadFile10AddHeadersERNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES7_NS0_4lessIS7_EENS5_INS0_4pairIKS7_S7_EEEEEE
// MATCH 0x7ebf0c _ZN15BA_DownloadFile7AddDataERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7ec000 _ZN15BA_DownloadFile12GetUserAgentEv
// MATCH 0x7ec0c0 _ZN15BA_DownloadFile6GetUrlEv
// MATCH 0x7ec1dc _ZN15BA_DownloadFile13HandleMessageEv
// MATCH 0x7ed078 _ZN15BA_DownloadFile9IsMessageEv
// MATCH 0x7ed0a4 _ZN15BA_DownloadFile8IsPackedEv
// MATCH 0x7ed0ac _ZN15BA_DownloadFile8IsSignedEv
// MATCH 0x7ed0d0 _ZN15BA_DownloadFile9GetMethodEv
// MATCH 0x7ed0ec _ZNK21BA_FileClientCallback5CloneEv
// MATCH 0x7ed184 _ZN21BA_FileClientCallback6CreateEN5boost9function4IvbRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_PK7NKErrorEE
// MATCH 0x7ed2d8 _ZN21BA_FileClientCallback5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7ed6a8 _ZN17BA_FileWebRequestD2Ev
// MATCH 0x7ed6ac _ZN21BA_DownloadFileHeaderD0Ev
// MATCH 0x7ed6b0 _ZThn16_N21BA_DownloadFileHeaderD1Ev
// MATCH 0x7ed6b4 _ZThn16_N21BA_DownloadFileHeaderD0Ev
// MATCH 0x7ed6bc _ZN15BA_DownloadFileD0Ev
// MATCH 0x7ed6c0 _ZThn16_N15BA_DownloadFileD1Ev
// MATCH 0x7ed6c4 _ZThn16_N15BA_DownloadFileD0Ev
// MATCH 0x7ed6cc _ZN21BA_FileClientCallbackD2Ev
// MATCH 0x7ed718 _ZN21BA_FileClientCallbackD0Ev
// MATCH 0x7ed764 _ZN13BehaviourTree6Action6UpdateEPNS_11IBlackboardERKf
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <stdexcept>
#include "../constants/encryption.h"
#include "../event/analytics.h"
#include "../net/assert_reporter.h"
#include "file_client_actions.h"
#include "nk_manager.h"

using namespace BehaviourTree;
#undef SOURCE
#define SOURCE "Networking/NKAPI/Impl/FileClientActions/NKAction_DownloadFile.cpp"

// 0x7eb1d0
Action *BA_DownloadFileHeader::Clone() const { return new BA_DownloadFileHeader(*this); }

// 0x7eb210
Action *BA_DownloadFileHeader::Create(CFileSystem *files, bool isPublic) { return new BA_DownloadFileHeader(files, isPublic); }

// 0x7eb274
void BA_DownloadFileHeader::AddData(std::string &data) {
  NKRequestStorageLoadStorage message;
  message.filename = blackboard->file;
  message.owner = blackboard->owner;
  message.includeBody = false;
  data = NKJSON::ToText(message);
}

// 0x7eb494
void BA_DownloadFileHeader::AddHeaders(std::map<std::string, std::string> &headers) {}

// 0x7eb498
std::string BA_DownloadFileHeader::GetUserAgent() { return "NK-pre-load"; }

// 0x7eb4c4
const std::string BA_DownloadFileHeader::GetUrl() {
  if (!blackboard->path.empty()) return blackboard->path;
  if (isPublic && blackboard->permissions == kPublicFile)
    return NKEndpoints::StaticDocument(blackboard->environment, blackboard->group, blackboard->owner, blackboard->file);
  return NKEndpoints::ApiServer(blackboard->environment) + NKEndpoints::StorageLoad();
}

// 0x7eb5e0
void BA_DownloadFileHeader::HandleMessage() {
  if (status == kFailure) {
    blackboard->error = NKError();
    return;
  }
  std::string path = blackboard->folder + "/" + blackboard->file;
  NKFileClientImpl *client = blackboard->client;
  boost::unordered_map<std::string, SCachedFile>::iterator cached = client->cache.find(path);
  NKManager *manager = NKManager::Get();
  SNKManagerBlackboard *shared = manager->GetBlackboard();
  shared->etag = blackboard->answer.storage.etag;
  if (cached != client->cache.end()) {
    shared->cachedEtag = cached->second.etag;
  } else {
    shared->cachedEtag = "";
  }
  shared->cached = files->Exists(path, files->policy);
  blackboard->cached = false;
  if (!blackboard->answer.storage.etag.empty() && cached != client->cache.end() && blackboard->answer.storage.etag == cached->second.etag && files->Exists(path, files->policy)) {
    blackboard->cached = true;
    status = kSuccess;
  } else if (blackboard->answer.storage.success) {
    files->Exists(path, files->policy);
    status = kFailure;
  } else {
    status = kSuccess;
  }
}

// 0x7eba8c
bool BA_DownloadFileHeader::IsMessage() { return !isPublic || blackboard->permissions != kPublicFile; }

// 0x7ebab0
bool BA_DownloadFileHeader::IsPacked() { return IsMessage(); }

// 0x7ebabc
bool BA_DownloadFileHeader::IsSigned() { return !isPublic || blackboard->permissions != kPublicFile; }

// 0x7ebae0
HTTP_METHOD BA_DownloadFileHeader::GetMethod() { return IsSigned() ? kHttpPost : kHttpHead; }

// 0x7ebb04
Action *BA_DownloadFile::Clone() const { return new BA_DownloadFile(*this); }

// 0x7ebb48
Action *BA_DownloadFile::Create(CFileSystem *files, CTextureManager *textures, bool remember, bool isPublic, bool raw, bool packed) {
  return new BA_DownloadFile(files, textures, remember, isPublic, raw, packed);
}

// 0x7ebbe4
void BA_DownloadFile::AddHeaders(std::map<std::string, std::string> &headers) {
  std::string path = blackboard->folder + "/" + blackboard->file + blackboard->appendix;
  std::string etag = blackboard->client->GetEtag(path);
  if (!etag.empty()) headers["If-None-Match"] = etag;
}

// 0x7ebf0c
void BA_DownloadFile::AddData(std::string &data) {
  NKRequestStorageLoadStorage message;
  message.filename = blackboard->file;
  message.owner = blackboard->owner;
  message.includeBody = true;
  data = NKJSON::ToText(message);
}

// 0x7ec000
std::string BA_DownloadFile::GetUserAgent() { return isPublic && blackboard->permissions == kPublicFile ? "NK-load-public" : "NK-load"; }

// 0x7ec0c0
const std::string BA_DownloadFile::GetUrl() {
  if (!blackboard->path.empty()) return blackboard->path;
  if (isPublic && blackboard->permissions == kPublicFile)
    return NKEndpoints::StaticDocument(blackboard->environment, blackboard->group, blackboard->owner, blackboard->file);
  return NKEndpoints::ApiServer(blackboard->environment) + NKEndpoints::StorageLoad();
}

// 0x7ec1dc
void BA_DownloadFile::HandleMessage() {
  if (status == kFailure) return;
  if (blackboard->answer.unmodified) {
    std::string path = blackboard->folder + "/" + blackboard->file + blackboard->appendix;
    if (files->Exists(path, files->policy)) {
      status = kSuccess;
    } else {
      std::string problem = StringHelper::Format("Got cache file up to date for file %s, but file does not exist locally", blackboard->file.c_str());
      REPORT(0xfe, problem.c_str());
      blackboard->client->Forget(path);
      blackboard->error = NKError(kNKError_BadData, problem);
      status = kFailure;
    }
  } else {
    std::string path = blackboard->folder + "/" + blackboard->file + blackboard->appendix;
    std::unique_ptr<IFile> file(files->OpenFile(path, files->policy, 2));
    if (!file) throw std::runtime_error("Failed to open file for storing downloaded data");
    std::string data = blackboard->answer.storage.data;
    if (blackboard->encrypted) {
      int checksum = NgCrc32Signed(data.data(), data.length());
      std::string header = "DGDATA";
      header += StringHelper::Format("%08x", checksum);
      data = header + data;
      CStephenEncryption encryption;
      size_t length = data.length() - 14;
      encryption.Encrypt((unsigned char *)&data[14], length);
    }
    SFileIOResult result = file->WriteStringWithResult(data, IFile::SYNC);
    if (result.error == 0) {
      if (remember) Remember(path, blackboard->answer, FileChecksum(data));
      status = kSuccess;
    } else {
      blackboard->error = NKError(kNKError_File, result.message, "Failed to write downloaded file data");
      CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpFileWrite).Add("info", blackboard->error.GetText()).Add("url", path), true, 5, 2);
      status = kFailure;
    }
  }
}

// 0x7ed078
bool BA_DownloadFile::IsMessage() { return raw || !isPublic || blackboard->permissions != kPublicFile; }

// 0x7ed0a4
bool BA_DownloadFile::IsPacked() { return packed; }

// 0x7ed0ac
bool BA_DownloadFile::IsSigned() { return !isPublic || blackboard->permissions != kPublicFile; }

// 0x7ed0d0
HTTP_METHOD BA_DownloadFile::GetMethod() { return IsSigned() ? kHttpPost : kHttpGet; }

// 0x7ed0ec
Action *BA_FileClientCallback::Clone() const { return new BA_FileClientCallback(*this); }

// 0x7ed184
Action *BA_FileClientCallback::Create(NKFileClientCallback_t callback) { return new BA_FileClientCallback(callback); }

// 0x7ed2d8
void BA_FileClientCallback::Begin(IBlackboard *b) {
  status = kRunning;
  blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  std::string path = blackboard->folder + "/" + blackboard->file;
  std::string task;
  switch (blackboard->kind) {
  case kFileDownload: task = "download"; break;
  case kFileUpload: task = "upload"; break;
  case kFileCheck: task = "check conflicts for"; break;
  }
  if (m_Callback) {
    const NKError *error = blackboard->error.type != kNKError_None ? &blackboard->error : NULL;
    m_Callback(blackboard->answer.storage.success, blackboard->folder, blackboard->file + blackboard->appendix, error);
  }
  status = kSuccess;
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}
