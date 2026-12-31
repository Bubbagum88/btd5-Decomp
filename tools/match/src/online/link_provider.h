// The ways to sign in to LiNK. Names chosen.
#pragma once
#include <string>

enum eLinkProvider {
  kLinkProvider_None = -1,
  kLinkProvider_Cache,
  kLinkProvider_Email,
  kLinkProvider_GameCenter,
  kLinkProvider_Facebook,
  kLinkProvider_GooglePlay,
  kLinkProvider_Steam,
  kLinkProvider_Apple,
  kLinkProvider_Count
};

// Used by other files too: they are not in the file's merged variables.
extern const std::string kLinkAccountFields[3];                // 0xbfc130
extern const std::string kLinkActions[3];                      // 0xbfc178
extern const std::string kLinkProviderNames[kLinkProvider_Count];     // 0xbfc1c0
extern const std::string kLinkProviderPrefixes[kLinkProvider_Count];  // 0xbfc268

eLinkProvider LinkProviderFromString(const std::string &name);  // 0x811eb0
