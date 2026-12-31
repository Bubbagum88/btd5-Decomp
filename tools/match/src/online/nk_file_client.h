// Downloads and uploads files of the online service. Type names from the binary.
#pragma once
#include <string>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include "http_request.h"

struct NKError;
typedef boost::function4<void, bool, const std::string &, const std::string &, const NKError *> NKFileClientCallback_t;
class NKFileClient {
public:
  bool Download(const std::string &path, NKFileClientCallback_t callback, SHttpTimeoutOptions timeouts = SHttpTimeoutOptions(),
                bool render = false, bool unknown = false);  // 0x7e2688
private:
  boost::shared_ptr<class NKFileClientImpl> impl;
};
