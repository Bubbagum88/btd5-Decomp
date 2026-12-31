// Sends a request for a file, checks the answer and reports what goes wrong. File name chosen, class name from the binary.
// MATCH 0x7ed88c _GLOBAL__sub_I_NKAction_FileWebRequest.cpp
// MATCH 0x7edcec _ZN17BA_FileWebRequestC2Ev
// NEAR  0x7edd04 _ZN17BA_FileWebRequest5BeginEPN13BehaviourTree11IBlackboardE
// MATCH 0x7ee404 _ZN6NKJSON6ToTextI16NKMessageRequestEEKNSt6__ndk112basic_stringIcNS2_11char_traitsIcEENS2_9allocatorIcEEEERKT_
// MATCH 0x7ee500 _ZN16NKMessageRequestD2Ev
// MATCH 0x7ee584 _ZN7NKErrorC2ERK8eNKErrorRKNSt6__ndk112basic_stringIcNS3_11char_traitsIcEENS3_9allocatorIcEEEESB_SB_i
// MATCH 0x7ee63c _ZN7NKErroraSEOS_
// MATCH 0x7ee6f8 _ZN17BA_FileWebRequest8RememberERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEERK11SFileAnswerS8_
// MATCH 0x7ee7d4 _ZN17BA_FileWebRequest9OnSuccessERK12SHttpRequest
// MATCH 0x7ef768 _ZN17BA_FileWebRequest10ReadAnswerERK12SHttpRequest
// MATCH 0x7f0c1c _ZThn16_N17BA_FileWebRequest9OnSuccessERK12SHttpRequest
// MATCH 0x7f0c24 _ZN17BA_FileWebRequest9OnFailureERK12SHttpRequest
// MATCH 0x7f23e4 _ZN6NKJSON5ParseI17NKMessageResponseEEbRT_RKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x7f2550 _ZN12StringHelper6FormatIJlEEENSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES7_DpT_
// MATCH 0x7f2740 _ZN17NKMessageResponseD2Ev
// MATCH 0x7f27c4 _ZThn16_N17BA_FileWebRequest9OnFailureERK12SHttpRequest
// MATCH 0x7f27cc _ZN17BA_FileWebRequest9GetMethodEv
// MATCH 0x7f27d4 _Z7GetEtagRK12SHttpRequest
// MATCH 0x7f2878 _ZN6NKJSON5ParseI21NKMessageResponseFileEEbRT_RKNSt6__ndk112basic_stringIcNS4_11char_traitsIcEENS4_9allocatorIcEEEE
// MATCH 0x7f29e4 _ZN17BA_FileWebRequestD0Ev
// MATCH 0x7f29e8 _ZThn16_N17BA_FileWebRequestD1Ev
// MATCH 0x7f29ec _ZThn16_N17BA_FileWebRequestD0Ev
// MATCH 0x7f29f0 _ZN13BehaviourTree6Action6UpdateEPNS_11IBlackboardERKf
// MATCH 0x7f29f4 _ZN5boost2io6detail13call_put_lastIcNSt6__ndk111char_traitsIcEElEEvRNS3_13basic_ostreamIT_T0_EEPKv
// MATCH 0x7f29fc _ZNKSt6__ndk16__treeINS_12__value_typeINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEES7_EENS_19__map_value_compareIS7_S8_NS_4lessIS7_EELb1EEENS5_IS8_EEE4findIS7_EENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEERKT_
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include "../constants/link_names.h"
#include <stdexcept>
#include "../event/analytics.h"
#include "file_client_actions.h"
#include "nk_manager.h"

using namespace BehaviourTree;

long GetBootTime();                                                      // 0x77cc7c
std::string Unquote(const std::string &text);                            // 0x81afe8
bool DecodeBase64(const std::string &text, std::string &data);           // 0x81a71c
bool Decompress(const char *data, size_t size, std::string &result);     // 0x81a128

std::string GetEtag(const SHttpRequest &request) {
  std::map<std::string, std::string>::const_iterator it = request.answerHeaders.find("etag");
  return it != request.answerHeaders.end() ? Unquote(it->second) : "";
}

