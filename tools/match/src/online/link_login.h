// The web page where the player signs in to LiNK. The page's own links ("/login?..") tell the game what the player did.
// No class in the app derives from it any more. Names chosen.
#pragma once
#include <vector>
#include "link_provider.h"
#include "nk_session.h"

class ILinkLoginListener {
public:
  virtual ~ILinkLoginListener() {}
  virtual void OnClosed() = 0;
  virtual void OnLoaded() = 0;
  virtual void OnHidden() = 0;
  virtual void OnFailed() = 0;
  virtual void OnLogin(const std::string &data, bool isNew, std::string url) = 0;  // 0x30
  virtual void OnUserChanged(const std::string &data) = 0;
  virtual void OnProvider(const eLinkProvider &provider, const int &action) = 0;    // 0x40
  virtual bool OnLogout() = 0;                                                     // true = no other listener needs to know
};

class CLinkLogin {
public:
  // The parts of the page that a sign-in with another service is for.
  enum { kAction_Login = 0, kAction_Link = 2 };

  virtual ~CLinkLogin();
  virtual void Unknown10() = 0;
  virtual void Show() = 0;                                     // 0x18
  virtual void Unknown20() = 0;
  virtual void Unknown28() = 0;
  virtual void RunScript(const std::string &script) = 0;       // 0x30
  virtual std::string GetScheme() = 0;                         // 0x38, what the page's links to the game start with

  void EndNotify();                                            // 0x814e8c
  void AddListener(ILinkLoginListener *listener);              // 0x814f40
  void RemoveListener(ILinkLoginListener *listener);           // 0x8150d4
  void NotifyClosed();                                         // 0x815260
  void NotifyFailed();                                         // 0x815350
  void NotifyLogin(const std::string &data, bool isNew, std::string url);  // 0x815440
  void NotifyUserChanged(const std::string &data);             // 0x815598
  void NotifyProvider(const eLinkProvider &provider, const int &action);  // 0x815694
  void NotifyLogout();                                         // 0x815798
  void NotifyLoaded();                                         // 0x815898
  void NotifyHidden();                                         // 0x815988
  bool IsCommand(const std::string &url, const std::string &command);     // 0x815a78
  bool OnUrlRequested(const std::string &url);                 // 0x815bf0, true = the page may load it

  std::vector<ILinkLoginListener *> listeners;                 // +0x8
  std::vector<ILinkLoginListener *> toAdd;                     // +0x20
  std::vector<ILinkLoginListener *> toRemove;                  // +0x38
  bool notifying;                                              // +0x50
  int appID, skuID;                                            // +0x54
  std::string locale;                                          // +0x60
  std::vector<std::string> providers;                          // +0x78
  SNKSession session;                                          // +0x90
  NKUser user;                                                 // +0xb0
};

extern CLinkLogin *gLinkLogin;                                 // 0xbfcec0
