// Asks the game which file to keep when both changed, and does it.
// MATCH 0x7f4d5c _GLOBAL__sub_I_NKAction_Conflict.cpp
// MATCH 0x7f4f34 _ZNK25BA_ConflictedFileCallback5CloneEv
// MATCH 0x7f4fcc _ZN25BA_ConflictedFileCallback6CreateEN5boost9function4IvRKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEESA_SA_NS0_9function1Iv24NKConflictResolutionTypeEEEE
// MATCH 0x7f5120 _ZN25BA_ConflictedFileCallback5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7f55f0 _ZNK5boost9function4IvRKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_S9_NS_9function1Iv24NKConflictResolutionTypeEEEclES9_S9_S9_SC_
// MATCH 0x7f56dc _ZN25BA_ConflictedFileCallback10OnResolvedE24NKConflictResolutionType
// MATCH 0x7f57d4 _ZN5boost9function1Iv24NKConflictResolutionTypeED2Ev
// MATCH 0x7f5814 _ZNK18BA_ResolveConflict5CloneEv
// MATCH 0x7f5844 _ZN18BA_ResolveConflict6CreateEP11CFileSystem
// MATCH 0x7f586c _ZN18BA_ResolveConflict5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7f5f50 _ZN25BA_ConflictedFileCallbackD2Ev
// MATCH 0x7f5f9c _ZN25BA_ConflictedFileCallbackD0Ev
// MATCH 0x7f5fe8 _ZN18BA_ResolveConflictD0Ev
// MATCH 0x7f5fec _ZN13BehaviourTree6Action6UpdateEPNS_11IBlackboardERKf
// MATCH 0x7f5ff0 _ZN5boost9function1Iv24NKConflictResolutionTypeE11move_assignERS2_
// MATCH 0x7f60b0 _ZN5boost6detail8function15functor_managerINS_3_bi6bind_tIvNS_4_mfi3mf1Iv25BA_ConflictedFileCallback24NKConflictResolutionTypeEENS3_5list2INS3_5valueIPS7_EENS_3argILi1EEEEEEEE6manageERKNS1_15function_bufferERSJ_NS1_30functor_manager_operation_typeE
// MATCH 0x7f6160 _ZN5boost6detail8function26void_function_obj_invoker1INS_3_bi6bind_tIvNS_4_mfi3mf1Iv25BA_ConflictedFileCallback24NKConflictResolutionTypeEENS3_5list2INS3_5valueIPS7_EENS_3argILi1EEEEEEEvS8_E6invokeERNS1_15function_bufferES8_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include <boost/bind.hpp>
#include "file_client_actions.h"

using namespace BehaviourTree;

// The copy on the device while the player decides.
static const std::string kMine = ".mine";

// 0x7f4f34
Action *BA_ConflictedFileCallback::Clone() const { return new BA_ConflictedFileCallback(*this); }

// 0x7f4fcc
Action *BA_ConflictedFileCallback::Create(NKFileClientConflictCallback_t callback) { return new BA_ConflictedFileCallback(callback); }

// 0x7f5120
void BA_ConflictedFileCallback::Begin(IBlackboard *b) {
  status = kRunning;
  blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  if (m_Callback) {
    m_Callback(blackboard->folder, blackboard->file + kMine, blackboard->file + blackboard->appendix,
               boost::bind(&BA_ConflictedFileCallback::OnResolved, this, _1));
  } else {
    blackboard->error = NKError(kNKError_NoCallback, "BA_ConflictedFileCallback::m_Callback should not be null");
    status = kFailure;
  }
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}

// 0x7f56dc
void BA_ConflictedFileCallback::OnResolved(NKConflictResolutionType resolution) {
  blackboard->resolution = resolution;
  status = kSuccess;
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}

// 0x7f5814
Action *BA_ResolveConflict::Clone() const { return new BA_ResolveConflict(*this); }

// 0x7f5844
Action *BA_ResolveConflict::Create(CFileSystem *files) { return new BA_ResolveConflict(files); }

// 0x7f586c
void BA_ResolveConflict::Begin(IBlackboard *b) {
  status = kRunning;
  blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  std::string path = blackboard->folder + "/" + blackboard->file;
  switch (blackboard->resolution) {
  case kKeepServer:
    status = kSuccess;
    if (files->Exists(path + blackboard->appendix, files->policy)) files->FileDelete(path + blackboard->appendix, files->policy);
    break;
  case kKeepMine:
    if (files->Exists(path + blackboard->appendix, files->policy)) {
      if (files->FileRename(path + blackboard->appendix, path, files->policy)) {
        NKFileClientImpl *client = blackboard->client;
        SCachedFile cached;
        cached.etag = blackboard->answer.storage.etag;
        cached.checksum = FileChecksum(blackboard->answer.storage.data);
        client->cache[path] = cached;
        blackboard->client->SaveCachedFileData();
      }
    }
    status = kSuccess;
    break;
  default:
    blackboard->error = NKError(kNKError_Conflict, "File conflict has not been resolved");
    status = kFailure;
  }
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}
