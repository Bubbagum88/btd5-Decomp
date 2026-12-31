// Reading and writing whole JSON files, plain or wrapped as DGDATA. See "JSON files" in btd5/docs/loaders.md.
// MATCH 0x7b1a70 _GLOBAL__sub_I_JSONWrapper.cpp
// MATCH 0x7b1bd0 _ZN12CJSONWrapperC2EP11CBaseFileIO
// MATCH 0x7b1bdc _ZN12CJSONWrapperD2Ev
// MATCH 0x7b1be0 _ZN12CJSONWrapper5WriteINSt6__ndk16vectorIN11json_spirit9Pair_implINS3_13Config_vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEEbT_SB_15eEncryptionTypeN5IFile19eWriteSyncBehaviourE
// MATCH 0x7b1d7c _ZN12CJSONWrapper9WriteFileINSt6__ndk16vectorIN11json_spirit9Pair_implINS3_13Config_vectorINS1_12basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEEEEEENS9_ISD_EEEEEE13SFileIOResultT_SB_15eEncryptionTypeN5IFile19eWriteSyncBehaviourE
// MATCH 0x7b221c _ZN12CJSONWrapper5WriteIN11json_spirit10Value_implINS1_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEEEEbT_SA_15eEncryptionTypeN5IFile19eWriteSyncBehaviourE
// MATCH 0x7b23b8 _ZN12CJSONWrapper9WriteFileIN11json_spirit10Value_implINS1_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEEEE13SFileIOResultT_SA_15eEncryptionTypeN5IFile19eWriteSyncBehaviourE
// MATCH 0x7b27cc _ZN12CJSONWrapper10ReadObjectENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK11CFilePolicy
// MATCH 0x7b2974 _ZN12CJSONWrapper9ReadValueENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK11CFilePolicy
// MATCH 0x7b2bb0 _ZN12CJSONWrapper10ReadObjectENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x7b2d58 _ZN12CJSONWrapper9ReadValueENSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEb
// MATCH 0x7b2fa8 _ZN12CJSONWrapper13ParseJSONDataEPhmRN11json_spirit10Value_implINS1_10Config_mapINSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEEEEEEb
// MATCH 0x7b3110 _ZN12CJSONWrapper10ReadDGDataEPhm
// MATCH 0x7b3480 _ZN12CJSONWrapper13ParseJSONDataEPhmRN4Json5ValueEb
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include <stdio.h>
#include <deque>
#include <stack>
#include "json_file.h"
#include "../ability/logger.h"
#define SOURCE "Utilities/JSON/JSONWrapper.cpp"
#define LOG(line, ...) Logger::Get().Log(SOURCE, __PRETTY_FUNCTION__, line, __VA_ARGS__)

CJSONWrapper::CJSONWrapper(CBaseFileIO *newFiles) : files(newFiles), wrappedOnly(false) {}
CJSONWrapper::~CJSONWrapper() {}

template <class T>
SFileIOResult CJSONWrapper::WriteFile(T value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync) {
  SFileIOResult result;
  result.error = 0;
  IFile *file = files->OpenFile(name, files->savePath, kWrite);
  if (!file) {
    result.message = StringHelper::Format<const char *>("Failed to open file (%s) for writing", name.c_str());
    result.error = 2;
  } else {
    std::string text = json_spirit::write_string(value, 4);
    if (encryption == kDGData) {
      int crc = CRC32(text.c_str(), text.size());
      std::string header = "DGDATA";
      header += StringHelper::Format<int>("%08x", crc);
      text = header + text;
      CStephenEncryption cipher;
      byte *data = (byte *)text.c_str();
      size_t size = text.size();
      cipher.Encrypt(data + kHeaderSize, size - kHeaderSize);
      result = file->WriteBytesResult(data, size, sync);
    } else {
      result = file->WriteStringResult(text, sync);
    }
    file->Close(sync);
    delete file;
  }
  return result;
}
template <class T> bool CJSONWrapper::Write(T value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync) {
  SFileIOResult result = WriteFile(value, name, encryption, sync);
  if (result.error) Problem(0, result.message.c_str(), SOURCE, __PRETTY_FUNCTION__, 0x24);
  return result.error == 0;
}

