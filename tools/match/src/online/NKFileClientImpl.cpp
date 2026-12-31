// Downloads and uploads the files of the online service as behaviour trees. Class names, the file name and the names in the asserts are from
// the binary.
// MATCH 0x7e287c _ZN5boost9function4IvRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_S9_NS_9function1Iv24NKConflictResolutionTypeEEED2Ev
// MATCH 0x3a6a50 _ZN5boost9function4IvbRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_PK7NKErrorED2Ev
// MATCH 0x7e2ae0 _GLOBAL__sub_I_NKFileClientImpl.cpp
// MATCH 0x7e2f7c _ZN16NKFileClientImplC2Ev
// MATCH 0x7e2fc0 _ZN16NKFileClientImplD2Ev
// MATCH 0x7e2ff4 _ZN16NKFileClientImpl7GetEtagERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e30bc _ZN16NKFileClientImpl11GetChecksumERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e3184 _ZN16NKFileClientImpl6ForgetERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e3254 _Z12GetUrlFolderRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
// MATCH 0x7e33f0 _ZN16NKFileClientImpl8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEN5boost9function4IvbS8_S8_PK7NKErrorEE19SHttpTimeoutOptions23NKResponseRenderOptionsb
// MATCH 0x7e4094 _ZN5boost11make_sharedI23SNKFileClientBlackboardJEEENS_6detail15sp_if_not_arrayIT_E4typeEDpOT0_
// MATCH 0x7e41a0 _ZN9SFileTaskD2Ev
// MATCH 0x7e4260 _ZN5boost10shared_ptrIN13BehaviourTree11IBlackboardEED2Ev
// MATCH 0x7e42c0 _ZN5boost10shared_ptrIN13BehaviourTree9CompositeEED2Ev
// MATCH 0x7e4320 _ZN16NKFileClientImpl3RunEN5boost10shared_ptrIN13BehaviourTree9CompositeEEEPNS2_11IBlackboardE
// MATCH 0x7e4824 _ZN5boost10shared_ptrI23SNKFileClientBlackboardED2Ev
// MATCH 0x7e4884 _ZN16NKFileClientImpl8DownloadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_S8_bb28eNKFileClientFilePermissionsN5boost9function4IvbS8_S8_PK7NKErrorEEb
// MATCH 0x7e54b0 _ZN16NKFileClientImpl9GetFolderERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES6_
// MATCH 0x7e58d8 _ZN16NKFileClientImpl5SetUpEP11CFileSystemP15CTextureManager
// MATCH 0x7e5914 _ZN16NKFileClientImpl12LoadMetaDataEv
// MATCH 0x7e6018 _ZN16NKFileClientImpl18SaveCachedFileDataEv
// MATCH 0x7e654c _ZNK16NKFileClientImpl13IsDownloadingERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7e68d0 _ZN16NKFileClientImpl6UploadERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERKNS0_6vectorIcS5_EE28eNKFileClientFilePermissionsN5boost9function4IvbS8_S8_PK7NKErrorEENSF_IvS8_S8_S8_NSE_9function1Iv24NKConflictResolutionTypeEEEEbbm
// MATCH 0x7e8448 _ZN11SCachedFileD2Ev
// MATCH 0x7e847c _ZN5boost9function4IvbRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_PK7NKErrorEaSERKSD_
// MATCH 0x7e8538 _ZN5boost9function4IvRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_S9_NS_9function1Iv24NKConflictResolutionTypeEEEaSERKSD_
// MATCH 0x7e85f4 _ZN13BehaviourTree6Action5ResetEPNS_11IBlackboardE
// MATCH 0x7e8608 _ZN13BehaviourTree6Action6UpdateEPNS_11IBlackboardERKf
// MATCH 0x7e860c _ZNK13BehaviourTree6Action7GetTextEv
// MATCH 0x7e8614 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE14delete_bucketsEv
// MATCH 0x7e86cc _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE11SFileUploadEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE7destroyEPNS_11__tree_nodeIS9_PvEE
// MATCH 0x7e8714 _ZNSt6__ndk116allocator_traitsINS_9allocatorINS_11__tree_nodeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS1_IcEEEE11SFileUploadEEPvEEEEE9__destroyINS_4pairIKS8_S9_EEEEvNS_17integral_constantIbLb0EEERSD_PT_
// MATCH 0x7e87a8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE9SFileTaskEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE7destroyEPNS_11__tree_nodeIS9_PvEE
// MATCH 0x7e87f0 _ZNSt6__ndk116allocator_traitsINS_9allocatorINS_11__tree_nodeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS1_IcEEEE9SFileTaskEEPvEEEEE9__destroyINS_4pairIKS8_S9_EEEEvNS_17integral_constantIbLb0EEERSD_PT_
// MATCH 0x7e88c8 _ZNK5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE14find_node_implISB_SJ_EEPNS1_8ptr_nodeISE_EEmRKT_RKT0_
// MATCH 0x7e8ab4 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE11erase_nodesEPNS1_8ptr_nodeISE_EESO_
// MATCH 0x7e8bc0 _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE9SFileTaskEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_21__tree_const_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x7e8cd0 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE9SFileTaskEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x7e8de0 _ZN23SNKFileClientBlackboardC2Ev
// MATCH 0x7e8f4c _ZN5boost6detail18sp_counted_impl_pdIP23SNKFileClientBlackboardNS0_13sp_ms_deleterIS2_EEED2Ev
// MATCH 0x7e8f84 _ZN5boost6detail18sp_counted_impl_pdIP23SNKFileClientBlackboardNS0_13sp_ms_deleterIS2_EEED0Ev
// MATCH 0x7e8fbc _ZN5boost6detail18sp_counted_impl_pdIP23SNKFileClientBlackboardNS0_13sp_ms_deleterIS2_EEE7disposeEv
// MATCH 0x7e8fe8 _ZN5boost6detail18sp_counted_impl_pdIP23SNKFileClientBlackboardNS0_13sp_ms_deleterIS2_EEE11get_deleterERKSt9type_info
// MATCH 0x7e9004 _ZN5boost6detail18sp_counted_impl_pdIP23SNKFileClientBlackboardNS0_13sp_ms_deleterIS2_EEE19get_untyped_deleterEv
// MATCH 0x7e900c _ZN21NKMessageResponseFileD2Ev
// MATCH 0x7e9078 _ZN23SNKFileClientBlackboardD2Ev
// MATCH 0x7e9260 _ZN23SNKFileClientBlackboardD0Ev
// MATCH 0x7e9278 _ZN18SNKErrorBlackboardD2Ev
// MATCH 0x7e92d8 _ZN18SNKErrorBlackboardD0Ev
// MATCH 0x7e9344 _ZN5boost6detail17sp_counted_impl_pIN13BehaviourTree9CompositeEED0Ev
// MATCH 0x7e9348 _ZN5boost6detail17sp_counted_impl_pIN13BehaviourTree9CompositeEE7disposeEv
// MATCH 0x7e9360 _ZN5boost6detail17sp_counted_impl_pIN13BehaviourTree9CompositeEE11get_deleterERKSt9type_info
// MATCH 0x7e9368 _ZN5boost6detail17sp_counted_impl_pIN13BehaviourTree9CompositeEE19get_untyped_deleterEv
// MATCH 0x7e9370 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE9SFileTaskEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSK_IJEEEEEENS_4pairINS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEEbEERKT_DpOT0_
// MATCH 0x7e9444 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE9SFileTaskEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISK_EERKT_
// MATCH 0x7e9558 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE11SFileUploadEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE4findIS7_EENS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEERKT_
// MATCH 0x7e9668 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE5clearEv
// MATCH 0x7e9730 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEEixERSC_
// MATCH 0x7e986c _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE19resize_and_add_nodeEPNS1_8ptr_nodeISE_EEm
// MATCH 0x7e99a0 _ZN5boost9unordered6detail5tableINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE18reserve_for_insertEm
// MATCH 0x7e9b60 _ZN5boost9unordered6detail8node_tmpINSt6__ndk19allocatorINS1_8ptr_nodeINS3_4pairIKNS3_12basic_stringIcNS3_11char_traitsIcEENS4_IcEEEE11SCachedFileEEEEEEED2Ev
// MATCH 0x7e9be0 _ZN5boost9unordered6detail10table_implINS1_3mapINSt6__ndk19allocatorINS4_4pairIKNS4_12basic_stringIcNS4_11char_traitsIcEENS5_IcEEEE11SCachedFileEEEESB_SD_NS_4hashISB_EENS4_8equal_toISB_EEEEE11rehash_implEm
// MATCH 0x7e9d10 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE11SFileUploadEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE25__emplace_unique_key_argsIS7_JRKNS_21piecewise_construct_tENS_5tupleIJRKS7_EEENSK_IJEEEEEENS_4pairINS_15__tree_iteratorIS9_PNS_11__tree_nodeIS9_PvEElEEbEERKT_DpOT0_
// MATCH 0x7e9df8 _ZNSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE11SFileUploadEENS_19__map_value_compareIS7_S9_NS_4lessIS7_EELb1EEENS5_IS9_EEE12__find_equalIS7_EERPNS_16__tree_node_baseIPvEERPNS_15__tree_end_nodeISK_EERKT_
// MATCH 0x7e9f0c _ZNSt6__ndk16vectorIcNS_9allocatorIcEEE6assignIPcEENS_9enable_ifIXaasr27__is_cpp17_forward_iteratorIT_EE5valuesr16is_constructibleIcNS_15iterator_traitsIS7_E9referenceEEE5valueEvE4typeES7_S7_
// MATCH 0x7ea04c _ZN13BehaviourTree11ConditionalINS_5ABoolEE5BeginEPNS_11IBlackboardE
// MATCH 0x7ea064 _ZN13BehaviourTree11ConditionalINS_5ABoolEED0Ev
// MATCH 0x7ea068 _ZNK13BehaviourTree11ConditionalINS_5ABoolEE5CloneEv
// MATCH 0x7ea098 _ZN13BehaviourTree6ActionD2Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <memory>
#include <sstream>
#include <stdexcept>
#include "file_client_actions.h"
#include "nk_manager.h"
#include "../net/assert_reporter.h"

