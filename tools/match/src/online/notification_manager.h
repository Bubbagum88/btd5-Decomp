// Messages from the server and reminders of the game in the phone's notification bar. Names of the classes are in the binary, the others are ours.
#pragma once
#include <stdint.h>
#include <time.h>
#include <map>
#include <string>
#include <vector>
#include "http_request.h"
#include "nk_modules.h"

struct SNotification {
  unsigned type;                            // +0x0
  std::string title;                        // +0x8
  std::string body;                         // +0x20
  int64_t time;                             // +0x38
  std::string unknown40;
  int unknown58;
  int id;                                   // +0x5c
  std::map<std::string, std::string> data;  // +0x60
  bool launched;                            // +0x78, the player opened the game with it
  bool unknown79;
};

// The phone's side.
class CNotificationPlatformModule {
public:
  virtual ~CNotificationPlatformModule() {}
  virtual bool Init() = 0;
  virtual bool Schedule(const SNotification &notification) = 0;
  virtual bool CancelAll() = 0;
  virtual void Unknown28() = 0;
  virtual void RegisterForPush() = 0;
  virtual void SetGroupSummary(int group, const std::string &text) = 0;
  virtual bool Unknown40() = 0;
  virtual bool Unknown48() = 0;
};
CNotificationPlatformModule *CreateNotificationModule();  // 0x81eca4

class CNotificationManager : public IHttpCallback {
public:
  static CNotificationManager *Get();                    // 0x81cc30
  virtual ~CNotificationManager();                       // 0x81ccfc
  void RegisterToken(const std::string &token);          // 0x81cd9c, tells the server the phone's address for messages
  void Received(SNotification &notification);            // 0x81d05c
  virtual void OnSuccess(const SHttpRequest &request);   // 0x81d31c
  virtual void OnFailure(const SHttpRequest &request);   // 0x81d320

private:
  CNotificationManager()
      : unknown40(false), nextTime(0), interval(4 * 60 * 60), registered(false) { module = CreateNotificationModule(); }
  void OnRegistered(const NKError *error, NKResponsePushRegister response);  // 0x81cfd0

  static CNotificationManager *instance;                 // 0xbfe9a0
  CNotificationPlatformModule *module;                   // +0x8
  std::vector<SNotification> received;                   // +0x10
  std::vector<SNotification> unknown28;
  bool unknown40;
  char unknown41[0x77];
  int64_t nextTime;                                      // +0xb8
  int64_t interval;                                      // +0xc0, seconds
  std::map<std::string, int64_t> cohort;                // +0xc8
  bool registered;                                       // +0xe0
};
