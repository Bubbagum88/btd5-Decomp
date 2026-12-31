// The parameters of a URL ("?a=b&c=d"). Names chosen.
#pragma once
#include <map>
#include <string>

class CUrlParameters {
public:
  CUrlParameters(const std::string &url);                           // 0x81b13c
  bool Get(const std::string &name, std::string &value) const;      // 0x81b498

private:
  std::map<std::string, std::string> parameters;
};