using namespace BehaviourTree;
#undef SOURCE
#define SOURCE "Networking/NKAPI/Impl/NKFileClientImpl.cpp"
bool _NKAssert(bool condition, const char *message, const char *file, const char *function, int line);  // 0x752920
#define CHECK(condition, message, line) ((condition) || _NKAssert(0, message, SOURCE, __PRETTY_FUNCTION__, line))

std::string Unquote(const std::string &text);         // 0x81afe8
const std::string TextChecksum(const std::string &text);    // 0x81a784
namespace json_spirit {
bool read_string(const std::string &text, mValue &value);  // 0x88f040
}

static const std::string kMetaData = "cache.files";

// 0x7e2f7c
NKFileClientImpl::NKFileClientImpl() : files(NULL), ready(false) {}

// 0x7e2fc0
NKFileClientImpl::~NKFileClientImpl() {}

// 0x7e2ff4
std::string NKFileClientImpl::GetEtag(const std::string &path) {
  boost::unordered_map<std::string, SCachedFile>::iterator it = cache.find(path);
  if (it != cache.end()) return it->second.etag;
  return std::string();
}

// 0x7e30bc
std::string NKFileClientImpl::GetChecksum(const std::string &path) {
  boost::unordered_map<std::string, SCachedFile>::iterator it = cache.find(path);
  if (it != cache.end()) return it->second.checksum;
  return std::string();
}

