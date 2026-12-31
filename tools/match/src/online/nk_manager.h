// The state of Ninja Kiwi's online service: the game's keys, the server's clock, the modules. SNKManagerBlackboard is in the binary.
#pragma once
#include <stdint.h>
#include <string>

class NKSignature {
public:
  bool Verify(const std::string &secret, const std::string &data, const std::string &signature);  // 0x819dc4
};
class NKSKUSettings {
public:
  NKSignature *GetSignature();  // 0x8103a0
private:
  class NKSKUSettingsImpl *impl;
};

class NKManager {
public:
  NKManager();                       // 0x7f6700
  static NKManager *Get() {
    if (instance == NULL) instance = new NKManager();
    return instance;
  }
  NKSKUSettings *GetSettings();      // 0x7f69b4
  const std::string &GetSecret();    // 0x7f6a20

  bool IsSigned(const std::string &data, const std::string &signature) { return GetSettings()->GetSignature()->Verify(GetSecret(), data, signature); }

private:
  static NKManager *instance;        // 0xbf9e20
  char data[0x90];
};
