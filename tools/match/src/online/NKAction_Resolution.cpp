// Steps of an upload when the file changed on the server.
// MATCH 0x7f47b8 _GLOBAL__sub_I_NKAction_Resolution.cpp
// MATCH 0x7f4964 _ZNK24BA_SetAppendFileSavePath5CloneEv
// MATCH 0x7f49bc _ZN24BA_SetAppendFileSavePath6CreateERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x7f4a10 _ZN24BA_SetAppendFileSavePath5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7f4b40 _ZNK22BA_CheckResolutionMode5CloneEv
// MATCH 0x7f4b70 _ZN22BA_CheckResolutionMode6CreateE24NKConflictResolutionType
// MATCH 0x7f4b98 _ZN22BA_CheckResolutionMode5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7f4be4 _ZN24BA_SetAppendFileSavePathD2Ev
// MATCH 0x7f4c04 _ZN24BA_SetAppendFileSavePathD0Ev
// MATCH 0x7f4c34 _ZN22BA_CheckResolutionModeD0Ev
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "file_client_actions.h"

using namespace BehaviourTree;

// 0x7f4964
Action *BA_SetAppendFileSavePath::Clone() const { return new BA_SetAppendFileSavePath(*this); }

// 0x7f49bc
Action *BA_SetAppendFileSavePath::Create(const std::string &appendix) { return new BA_SetAppendFileSavePath(appendix); }

// 0x7f4a10
void BA_SetAppendFileSavePath::Begin(IBlackboard *b) {
  status = kRunning;
  SNKFileClientBlackboard *blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  blackboard->appendix = appendix;
  status = kSuccess;
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}

// 0x7f4b40
Action *BA_CheckResolutionMode::Clone() const { return new BA_CheckResolutionMode(*this); }

// 0x7f4b70
Action *BA_CheckResolutionMode::Create(NKConflictResolutionType resolution) { return new BA_CheckResolutionMode(resolution); }

// 0x7f4b98
void BA_CheckResolutionMode::Begin(IBlackboard *blackboard) {
  status = kRunning;
  status = dynamic_cast<SNKFileClientBlackboard *>(blackboard)->resolution == resolution ? kSuccess : kFailure;
}
