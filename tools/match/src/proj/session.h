// The signed-in user of the Ninja Kiwi framework. Names are ours.
#pragma once
#include <cstdint>
#include <string>

class CUserSession {
public:
  const std::string &GetID();        // 0x8103ac
  const std::string &GetSessionID();  // 0x8103a0
  int GetAppID();                    // 0x8103cc
  int GetSkuID();                    // 0x8103d8
};

class CUserManager {
public:
  CUserManager();              // 0x7f6700
  CUserSession *GetSession();  // 0x7f69b4
  int GetAppID();              // 0x7f6a28
  uint64_t GetServerTime();    // 0x7f6cf0, in milliseconds
  static CUserManager *Get() {
    if (!instance) instance = new CUserManager;
    return instance;
  }
  static CUserManager *instance;

  std::string GetDeviceID() const { return deviceID; }

private:
  char unknown0[0x78];
  std::string deviceID;        // +0x78, name is a guess
};
