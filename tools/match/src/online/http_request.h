// A web request of the download manager. SHttpTimeoutOptions is in the binary, the other names are ours.
#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

struct SHttpTimeoutOptions {
  SHttpTimeoutOptions() : connect(0), total(0), slowBytes(0), slowTime(0) {}
  long connect;    // seconds, 15 if not set
  long total;      // 0 = no limit
  long slowBytes;  // +0x10, 1024: fewer bytes a second ..
  long slowTime;   // +0x18, 10: .. for this many seconds is an error
};
enum HTTP_METHOD { kHttpGet, kHttpPost, kHttpHead };

struct SHttpRequest {
  SHttpRequest();                    // 0x7a56fc
  const std::string GetBody() const;       // 0x7a5760
  std::string GetErrorText() const;  // 0x7a6a18
  std::string GetHeadersText() const;  // 0x7a5864
  int GetID() const { return id; }

  std::string unknown0;
  std::string userAgent;                        // +0x18
  std::string url;                              // +0x30
  HTTP_METHOD method;                           // +0x48
  int unknown4c, unknown50;
  long timeout;                                 // +0x58
  SHttpTimeoutOptions timeouts;                 // +0x60
  bool unknown80;
  long unknown88;
  std::map<std::string, std::string> headers;   // +0x90
  int id;                                       // +0xa8
  long unknownb0;
  int unknownb8;
  long status;                                  // +0xc0
  int error;                                    // +0xc8, 0 = answered, 1 to 3 = no connection
  std::vector<char> body;                       // +0xd0
  std::map<std::string, std::string> answerHeaders;  // +0xe8
  std::string data;                             // +0x100
  std::shared_ptr<void> connection;             // +0x118
};

class IHttpCallback {
public:
  virtual ~IHttpCallback() {}
  virtual void OnSuccess(const SHttpRequest &request) = 0;
  virtual void OnFailure(const SHttpRequest &request) = 0;
};

class IHttpClient {
public:
  virtual ~IHttpClient() {}
  virtual void unknown10() = 0;
  virtual void unknown18() = 0;
  virtual void unknown20() = 0;
  virtual int Send(SHttpRequest &request, IHttpCallback *callback) = 0;  // +0x28
};