// 0x7e3184
bool NKFileClientImpl::Forget(const std::string &path) {
  boost::unordered_map<std::string, SCachedFile>::iterator it = cache.find(path);
  if (it == cache.end()) return false;
  cache.erase(it);
  return true;
}

// 0x7e3254, a folder for each address
std::string GetUrlFolder(const std::string &url) {
  size_t slash = url.rfind('/');
  std::string folder = NKEndpoints::CacheFolder();
  if (slash != std::string::npos) folder += TextChecksum("url:" + url.substr(0, slash));
  return folder;
}

// 0x7e33f0
const bool NKFileClientImpl::Download(const std::string &url, NKFileClientCallback_t callback, SHttpTimeoutOptions timeouts, NKResponseRenderOptions options,
                                      bool encrypted) {
  CHECK(!url.empty(), "URL empty, failed to download", 130);
  NKSKUSettings *settings = NKSKUSettings::Get();
  std::string folder = GetUrlFolder(url);
  size_t slash = url.rfind('/');
  std::string file = slash == std::string::npos ? url : url.substr(slash + 1);
  CHECK(!file.empty(), "Filename empty, failed to download", 136);
  std::string path = folder + "/" + file;
  if (tasks.find(path) != tasks.end()) return false;

  boost::shared_ptr<SNKFileClientBlackboard> blackboard = boost::make_shared<SNKFileClientBlackboard>();
  blackboard->client = this;
  blackboard->kind = kFileDownload;
  blackboard->cached = false;
  blackboard->encrypted = encrypted;
  blackboard->session = settings->GetSession();
  blackboard->appID = settings->GetAppID();
  blackboard->skuID = settings->GetSkuID();
  blackboard->secret = settings->GetSecret();
  blackboard->environment = settings->GetEnvironment();
  blackboard->path = url;
  blackboard->file = file;
  blackboard->folder = folder;
  blackboard->permissions = kPublicFile;
  blackboard->started = clock();
  blackboard->timeouts = timeouts;

  boost::shared_ptr<Composite> tree(Sequence::Create()
      ->AddChild(ForceState::Create(Sequence::Create()->AddChild(BA_DownloadFile::Create(files, textures, true, true, options.raw, options.packed)), kSuccess))
      ->AddChild(BA_FileClientCallback::Create(callback)));
  blackboard->tree = tree;
  blackboard->again = false;
  blackboard->busy = false;
  tasks[path] = SFileTask(tree, blackboard, kFileDownload);
  Run(tree, blackboard.get());
  return blackboard->error.type == 0;
}

