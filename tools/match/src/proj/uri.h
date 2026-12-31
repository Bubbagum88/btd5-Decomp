// The parts of a web address.
#pragma once
#include <algorithm>
#include <map>
#include <string>

struct SUri {
  std::string protocol;                      // +0x0
  std::string host;                          // +0x18
  std::string port;                          // +0x30
  std::string path;                          // +0x48
  std::string fragment;                      // +0x60
  std::map<std::string, std::string> query;  // +0x78

  SUri() {}
  explicit SUri(const std::string &text) { *this = Parse(text); }

  static SUri Parse(const std::string &uri) {
    SUri result;
    typedef std::string::const_iterator iterator;
    if (uri.length() == 0) return result;

    // The protocol, "http://".
    iterator protocolStart = uri.begin();
    iterator protocolEnd = std::find(protocolStart, uri.end(), ':');
    if (protocolEnd != uri.end()) {
      std::string rest = &*protocolEnd;
      if (rest.length() > 3 && rest[1] == '/') {
        result.protocol = std::string(uri.begin(), protocolEnd);
        protocolEnd += 3;
      }
    }
    iterator hostStart = result.protocol.length() ? protocolEnd : uri.begin();

    iterator uriEnd = uri.end();
    iterator fragmentStart = std::find(uri.begin(), uriEnd, '#');
    iterator queryStart = std::find(uri.begin(), fragmentStart, '?');
    iterator pathStart = std::find(hostStart, queryStart, '/');
    iterator hostEnd = std::find(hostStart, pathStart != uriEnd ? pathStart : queryStart, ':');
    result.host = std::string(hostStart, hostEnd);

    if (hostEnd != uri.end() && *hostEnd == ':') {
      ++hostEnd;
      iterator portEnd = pathStart != uri.end() ? pathStart : queryStart;
      result.port = std::string(hostEnd, portEnd);
    }
    if (pathStart != uri.end()) result.path = std::string(pathStart, queryStart);

    if (queryStart != fragmentStart) {
      ++queryStart;
      std::string key;
      iterator start, i;
      for (start = i = queryStart; i != fragmentStart; ++i) {
        if (*i == '=') {
          key = std::string(start, i);
          start = i + 1;
        }
        if (*i == '&') {
          result.query[key] = std::string(start, i);
          start = i + 1;
        }
      }
      result.query[key] = std::string(start, i);
    }
    if (fragmentStart != uri.end()) result.fragment = std::string(fragmentStart + 1, uri.end());
    return result;
  }
};
