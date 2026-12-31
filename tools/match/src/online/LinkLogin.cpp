// The sign-in page of LiNK: what it is told and what its links do. File name chosen.
// MATCH 0x814ce0 _GLOBAL__sub_I_LinkLogin.cpp
// MATCH 0x814e8c _ZN10CLinkLogin9EndNotifyEv
// MATCH 0x814f40 _ZN10CLinkLogin11AddListenerEP18ILinkLoginListener
// MATCH 0x8150d4 _ZN10CLinkLogin14RemoveListenerEP18ILinkLoginListener
// MATCH 0x815260 _ZN10CLinkLogin12NotifyClosedEv
// MATCH 0x815350 _ZN10CLinkLogin12NotifyFailedEv
// MATCH 0x815440 _ZN10CLinkLogin11NotifyLoginERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEEbS6_
// MATCH 0x815598 _ZN10CLinkLogin17NotifyUserChangedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
// MATCH 0x815694 _ZN10CLinkLogin14NotifyProviderERK13eLinkProviderRKi
// MATCH 0x815798 _ZN10CLinkLogin12NotifyLogoutEv
// MATCH 0x815898 _ZN10CLinkLogin12NotifyLoadedEv
// MATCH 0x815988 _ZN10CLinkLogin12NotifyHiddenEv
// MATCH 0x815a78 _ZN10CLinkLogin9IsCommandERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEES8_
// MATCH 0x815bf0 _ZN10CLinkLogin14OnUrlRequestedERKNSt6__ndk112basic_stringIcNS0_11char_traitsIcEENS0_9allocatorIcEEEE
#include <boost/system/error_code.hpp>
#include "../constants/log_channels.h"
#include "../constants/empty_string.h"
#include "../constants/link_error.h"
#include <algorithm>
#include "../ability/string_helper.h"
#include "link_login.h"
#include "url_parameters.h"

// 0x814e8c
void CLinkLogin::EndNotify() {
  notifying = false;
  while (toAdd.begin() != toAdd.end()) {
    ILinkLoginListener *listener = toAdd.front();
    toAdd.erase(toAdd.begin());
    AddListener(listener);
  }
  while (toRemove.begin() != toRemove.end()) {
    ILinkLoginListener *listener = toRemove.front();
    toRemove.erase(toRemove.begin());
    RemoveListener(listener);
  }
}

// 0x814f40
void CLinkLogin::AddListener(ILinkLoginListener *listener) {
  bool wasNotifying = notifying;
  std::vector<ILinkLoginListener *> &list = wasNotifying ? toAdd : listeners;
  if (!wasNotifying) notifying = true;
  if (std::find(list.begin(), list.end(), listener) == list.end()) list.push_back(listener);
  if (!wasNotifying) EndNotify();
}

// 0x8150d4
void CLinkLogin::RemoveListener(ILinkLoginListener *listener) {
  if (notifying) {
    toRemove.push_back(listener);
    return;
  }
  notifying = true;
  std::vector<ILinkLoginListener *>::iterator it = std::find(listeners.begin(), listeners.end(), listener);
  if (it != listeners.end()) listeners.erase(it);
  EndNotify();
}

#define NOTIFY(CALL)                                       \
  notifying = true;                                        \
  for (std::vector<ILinkLoginListener *>::iterator it = listeners.begin(); it != listeners.end(); ++it) { \
    if (*it) (*it)->CALL;                                  \
  }                                                        \
  EndNotify();

// 0x815260
void CLinkLogin::NotifyClosed() { NOTIFY(OnClosed()) }
// 0x815350
void CLinkLogin::NotifyFailed() { NOTIFY(OnFailed()) }
// 0x815440
void CLinkLogin::NotifyLogin(const std::string &data, bool isNew, std::string url) { NOTIFY(OnLogin(data, isNew, url)) }
// 0x815598
void CLinkLogin::NotifyUserChanged(const std::string &data) { NOTIFY(OnUserChanged(data)) }
// 0x815694
void CLinkLogin::NotifyProvider(const eLinkProvider &provider, const int &action) { NOTIFY(OnProvider(provider, action)) }
// 0x815798
void CLinkLogin::NotifyLogout() {
  notifying = true;
  for (std::vector<ILinkLoginListener *>::iterator it = listeners.begin(); it != listeners.end(); ++it) {
    if (*it && (*it)->OnLogout()) break;
  }
  EndNotify();
}
// 0x815898
void CLinkLogin::NotifyLoaded() { NOTIFY(OnLoaded()) }
// 0x815988
void CLinkLogin::NotifyHidden() { NOTIFY(OnHidden()) }

// 0x815a78
bool CLinkLogin::IsCommand(const std::string &url, const std::string &command) { return url.find(GetScheme() + command) != std::string::npos; }

// 0x815bf0
bool CLinkLogin::OnUrlRequested(const std::string &url) {
  if (IsCommand(url, "/loaded")) {
    NotifyLoaded();
    RunScript(StringHelper::Format("$.api.app.setAppInfo( [ %d , %d , \"%s\" ] );", appID, skuID, locale.c_str()));
    std::string names;
    for (std::vector<std::string>::const_iterator it = providers.begin(); it != providers.end(); ++it) {
      if (!names.empty()) names += ",";
      names += "\"";
      names += *it;
      names += "\"";
    }
    RunScript(StringHelper::Format("$.api.app.setCurrentProviders( [ %s ] );", names.c_str()));
    if (!session.token.empty() && session.expires != 0) {
      RunScript(StringHelper::Format("$.api.app.userDetailsBackup(\"%s\", \"%s\");", user.id.c_str(), user.unknown30.c_str()));
      RunScript(StringHelper::Format("$.api.app.setSession( \"%s\" );", session.token.c_str()));
      RunScript("$.api.user.login.sessionIsAvailable();");
      RunScript("$.api.user.update.sessionIsAvailable();");
    }
    Show();
    return false;
  }
  if (IsCommand(url, "/restored")) return false;
  if (IsCommand(url, "/close")) {
    NotifyClosed();
    return false;
  }
  bool ok = false;
  if (IsCommand(url, "/login") || IsCommand(url, "/onlylogin")) {
    CUrlParameters parameters(url);
    std::string value;
    if (parameters.Get("provider", value)) {
      eLinkProvider provider = LinkProviderFromString(value);
      if (provider != kLinkProvider_None) {
        NotifyProvider(provider, kAction_Login);
        ok = true;
      }
    } else if (parameters.Get("data", value)) {
      std::string text;
      bool isNew = false;
      if (parameters.Get("new", text) && text == "true") isNew = true;
      NotifyLogin(value, isNew, url);
      ok = true;
    }
  } else if (IsCommand(url, "/linking")) {
    CUrlParameters parameters(url);
    std::string value;
    if (parameters.Get("provider", value)) {
      eLinkProvider provider = LinkProviderFromString(value);
      if (provider != kLinkProvider_None) {
        NotifyProvider(provider, kAction_Link);
        ok = true;
      }
    }
  } else if (IsCommand(url, "/linked")) {
    CUrlParameters parameters(url);
    std::string value;
    if (parameters.Get("data", value)) {
      NotifyUserChanged(value);
      ok = true;
    }
  } else if (IsCommand(url, "/user/update")) {
    CUrlParameters parameters(url);
    std::string value;
    if (parameters.Get("data", value)) {
      NotifyUserChanged(value);
      NotifyClosed();
      ok = true;
    }
  } else if (IsCommand(url, "/logout")) {
    NotifyLogout();
    NotifyClosed();
  } else {
    return true;
  }
  if (!ok) NotifyFailed();
  return false;
}
