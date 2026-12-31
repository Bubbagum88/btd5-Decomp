// The parts of Ninja Kiwi's online service: every kind of request is a module (class names in the binary). NKModule sends the requests,
// checks the answers and hands them to the module.
#pragma once
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "../ability/string_helper.h"
#include "nk_endpoints.h"
#include "nk_messages.h"


// Calls a function when the request is done and keeps itself alive until then.
class HttpCallbackFunctor : public IHttpCallback {
public:
  HttpCallbackFunctor(const std::function<void(const SHttpRequest &)> &callback) : function(callback) {}
  template <class T> static HttpCallbackFunctor *Create(const T &callback) {
    std::shared_ptr<HttpCallbackFunctor> functor = std::make_shared<HttpCallbackFunctor>(callback);
    functor->self = functor;
    return functor.get();
  }
  virtual void OnSuccess(const SHttpRequest &request) {
    if (function) function(request);
    self.reset();
  }
  virtual void OnFailure(const SHttpRequest &request) {
    if (function) function(request);
    self.reset();
  }

  std::function<void(const SHttpRequest &)> function;  // +0x10
  std::shared_ptr<HttpCallbackFunctor> self;           // +0x40
};

// What went wrong. An enum in the binary (boost::format prints it with a function of its own), its names are ours.
enum eNKError {
  kNKError_None, kNKError_Internal, kNKError_NoAnswer, kNKError_Refused, kNKError_BadData, kNKError_BadServerSignature,
  kNKError_Conflict, kNKError_NoCallback, kNKError_BadSignature, kNKError_File = 10
};
struct NKError {
  NKError();  // 0x7f2b0c
  NKError(const eNKError &t, const std::string &m, const std::string &n = "", const std::string &f = "", int c = -1) : type(t), name(n), message(m), fix(f), code(c) {}

  inline std::string GetText() const {
    return StringHelper::Format("Code: %d\nType: %s\nReason: %s\nFix: %s", type, name.c_str(), message.c_str(), fix.c_str());
  }

  eNKError type;
  std::string name;     // +0x8
  std::string message;  // +0x20
  std::string fix;      // +0x38
  int code;             // +0x50
};

struct RequestContext {
  typedef boost::function3<void, const NKError *, NKMessageResponse, RequestContext> Callback;
  RequestContext() : method(kHttpPost), timeout(-1), attempts(0) { }

  NKEndpoints::Endpoint endpoint;                      // +0x0
  std::string data;                                    // +0x20
  HTTP_METHOD method;                                  // +0x38, never set
  boost::shared_ptr<boost::function_base> user;        // +0x40, who asked
  Callback callback;                                   // +0x50, the module
  std::weak_ptr<HttpCallbackFunctor> functor;          // +0x70
  long timeout;                                        // +0x80
  int attempts;                                        // +0x88
};

class NKModule {
public:
  NKModule();                                          // 0x7ff498
  virtual ~NKModule();                                 // 0x7ff4b4

  int CancelAll();                                     // 0x7ff4f8
  void ProcessResponse(const SHttpRequest &request);   // 0x7ff6ac
  void Retry(RequestContext context);                  // 0x800c94
  void Request(NKEndpoints::Endpoint endpoint, std::string data, HTTP_METHOD method, RequestContext::Callback callback,
               boost::shared_ptr<boost::function_base> user, long timeout = -1, int attempts = 0, long unknown = -1);  // 0x8012f8
  void Request(std::string path, std::string data, HTTP_METHOD method, RequestContext::Callback callback,
               boost::shared_ptr<boost::function_base> user, long timeout = -1, int attempts = 0, long unknown = -1);  // 0x80160c

private:
  std::map<int, RequestContext> requests;  // +0x8
};
