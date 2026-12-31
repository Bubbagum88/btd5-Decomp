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
#include "nk_messages.h"

enum HTTP_METHOD { kHttpGet, kHttpPost };

// One web request with its answer. Belongs to the request manager.
struct SHttpRequest {
  std::string GetBody() const;       // 0x7a5760
  std::string GetErrorText() const;  // 0x7a6a18
  int GetID() const { return id; }

  char unknown0[0x30];
  std::string url;         // +0x30
  char unknown48[0x60];
  int id;                  // +0xa8
  char unknownac[0x14];
  long status;             // +0xc0
  int error;               // +0xc8, 0 = answered, 1 to 3 = no connection
};

class IHttpCallback {
public:
  virtual ~IHttpCallback() {}
  virtual void OnSuccess(const SHttpRequest &request) = 0;
  virtual void OnFailure(const SHttpRequest &request) = 0;
};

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

struct NKError {
  NKError();  // 0x7f2b0c
  NKError(int t, const std::string &n, const std::string &m, const std::string &f = "", int c = -1) : type(t), name(n), message(m), fix(f), code(c) {}

  int type;             // 2 = no answer, 3 = refused, 8 = wrong signature
  std::string name;     // +0x8
  std::string message;  // +0x20
  std::string fix;      // +0x38
  int code;             // +0x50
};

namespace NKEndpoints {
struct Endpoint {
  Endpoint() {
    url = "";
    complete = false;
  }
  Endpoint(std::string path) {
    url = path;
    complete = false;
  }
  std::string url;
  bool complete;  // +0x18, the whole address and not a path
};
}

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