// The server should name the version of every file it sends.
#define REPORT_MISSING_ETAG(answer, request)                                                                                                     \
  std::string method;                                                                                                                            \
  switch (request.method) {                                                                                                                      \
  case kHttpHead: method = "HEAD"; break;                                                                                                        \
  case kHttpPost: method = "POST"; break;                                                                                                        \
  case kHttpGet: method = "GET"; break;                                                                                                          \
  default: method = "UNKNOWN"; break;                                                                                                            \
  }                                                                                                                                              \
  CTracking::Get()->Send(CTrackingEvent("MissingEtag").Add("url", answer.storage.url).Add("headers", request.GetHeadersText()).Add("method", method), true, 5, 2);

// 0x7edcec
BA_FileWebRequest::BA_FileWebRequest() : blackboard(NULL) {}

// 0x7edd04
void BA_FileWebRequest::Begin(IBlackboard *b) {
  status = kRunning;
  blackboard = dynamic_cast<SNKFileClientBlackboard *>(b);
  std::map<std::string, std::string> headers;
  AddHeaders(headers);
  std::string data;
  if (IsSigned()) {
    NKMessageRequest message;
    message.auth.session = blackboard->session.token;
    message.auth.device = CTracking::Get()->GetUnlinkedUser();
    message.auth.appID = blackboard->appID;
    message.auth.skuID = blackboard->skuID;
    AddData(message.data);
    if (blackboard->error.type == kNKError_None) {
      message.nonce = NKSignature::MakeNonce(NKManager::Get()->GetStartTime(), GetBootTime());
      message.sig = NKSignature::Sign(message.auth.session, blackboard->secret, message.data, message.nonce);
      data = NKJSON::ToText(message);
    }
  }
  if (blackboard->error.type == kNKError_None) {
    int id = NKEndpoints::Send(GetUrl(), headers, data, GetUserAgent(), GetMethod(), this, blackboard->timeouts);
    if (id == 0) blackboard->error = NKError(kNKError_Internal, "Sending a message gave an invalid request ID");
  }
  if (blackboard->error.type != kNKError_None) {
    status = kFailure;
    blackboard->client->Run(blackboard->tree.lock(), blackboard);
  }
}

// 0x7ee6f8
void BA_FileWebRequest::Remember(const std::string &path, const SFileAnswer &answer, const std::string &checksum) {
  if (blackboard && blackboard->client) {
    SCachedFile cached;
    cached.etag = answer.storage.etag;
    cached.checksum = checksum;
    blackboard->client->cache[path] = cached;
    blackboard->client->SaveCachedFileData();
  }
}

// 0x7ee7d4
void BA_FileWebRequest::OnSuccess(const SHttpRequest &request) {
  if (status != kRunning) {
    blackboard->error = NKError(kNKError_Internal, "Invalid task state");
    status = kFailure;
    blackboard->client->Run(blackboard->tree.lock(), blackboard);
    return;
  }
  if (request.userAgent != GetUserAgent()) {
    blackboard->error = NKError(kNKError_Internal, "Request callback key didn't match");
    status = kFailure;
    blackboard->client->Run(blackboard->tree.lock(), blackboard);
    return;
  }
  blackboard->started = request.unknownb0;
  try {
    blackboard->answer = ReadAnswer(request);
    if (status != kFailure) HandleMessage();
  } catch (const std::runtime_error &problem) {
    CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpParse).Add("info", std::string(problem.what())).Add("url", request.url), true, 5, 2);
    blackboard->error = NKError(kNKError_BadData, problem.what());
    status = kFailure;
  } catch (const std::exception &problem) {
    CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpParse).Add("info", std::string(problem.what())).Add("url", request.url), true, 5, 2);
    blackboard->error = NKError(kNKError_BadData, problem.what());
    status = kFailure;
  }
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}

