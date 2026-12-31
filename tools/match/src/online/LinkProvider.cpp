// The names of the ways to sign in to LiNK. File name chosen.
// MATCH 0x811c04 _GLOBAL__sub_I_LinkProvider.cpp
// MATCH 0x811eb0 _Z22LinkProviderFromStringRKNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE
#include <boost/system/error_code.hpp>
#include "link_provider.h"

const std::string kLinkAccountFields[] = {"nkapiID", "email", "provider"};
const std::string kLinkActions[] = {"login", "create", "link"};
const std::string kLinkProviderNames[] = {"cache", "email", "gamecenter", "facebook", "googleplay", "steam", "apple"};
const std::string kLinkProviderPrefixes[] = {"cache_", "kloud_", "gc_", "fb_", "gp_", "steam_", "apl_"};

// 0x811eb0
eLinkProvider LinkProviderFromString(const std::string &name) {
  for (int i = 0; i < kLinkProvider_Count; ++i) {
    if (name == kLinkProviderNames[i]) return (eLinkProvider)i;
  }
  return kLinkProvider_None;
}
