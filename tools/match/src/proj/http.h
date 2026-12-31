// Web requests. CCurlHttpRequestManager, CurlRequestData, SHttpRequest, IHttpCallback and the signatures with "void" in front are in
// the binary, the other names are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include <time.h>
#include <boost/shared_ptr.hpp>

class IFile;

class IHttpRequestData {
public:
  virtual ~IHttpRequestData() {}
  virtual boost::shared_ptr<IHttpRequestData> Clone() const = 0;
};

struct SHttpRequest {
  enum eMethod { GET = 0, POST = 1, HEAD = 2 };
  enum eContentType { FORM = 0, ATOM = 1, JSON = 2, TEXT = 3 };
  enum eTarget { HTTP_MEMORY = 0, HTTP_FILE = 1 };
  enum eState { QUEUED = 0, SENT = 3, COMPLETE = 4, FAILED = 5 };
  enum eResult { OK = 0, NO_PROXY = 1, NO_HOST = 2, NO_CONNECTION = 3, OTHER_ERROR = 4 };

  SHttpRequest();                       // 0x7a56fc
  std::string GetBody() const;          // 0x7a5760
  std::string GetHeaders() const;       // 0x7a5864

  std::string userAgent;                // +0x0
  std::string unknown18;                // +0x18
  std::string url;                      // +0x30
  eMethod method;                       // +0x48
  eContentType contentType;             // +0x4c
  eTarget target;                       // +0x50
  int64_t unknown58;                    // +0x58
  long connectTimeout;                  // +0x60
  long timeout;                         // +0x68
  long lowSpeedLimit;                   // +0x70
  long lowSpeedTime;                    // +0x78
  bool failOnError;                     // +0x80
  IFile *file;                          // +0x88
  std::map<std::string, std::string> headers;  // +0x90
  int id;                               // +0xa8
  clock_t start;                        // +0xb0
  eState state;                         // +0xb8
  long responseCode;                    // +0xc0
  eResult result;                       // +0xc8
  std::vector<char> response;           // +0xd0
  std::map<std::string, std::string> responseHeaders;  // +0xe8
  std::string body;                     // +0x100
  boost::shared_ptr<IHttpRequestData> data;  // +0x118

  std::string GetPostData() const { return body; }
  boost::shared_ptr<IHttpRequestData> GetData() const { return data; }
};

class IHttpCallback {
public:
  virtual ~IHttpCallback() {}
  virtual void HttpComplete(const SHttpRequest &request) = 0;
  virtual void HttpFailed(const SHttpRequest &request) = 0;
};

class IHttpRequestManager {
public:
  virtual ~IHttpRequestManager() {}
  virtual void SetUserAgent(const std::string &name) = 0;
  virtual void SetProxy(const std::string &host, const int &port) = 0;
  virtual void Update() = 0;
  virtual int Send(const SHttpRequest &request, IHttpCallback *callback) = 0;
};

IHttpRequestManager *CreateHttpRequestManager();           // 0x7a69dc
std::string GetHttpErrorText(const SHttpRequest &request);  // 0x7a6a18