// 0x7e4320
void NKFileClientImpl::Run(boost::shared_ptr<Composite> tree, IBlackboard *b) {
  SNKFileClientBlackboard *blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  if (blackboard->busy) {
    blackboard->again = true;
    return;
  }
  do {
    blackboard->again = false;
    blackboard->busy = true;
    if (tree->status == kIdle)
      tree->Begin(blackboard);
    else if (tree->status == kRunning)
      tree->Update(blackboard, 0.1f);
    blackboard->busy = false;
  } while (blackboard->again);
  if (tree->status == kRunning) return;

  tree->Reset(blackboard);
  std::map<std::string, SFileTask>::iterator task = tasks.find(blackboard->folder + "/" + blackboard->file);
  if (task != tasks.end()) {
    std::map<std::string, SFileUpload>::iterator upload = uploads.find(blackboard->file);
    tasks.erase(task);
    if (upload != uploads.end()) {
      Upload(upload->first, upload->second.data, upload->second.permissions, upload->second.callback, upload->second.conflict, upload->second.force,
             upload->second.buffered, upload->second.maximumBuffer);
      uploads.erase(upload);
    }
  }
}

// 0x7e4884
const bool NKFileClientImpl::Download(const std::string &group, const std::string &owner, const std::string &file, bool raw, bool packed,
                                      eNKFileClientFilePermissions permissions, NKFileClientCallback_t callback, bool encrypted) {
  NKSKUSettings *settings = NKSKUSettings::Get();
  if (permissions != kPublicFile && settings->GetState() != 1) return false;
  CHECK(!file.empty(), "Filename empty, failed to download", 206);
  std::string folder = GetFolder(group, owner);
  std::string path = folder + "/" + file;
  if (tasks.find(path) != tasks.end()) return false;

  boost::shared_ptr<SNKFileClientBlackboard> blackboard = boost::make_shared<SNKFileClientBlackboard>();
  blackboard->client = this;
  blackboard->kind = kFileDownload;
  blackboard->cached = false;
  blackboard->encrypted = encrypted;
  blackboard->session = settings->GetSession();
  blackboard->appID = settings->GetAppID();
  blackboard->skuID = settings->GetSkuID();
  blackboard->secret = settings->GetSecret();
  blackboard->environment = settings->GetEnvironment();
  blackboard->group = group;
  blackboard->owner = owner;
  blackboard->file = file;
  blackboard->folder = folder;
  blackboard->permissions = permissions;
  blackboard->started = clock();

  boost::shared_ptr<Composite> tree(Sequence::Create()
      ->AddChild(ForceState::Create(Sequence::Create()->AddChild(BA_DownloadFile::Create(files, textures, true, true, raw, packed)), kSuccess))
      ->AddChild(BA_FileClientCallback::Create(callback)));
  blackboard->tree = tree;
  blackboard->again = false;
  blackboard->busy = false;
  tasks[path] = SFileTask(tree, blackboard, kFileDownload);
  Run(tree, blackboard.get());
  return blackboard->error.type == 0;
}