json_spirit::mObject CJSONWrapper::ReadObject(std::string name, const CFilePolicy &policy) {
  try {
    return ReadValue(name, policy).get_obj();
  } catch (std::exception &e) {
    LOG(0x77, "Exception: '%s'.", e.what());
    return json_spirit::mObject();
  }
}
json_spirit::mValue CJSONWrapper::ReadValue(std::string name, const CFilePolicy &policy) {
  if (!files) {
    LOG(0xaa, "Couldn't load file %s: No file manager has been set in CJSONWrapper instance.", name.c_str());
    return json_spirit::mObject();
  }
  IFile *file = files->OpenFile(name, policy, kRead);
  if (!file) return json_spirit::mObject();
  uint64 size = file->GetSize();
  byte *data = new byte[size];
  file->ReadBytes(data, size);
  file->Close(IFile::kNoSync);
  delete file;
  json_spirit::mValue value;
  bool good = ParseJSONData(data, size, value, false);
  delete[] data;
  if (!good) return json_spirit::mValue();
  return value;
}
json_spirit::mObject CJSONWrapper::ReadObject(std::string name, bool saved) {
  try {
    return ReadValue(name, saved).get_obj();
  } catch (std::exception &e) {
    LOG(0x85, "Exception: '%s'.", e.what());
    return json_spirit::mObject();
  }
}
json_spirit::mValue CJSONWrapper::ReadValue(std::string name, bool saved) {
  if (!files) {
    LOG(0xd9, "Couldn't load file %s: No file manager has been set in CJSONWrapper instance.", name.c_str());
    return json_spirit::mObject();
  }
  IFile *file = files->OpenFile(name, saved ? files->savePath : files->assetPath, kRead);
  if (!file) return json_spirit::mObject();
  uint64 size = file->GetSize();
  byte *data = new byte[size];
  file->ReadBytes(data, size);
  file->Close(IFile::kNoSync);
  delete file;
  json_spirit::mValue value;
  bool good = ParseJSONData(data, size, value, false);
  delete[] data;
  if (!good) return json_spirit::mValue();
  return value;
}
bool CJSONWrapper::ParseUnencryptedJSONData(const std::string &text, json_spirit::mValue &value, bool quiet) {
  bool good = json_spirit::read_string(text, value);
  if (!good && !quiet) LOG(0x152, "Error reading JSON object:\n %s", text.c_str());
  return good;
}
bool CJSONWrapper::ParseJSONData(byte *data, size_t size, json_spirit::mValue &value, bool quiet) {
  std::pair<std::string, bool> plain = ReadDGData(data, size);
  std::string text = plain.first;
  if (!plain.second) {
    if (!quiet) LOG(0x144, "Error reading JSON object:\n %s", text.c_str());
    return false;
  }
  return ParseUnencryptedJSONData(text, value, quiet);
}
std::pair<std::string, bool> CJSONWrapper::ReadDGData(byte *data, size_t size) {
  size_t rest = size - kHeaderSize;
  std::string text;
  std::string header;
  bool good = false, wrapped = false;
  if (size >= kHeaderSize) {
    header = std::string((char *)data, kHeaderSize);
    wrapped = header.substr(0, 6) == "DGDATA";
  }
  if (wrapped) {
    int crc;
    sscanf(header.substr(6, 8).c_str(), "%x", &crc);
    CStephenEncryption cipher;
    data += kHeaderSize;
    cipher.Decrypt(data, rest);
    int actual = CRC32((char *)data, rest);
    if (actual == crc) {
      text = std::string((char *)data, rest);
      good = true;
    }
  } else if (!wrappedOnly) {
    text = std::string((char *)data, size);
    good = true;
  }
  return std::pair<std::string, bool>(text, good);
}
bool CJSONWrapper::ParseJSONData(byte *data, size_t size, Json::Value &value, bool quiet) {
  std::pair<std::string, bool> plain = ReadDGData(data, size);
  std::string text = plain.first;
  bool good = plain.second;
  Json::Reader reader;
  if (!good || (!(good = reader.parse(text, value, true)) && !quiet)) {
    if (!quiet) LOG(0x165, "Error reading JSON object:\n %s", text.c_str());
    return false;
  }
  return good;
}
template bool CJSONWrapper::Write(json_spirit::Object value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync);
template bool CJSONWrapper::Write(json_spirit::mValue value, std::string name, eEncryptionType encryption, IFile::eWriteSyncBehaviour sync);