// 0x7ef768
SFileAnswer BA_FileWebRequest::ReadAnswer(const SHttpRequest &request) {
  SFileAnswer answer;
  answer.unmodified = false;
  answer.storage.success = false;
  answer.storage.filename = blackboard->file;
  answer.storage.url = GetUrl();
  if (request.status == 304) {
    answer.storage.success = true;
    answer.storage.etag = GetEtag(request);
    answer.unmodified = true;
    return answer;
  }
  if (!IsMessage()) {
    answer.storage.success = true;
    answer.storage.etag = GetEtag(request);
    answer.storage.data = request.GetBody();
    if (answer.storage.etag.empty()) { REPORT_MISSING_ETAG(answer, request) }
  } else {
    NKMessageResponse response;
    if (!NKJSON::Parse(response, request.GetBody()) || response.error.type != "") {
      if (!response.error.type.empty()) {
        CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpLink).Add("info", response.error.type).Add("url", request.url), true, 5, 2);
      } else {
        CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpParse).Add("info", request.url).Add("url", request.url), true, 5, 2);
      }
      blackboard->error = NKError(kNKError_BadData, "");
      if (!response.error.type.empty()) blackboard->error.name = response.error.type;
      if (!response.error.details.reason.empty()) blackboard->error.message = response.error.details.reason;
      if (!response.error.details.fix.empty()) blackboard->error.fix = response.error.details.fix;
      status = kFailure;
    } else if (!NKSignature::Verify("", blackboard->secret, response.data, response.sig)) {
      CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpSecurity).Add("info", std::string("Invalid Payload")).Add("url", request.url), true, 5, 2);
      blackboard->error = NKError(kNKError_BadServerSignature, "Signatures don't match");
      status = kFailure;
    } else if (!IsPacked()) {
      answer.storage.success = true;
      answer.storage.etag = GetEtag(request);
      answer.storage.data = response.data;
      if (answer.storage.etag.empty()) { REPORT_MISSING_ETAG(answer, request) }
    } else if (!NKJSON::Parse<NKMessageResponseFile>(answer, response.data)) {
      throw std::runtime_error("Failed to parse NKMessageResponseFile");
    }
  }
  if (status != kFailure && IsPacked()) {
    if (!DecodeBase64(answer.storage.data, answer.storage.data)) throw std::runtime_error("Failed to b64 decode file data");
    if (!Decompress(answer.storage.data.data(), answer.storage.data.length(), answer.storage.data)) throw std::runtime_error("Failed to decompress file data");
  }
  return answer;
}

// 0x7f0c24
void BA_FileWebRequest::OnFailure(const SHttpRequest &request) {
  if (status != kRunning) {
    blackboard->error = NKError(kNKError_Internal, "Invalid task state");
    status = kFailure;
    blackboard->client->Run(blackboard->tree.lock(), blackboard);
    return;
  }
  status = kFailure;
  blackboard->error = NKError(kNKError_NoAnswer, request.GetErrorText(), "", "", request.status);
  if (request.status >= 500) {
    blackboard->error.type = kNKError_Refused;
    bool reported = false;
    try {
      std::string body = request.GetBody();
      NKMessageResponse response;
      if (!NKJSON::Parse(response, body) || response.error.type != "") {
        if (!response.error.type.empty()) {
          CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpLink).Add("info", StringHelper::Format(":%d", request.status) + " : " + response.error.type).Add("url", request.url), true, 5, 2);
          reported = true;
        }
        if (!response.error.type.empty()) blackboard->error.name = response.error.type;
        if (!response.error.details.reason.empty()) blackboard->error.message = response.error.details.reason;
        if (!response.error.details.fix.empty()) blackboard->error.fix = response.error.details.fix;
      }
    } catch (const std::runtime_error &) {
    }
    if (!reported)
      CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpLink).Add("info", StringHelper::Format("%d", request.status)).Add("url", request.url), true, 5, 2);
  } else if (request.status == 403) {
    // The server has no such file: an empty one goes on.
    blackboard->error = NKError(kNKError_None, "");
    blackboard->answer.storage.filename = blackboard->file;
    blackboard->answer.storage.data = "";
    blackboard->answer.storage.success = false;
    blackboard->answer.storage.url = GetUrl();
    blackboard->answer.storage.etag = "";
    status = kRunning;
  } else {
    switch (request.error) {
    case 1:
    case 2:
    case 3: break;
    case 0:
      CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpRequest).Add("info", StringHelper::Format("%d", request.status)).Add("url", request.url), true, 5, 2);
      break;
    default:
      CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpError).Add("info", request.GetErrorText()).Add("url", request.url), true, 5, 2);
      break;
    }
  }
  try {
    if (status != kFailure) HandleMessage();
  } catch (const std::exception &problem) {
    CTracking::Get()->Send(CTrackingEvent("NKNetworkingError").Add("type", kHttpParse).Add("info", std::string(problem.what())).Add("url", request.url), true, 5, 2);
    blackboard->error = NKError(kNKError_BadData, problem.what());
    status = kFailure;
  }
  blackboard->client->Run(blackboard->tree.lock(), blackboard);
}