// 0x7e54b0
std::string NKFileClientImpl::GetFolder(const std::string &group, std::string owner) {
  if (owner == "" && NKSKUSettings::Get()->GetState() == 1) owner = NKSKUSettings::Get()->GetUserID();
  std::stringstream app;
  app << NKSKUSettings::Get()->GetAppID();
  if (group == app.str()) return NKEndpoints::CacheFolder() + owner;
  return NKEndpoints::CacheFolder() + group + "/" + owner;
}

// 0x7e58d8
bool NKFileClientImpl::SetUp(CFileSystem *f, CTextureManager *t) {
  if (ready) return true;
  files = f;
  textures = t;
  LoadMetaData();
  ready = files != NULL;
  return ready;
}

// 0x7e5914
void NKFileClientImpl::LoadMetaData() {
  cache.clear();
  if (files) {
    std::unique_ptr<IFile> file(files->OpenFile(NKEndpoints::CacheFolder() + kMetaData, files->policy, 1));
    if (file) {
      try {
        std::string text;
        if (file->ReadString(text)) {
          json_spirit::mValue value;
          if (json_spirit::read_string(text, value)) {
            json_spirit::mObject &all = value.get_obj();
            for (json_spirit::mObject::const_iterator it = all.begin(); it != all.end(); ++it) {
              const json_spirit::mObject &entry = it->second.get_obj();
              SCachedFile cached;
              json_spirit::mObject::const_iterator etag = entry.find("Etag");
              if (etag == entry.end()) throw std::runtime_error("Couldn't find element 'Etag'");
              cached.etag = Unquote(etag->second.get_str());
              json_spirit::mObject::const_iterator checksum = entry.find("Data");
              if (checksum == entry.end()) throw std::runtime_error("Couldn't find element 'Data'");
              cached.checksum = checksum->second.get_str();
              std::string data;
              std::unique_ptr<IFile> saved(files->OpenFile(it->first, files->policy, 1));
              if (saved && saved->ReadString(data)) {
                if (FileChecksum(data) == cached.checksum) cache[it->first] = cached;
              }
            }
          }
        }
      } catch (const std::exception &problem) {
        REPORT(543, "Failed to read meta data file: '%s'", problem.what());
        cache.clear();
      }
    }
  }
}

// 0x7e6018
void NKFileClientImpl::SaveCachedFileData() {
  if (files) {
    std::unique_ptr<IFile> file(files->OpenFile(NKEndpoints::CacheFolder() + kMetaData, files->policy, 2));
    if (!file) {
      REPORT(583, "Failed to open meta.data file for writing");
      return;
    }
    json_spirit::mObject all;
    for (boost::unordered_map<std::string, SCachedFile>::iterator it = cache.begin(); it != cache.end(); ++it) {
      json_spirit::mObject entry;
      entry["Etag"] = it->second.etag;
      entry["Data"] = it->second.checksum;
      all[it->first] = entry;
    }
    file->WriteString(json_spirit::write_string(json_spirit::mValue(all), 0, 0), IFile::SYNC);
  }
}

