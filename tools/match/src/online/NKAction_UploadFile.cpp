// Sends a file to the server and saves a copy here. File name chosen, class name from the binary.
// MATCH 0x7f2c78 _GLOBAL__sub_I_NKAction_UploadFile.cpp
// MATCH 0x7f30d8 _ZNK13BA_UploadFile5CloneEv
// MATCH 0x7f311c _ZN13BA_UploadFile6CreateEP11CFileSystembm
// MATCH 0x7f3190 _ZN13BA_UploadFile10AddHeadersERNSt6__ndk13mapINS0_12basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES7_NS0_4lessIS7_EENS5_INS0_4pairIKS7_S7_EEEEEE
// MATCH 0x7f3194 _ZN13BA_UploadFile7AddDataERNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7f3348 _Z11FillMessageI29NKRequestStorageUploadStorageEvP23SNKFileClientBlackboardRT_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x7f36fc _ZN29NKRequestStorageUploadStorageD2Ev
// MATCH 0x7f3780 _Z11FillMessageI27NKRequestStorageSaveStorageEvP23SNKFileClientBlackboardRT_RNSt6__ndk112basic_stringIcNS5_11char_traitsIcEENS5_9allocatorIcEEEE
// MATCH 0x7f3b34 _ZN27NKRequestStorageSaveStorageD2Ev
// MATCH 0x7f3ba0 _ZN13BA_UploadFile12GetUserAgentEv
// MATCH 0x7f3bc8 _ZN13BA_UploadFile6GetUrlEv
// MATCH 0x7f3cac _ZN13BA_UploadFile13HandleMessageEv
// MATCH 0x7f4470 _ZN13BA_UploadFile9IsMessageEv
// MATCH 0x7f4478 _ZN13BA_UploadFile8IsPackedEv
// MATCH 0x7f4484 _ZN13BA_UploadFile8IsSignedEv
// MATCH 0x7f448c _ZN13BA_UploadFileD0Ev
// MATCH 0x7f4490 _ZThn16_N13BA_UploadFileD1Ev
// MATCH 0x7f4494 _ZThn16_N13BA_UploadFileD0Ev
// MATCH 0x7f449c _ZN6NKJSON6ToTextI29NKRequestStorageUploadStorageEEKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERKT_
// MATCH 0x7f4598 _ZN6NKJSON6ToTextI27NKRequestStorageSaveStorageEEKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <memory>
#include <stdexcept>
#include "../event/analytics.h"
#include "file_client_actions.h"
#include "nk_manager.h"

using namespace BehaviourTree;

bool Compress(const std::vector<char> &data, std::string &result);       // 0x819eec
bool EncodeBase64(const std::string &data, std::string &text);           // 0x81a6b4

template <class T> void FillMessage(SNKFileClientBlackboard *blackboard, T &message, std::string &data) {
  message.filename = blackboard->file;
  if (!Compress(blackboard->data, message.data)) {
    blackboard->error = NKError(kNKError_BadData, "Failed to compress file data");
    return;
  }
  if (!EncodeBase64(message.data, message.data)) {
    blackboard->error = NKError(kNKError_BadData, "Failed to b64 encode file data");
    return;
  }
  message.options.isPublic = blackboard->permissions == kPublicFile;
  message.options.compress = false;
  message.options.decode = false;
  message.options.reducedRedundancy = false;
  message.options.expiresIn = 0;
  data = NKJSON::ToText(message);
}

// 0x7f30d8
Action *BA_UploadFile::Clone() const { return new BA_UploadFile(*this); }

// 0x7f311c
Action *BA_UploadFile::Create(CFileSystem *files, bool buffered, uint64_t maximumBuffer) { return new BA_UploadFile(files, buffered, maximumBuffer); }

// 0x7f3190
void BA_UploadFile::AddHeaders(std::map<std::string, std::string> &headers) {}

// 0x7f3194
void BA_UploadFile::AddData(std::string &data) {
  if (buffered) {
    NKRequestStorageUploadStorage message;
    message.storageEngine = "AWS:S3";
    message.maximumBufferDuration = maximumBuffer;
    FillMessage(blackboard, message, data);
  } else {
    NKRequestStorageSaveStorage message;
    FillMessage(blackboard, message, data);
  }
}

// 0x7f3ba0
std::string BA_UploadFile::GetUserAgent() { return "NK-save"; }

// 0x7f3bc8
const std::string BA_UploadFile::GetUrl() {
  return NKEndpoints::ApiServer(blackboard->environment) + (buffered ? NKEndpoints::StorageSaveBuffer() : NKEndpoints::StorageSave());
}

// 0x7f3cac
void BA_UploadFile::HandleMessage() {
  if (status == kFailure) return;
  std::string path = blackboard->folder + "/" + blackboard->file;
  std::unique_ptr<IFile> file(files->OpenFile(path, files->policy, 2));
  if (!file) throw std::runtime_error("Unable to open file for caching uploaded data");
  SFileIOResult result = file->WriteBytesWithResult((uint8_t *)&blackboard->data[0], blackboard->data.size(), IFile::SYNC);
  if (result.error != 0) {
    blackboard->error = NKError(kNKError_File, result.message, "Failed to write uploaded file data");
    CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpFileWrite).Add("info", blackboard->error.GetText()).Add("url", path), true, 5, 2);
    status = kFailure;
  } else {
    {
      std::string checksum = FileChecksum(std::string(&blackboard->data[0], blackboard->data.size()));
      Remember(path, blackboard->answer, checksum);
    }
    status = kSuccess;
  }
}

// 0x7f4470
bool BA_UploadFile::IsMessage() { return true; }

// 0x7f4478
bool BA_UploadFile::IsPacked() { return IsMessage(); }

// 0x7f4484
bool BA_UploadFile::IsSigned() { return true; }