// 0x7e654c
bool NKFileClientImpl::IsDownloading(const std::string &file) const {
  std::stringstream app;
  app << NKSKUSettings::Get()->GetAppID();
  std::string folder = GetFolder(app.str(), NKSKUSettings::Get()->GetUserID());
  std::string path = folder + "/" + file;
  std::map<std::string, SFileTask>::const_iterator task = tasks.find(path);
  if (task == tasks.end()) return false;
  return task->second.kind == kFileDownload;
}

// 0x7e68d0
const bool NKFileClientImpl::Upload(const std::string &file, const std::vector<char> &data, eNKFileClientFilePermissions permissions,
                                    NKFileClientCallback_t callback, NKFileClientConflictCallback_t conflict, bool force, bool buffered, uint64_t maximumBuffer) {
  NKSKUSettings *settings = NKSKUSettings::Get();
  if (settings->GetState() != 1) return false;
  CHECK(!file.empty(), "Filename empty, failed to upload", 618);
  std::stringstream app;
  app << NKSKUSettings::Get()->GetAppID();
  std::string folder = GetFolder(app.str(), NKSKUSettings::Get()->GetUserID());
  std::string path = folder + "/" + file;
  if (tasks.find(path) != tasks.end()) {
    Queue(file, data, permissions, callback, conflict, force, buffered, maximumBuffer);
    return true;
  }

  boost::shared_ptr<SNKFileClientBlackboard> blackboard = boost::make_shared<SNKFileClientBlackboard>();
  blackboard->client = this;
  blackboard->kind = force ? kFileUpload : kFileCheck;
  blackboard->cached = false;
  blackboard->encrypted = false;
  blackboard->session = settings->GetSession();
  blackboard->appID = settings->GetAppID();
  blackboard->skuID = settings->GetSkuID();
  blackboard->secret = settings->GetSecret();
  blackboard->environment = settings->GetEnvironment();
  blackboard->group = app.str();
  blackboard->owner = NKSKUSettings::Get()->GetUserID();
  blackboard->file = file;
  blackboard->folder = folder;
  blackboard->permissions = permissions;
  blackboard->data = data;
  blackboard->timeouts.slowBytes = 512;
  blackboard->timeouts.slowTime = 20;

  boost::shared_ptr<Composite> tree(Sequence::Create()
      ->AddChild(ForceState::Create(Selector::Create()
          ->AddChild(Sequence::Create()
              ->AddChild(BA_DownloadFileHeader::Create(files, false))
              ->AddChild(ForceState::Create(Sequence::Create()
                  ->AddChild(Conditional<ABool>::Create(force))
                  ->AddChild(BA_UploadFile::Create(files, buffered, maximumBuffer)), kSuccess)))
          ->AddChild(Sequence::Create()
              ->AddChild(BA_SetAppendFileSavePath::Create(".theirs"))
              ->AddChild(BA_DownloadFile::Create(files, textures, false, false, permissions != kPublicFile, true))
              ->AddChild(BA_ConflictedFileCallback::Create(conflict))
              ->AddChild(Sequence::Create()
                  ->AddChild(BA_ResolveConflict::Create(files))
                  ->AddChild(BA_CheckResolutionMode::Create(kKeepServer))
                  ->AddChild(BA_UploadFile::Create(files, buffered, maximumBuffer)))), kSuccess))
      ->AddChild(BA_FileClientCallback::Create(callback)));
  blackboard->tree = tree;
  blackboard->again = false;
  blackboard->busy = false;
  tasks[path] = SFileTask(tree, blackboard, kFileUpload);
  Run(tree, blackboard.get());
  return blackboard->error.type == 0;
}
